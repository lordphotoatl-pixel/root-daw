// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Fmx_transbands : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	float fRec5[2];
	float fConst5;
	float fRec6[2];
	float fRec1[2];
	float fRec2[2];
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst9;
	float fRec9[2];
	float fConst10;
	float fRec10[2];
	float fRec13[2];
	float fRec14[2];
	float fConst11;
	float fConst12;
	float fRec0[2];
	float fConst13;
	float fConst14;
	float fRec17[2];
	FAUSTFLOAT fHslider0;
	float fRec19[2];
	float fRec20[2];
	float fRec18[2];
	float fRec22[2];
	FAUSTFLOAT fHslider1;
	float fRec27[2];
	float fRec28[2];
	float fRec24[2];
	float fRec25[2];
	float fRec23[2];
	float fRec30[2];
	FAUSTFLOAT fHslider2;
	float fRec36[2];
	float fRec37[2];
	float fRec32[2];
	float fRec33[2];
	float fRec40[2];
	float fRec41[2];
	float fRec44[2];
	float fRec45[2];
	float fRec31[2];
	float fRec48[2];
	float fRec50[2];
	float fRec51[2];
	float fRec49[2];
	float fRec53[2];
	float fRec58[2];
	float fRec59[2];
	float fRec55[2];
	float fRec56[2];
	float fRec54[2];
	float fRec61[2];
 public:
	Fmx_transbands() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 1.4142135f;
		fConst3 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst4 = 2.0f * fConst3;
		fConst5 = 2.0f * fConst1;
		fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(8796.459f / fConst0, 1.5676547f)));
		fConst7 = fConst6 + 1.4142135f;
		fConst8 = fConst6 * std::min<float>(3.4028235e+38f, 1.0f / (fConst6 * fConst7 + 1.0f));
		fConst9 = 2.0f * fConst8;
		fConst10 = 2.0f * fConst6;
		fConst11 = std::exp(-(16.666666f / fConst0));
		fConst12 = std::exp(-(83.333336f / fConst0));
		fConst13 = std::exp(-(25.0f / fConst0));
		fConst14 = std::exp(-(2e+03f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(1.5f);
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
			fRec0[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec17[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec19[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec20[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec18[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec22[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec27[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec28[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec24[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec25[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec23[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec30[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec36[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec37[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec32[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec33[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec40[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec41[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec44[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec45[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec31[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec48[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec50[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec51[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec49[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec53[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec58[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec59[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec55[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec56[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec54[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec61[l39] = 0.0f;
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
	virtual Fmx_transbands* clone() {
		return new Fmx_transbands();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Low hit", &fHslider2, FAUSTFLOAT(1.5f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.005f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Middle hit", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.005f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("High hit", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.005f));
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
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - (fConst2 * fRec5[1] + fRec6[1]);
			fRec5[0] = fRec5[1] + fConst4 * fTemp1;
			float fTemp2 = fRec5[1] + fConst3 * fTemp1;
			fRec6[0] = fRec6[1] + fConst5 * fTemp2;
			float fRec7 = fTemp2;
			float fRec8 = fRec6[1] + fConst1 * fTemp2;
			float fTemp3 = fRec8 + 1.4142135f * fRec7;
			float fTemp4 = fTemp0 - (fTemp3 + fConst2 * fRec1[1] + fRec2[1]);
			fRec1[0] = fRec1[1] + fConst4 * fTemp4;
			float fTemp5 = fRec1[1] + fConst3 * fTemp4;
			fRec2[0] = fRec2[1] + fConst5 * fTemp5;
			float fRec3 = fTemp5;
			float fRec4 = fRec2[1] + fConst1 * fTemp5;
			float fTemp6 = fRec8 + fRec4;
			float fTemp7 = fRec7 + fRec3;
			float fTemp8 = 1.4142135f * fTemp7 + fTemp6;
			float fTemp9 = fTemp0 - (fTemp8 + fConst7 * fRec9[1] + fRec10[1]);
			fRec9[0] = fRec9[1] + fConst9 * fTemp9;
			float fTemp10 = fRec9[1] + fConst8 * fTemp9;
			fRec10[0] = fRec10[1] + fConst10 * fTemp10;
			float fRec11 = fTemp10;
			float fRec12 = fRec10[1] + fConst6 * fTemp10;
			float fTemp11 = fRec12 + fTemp6;
			float fTemp12 = fRec11 + fTemp7;
			float fTemp13 = 1.4142135f * fTemp12 + fTemp11;
			float fTemp14 = fTemp0 - (fTemp13 + fConst7 * fRec13[1] + fRec14[1]);
			fRec13[0] = fRec13[1] + fConst9 * fTemp14;
			float fTemp15 = fRec13[1] + fConst8 * fTemp14;
			fRec14[0] = fRec14[1] + fConst10 * fTemp15;
			float fRec15 = fTemp15;
			float fRec16 = fRec14[1] + fConst6 * fTemp15;
			float fTemp16 = fTemp0 - (1.4142135f * (fRec15 + fTemp12) + fRec16 + fTemp11);
			float fTemp17 = std::fabs(fTemp16);
			float fTemp18 = ((fTemp17 > fRec0[1]) ? fConst12 : fConst11);
			fRec0[0] = fTemp17 * (1.0f - fTemp18) + fRec0[1] * fTemp18;
			float fTemp19 = ((fTemp17 > fRec17[1]) ? fConst14 : fConst13);
			fRec17[0] = fTemp17 * (1.0f - fTemp19) + fRec17[1] * fTemp19;
			float fTemp20 = fRec12 - (fConst7 * fRec19[1] + fRec20[1]);
			fRec19[0] = fRec19[1] + fConst9 * fTemp20;
			float fTemp21 = fRec19[1] + fConst8 * fTemp20;
			fRec20[0] = fRec20[1] + fConst10 * fTemp21;
			float fRec21 = fRec20[1] + fConst6 * fTemp21;
			float fTemp22 = std::fabs(fRec21);
			float fTemp23 = ((fTemp22 > fRec18[1]) ? fConst12 : fConst11);
			fRec18[0] = fTemp22 * (1.0f - fTemp23) + fRec18[1] * fTemp23;
			float fTemp24 = ((fTemp22 > fRec22[1]) ? fConst14 : fConst13);
			fRec22[0] = fTemp22 * (1.0f - fTemp24) + fRec22[1] * fTemp24;
			float fTemp25 = fRec8 - (fConst2 * fRec27[1] + fRec28[1]);
			fRec27[0] = fRec27[1] + fConst4 * fTemp25;
			float fTemp26 = fRec27[1] + fConst3 * fTemp25;
			fRec28[0] = fRec28[1] + fConst5 * fTemp26;
			float fRec29 = fRec28[1] + fConst1 * fTemp26;
			float fTemp27 = fRec29 - (fConst7 * fRec24[1] + fRec25[1]);
			fRec24[0] = fRec24[1] + fConst9 * fTemp27;
			float fTemp28 = fRec24[1] + fConst8 * fTemp27;
			fRec25[0] = fRec25[1] + fConst10 * fTemp28;
			float fRec26 = fTemp28;
			float fTemp29 = fRec29 - 2.828427f * fRec26;
			float fTemp30 = std::fabs(fTemp29);
			float fTemp31 = ((fTemp30 > fRec23[1]) ? fConst12 : fConst11);
			fRec23[0] = fTemp30 * (1.0f - fTemp31) + fRec23[1] * fTemp31;
			float fTemp32 = ((fTemp30 > fRec30[1]) ? fConst14 : fConst13);
			fRec30[0] = fTemp30 * (1.0f - fTemp32) + fRec30[1] * fTemp32;
			output0[i0] = FAUSTFLOAT(fTemp29 * std::max<float>(0.0f, std::min<float>(4.0f, fSlow2 * ((fRec30[0] - fRec23[0]) / (fRec23[0] + 0.005f)) + 1.0f)) + fRec21 * std::max<float>(0.0f, std::min<float>(4.0f, fSlow1 * ((fRec22[0] - fRec18[0]) / (fRec18[0] + 0.005f)) + 1.0f)) + fTemp16 * std::max<float>(0.0f, std::min<float>(4.0f, fSlow0 * ((fRec17[0] - fRec0[0]) / (fRec0[0] + 0.005f)) + 1.0f)));
			float fTemp33 = float(input1[i0]);
			float fTemp34 = fTemp33 - (fConst2 * fRec36[1] + fRec37[1]);
			fRec36[0] = fRec36[1] + fConst4 * fTemp34;
			float fTemp35 = fRec36[1] + fConst3 * fTemp34;
			fRec37[0] = fRec37[1] + fConst5 * fTemp35;
			float fRec38 = fTemp35;
			float fRec39 = fRec37[1] + fConst1 * fTemp35;
			float fTemp36 = fRec39 + 1.4142135f * fRec38;
			float fTemp37 = fTemp33 - (fTemp36 + fConst2 * fRec32[1] + fRec33[1]);
			fRec32[0] = fRec32[1] + fConst4 * fTemp37;
			float fTemp38 = fRec32[1] + fConst3 * fTemp37;
			fRec33[0] = fRec33[1] + fConst5 * fTemp38;
			float fRec34 = fTemp38;
			float fRec35 = fRec33[1] + fConst1 * fTemp38;
			float fTemp39 = fRec39 + fRec35;
			float fTemp40 = fRec38 + fRec34;
			float fTemp41 = 1.4142135f * fTemp40 + fTemp39;
			float fTemp42 = fTemp33 - (fTemp41 + fConst7 * fRec40[1] + fRec41[1]);
			fRec40[0] = fRec40[1] + fConst9 * fTemp42;
			float fTemp43 = fRec40[1] + fConst8 * fTemp42;
			fRec41[0] = fRec41[1] + fConst10 * fTemp43;
			float fRec42 = fTemp43;
			float fRec43 = fRec41[1] + fConst6 * fTemp43;
			float fTemp44 = fRec43 + fTemp39;
			float fTemp45 = fRec42 + fTemp40;
			float fTemp46 = 1.4142135f * fTemp45 + fTemp44;
			float fTemp47 = fTemp33 - (fTemp46 + fConst7 * fRec44[1] + fRec45[1]);
			fRec44[0] = fRec44[1] + fConst9 * fTemp47;
			float fTemp48 = fRec44[1] + fConst8 * fTemp47;
			fRec45[0] = fRec45[1] + fConst10 * fTemp48;
			float fRec46 = fTemp48;
			float fRec47 = fRec45[1] + fConst6 * fTemp48;
			float fTemp49 = fTemp33 - (1.4142135f * (fRec46 + fTemp45) + fRec47 + fTemp44);
			float fTemp50 = std::fabs(fTemp49);
			float fTemp51 = ((fTemp50 > fRec31[1]) ? fConst12 : fConst11);
			fRec31[0] = fTemp50 * (1.0f - fTemp51) + fRec31[1] * fTemp51;
			float fTemp52 = ((fTemp50 > fRec48[1]) ? fConst14 : fConst13);
			fRec48[0] = fTemp50 * (1.0f - fTemp52) + fRec48[1] * fTemp52;
			float fTemp53 = fRec43 - (fConst7 * fRec50[1] + fRec51[1]);
			fRec50[0] = fRec50[1] + fConst9 * fTemp53;
			float fTemp54 = fRec50[1] + fConst8 * fTemp53;
			fRec51[0] = fRec51[1] + fConst10 * fTemp54;
			float fRec52 = fRec51[1] + fConst6 * fTemp54;
			float fTemp55 = std::fabs(fRec52);
			float fTemp56 = ((fTemp55 > fRec49[1]) ? fConst12 : fConst11);
			fRec49[0] = fTemp55 * (1.0f - fTemp56) + fRec49[1] * fTemp56;
			float fTemp57 = ((fTemp55 > fRec53[1]) ? fConst14 : fConst13);
			fRec53[0] = fTemp55 * (1.0f - fTemp57) + fRec53[1] * fTemp57;
			float fTemp58 = fRec39 - (fConst2 * fRec58[1] + fRec59[1]);
			fRec58[0] = fRec58[1] + fConst4 * fTemp58;
			float fTemp59 = fRec58[1] + fConst3 * fTemp58;
			fRec59[0] = fRec59[1] + fConst5 * fTemp59;
			float fRec60 = fRec59[1] + fConst1 * fTemp59;
			float fTemp60 = fRec60 - (fConst7 * fRec55[1] + fRec56[1]);
			fRec55[0] = fRec55[1] + fConst9 * fTemp60;
			float fTemp61 = fRec55[1] + fConst8 * fTemp60;
			fRec56[0] = fRec56[1] + fConst10 * fTemp61;
			float fRec57 = fTemp61;
			float fTemp62 = fRec60 - 2.828427f * fRec57;
			float fTemp63 = std::fabs(fTemp62);
			float fTemp64 = ((fTemp63 > fRec54[1]) ? fConst12 : fConst11);
			fRec54[0] = fTemp63 * (1.0f - fTemp64) + fRec54[1] * fTemp64;
			float fTemp65 = ((fTemp63 > fRec61[1]) ? fConst14 : fConst13);
			fRec61[0] = fTemp63 * (1.0f - fTemp65) + fRec61[1] * fTemp65;
			output1[i0] = FAUSTFLOAT(fTemp62 * std::max<float>(0.0f, std::min<float>(4.0f, fSlow2 * ((fRec61[0] - fRec54[0]) / (fRec54[0] + 0.005f)) + 1.0f)) + fRec52 * std::max<float>(0.0f, std::min<float>(4.0f, fSlow1 * ((fRec53[0] - fRec49[0]) / (fRec49[0] + 0.005f)) + 1.0f)) + fTemp49 * std::max<float>(0.0f, std::min<float>(4.0f, fSlow0 * ((fRec48[0] - fRec31[0]) / (fRec31[0] + 0.005f)) + 1.0f)));
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec0[1] = fRec0[0];
			fRec17[1] = fRec17[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec18[1] = fRec18[0];
			fRec22[1] = fRec22[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec23[1] = fRec23[0];
			fRec30[1] = fRec30[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec31[1] = fRec31[0];
			fRec48[1] = fRec48[0];
			fRec50[1] = fRec50[0];
			fRec51[1] = fRec51[0];
			fRec49[1] = fRec49[0];
			fRec53[1] = fRec53[0];
			fRec58[1] = fRec58[0];
			fRec59[1] = fRec59[0];
			fRec55[1] = fRec55[0];
			fRec56[1] = fRec56[0];
			fRec54[1] = fRec54[0];
			fRec61[1] = fRec61[0];
		}
	}
};
dsp* makeFmx_transbands()    { return new Fmx_transbands(); }

class Flb_chaos : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec9[2];
	float fRec10[2];
	int iRec11[2];
	float fRec8[2];
	float fRec6[2];
	float fRec3[2];
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	float fConst3;
	FAUSTFLOAT fHslider2;
	float fRec0[2];
	float fRec1[2];
	float fRec12[2];
	float fRec13[2];
 public:
	Flb_chaos() {}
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
		fConst2 = 6.2831855f / fConst0;
		fConst3 = 628.31854f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.5f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(4.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec9[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec10[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec11[l3] = 0;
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
			fRec12[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec13[l11] = 0.0f;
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
	virtual Flb_chaos* clone() {
		return new Flb_chaos();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Reach", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider2, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.8f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0132f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Pace", &fHslider0, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0119f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow0, 1.5676547f)));
		float fSlow2 = fSlow1 + 1.0f;
		float fSlow3 = fConst2 * fSlow0;
		float fSlow4 = std::cos(fSlow3);
		float fSlow5 = std::sin(fSlow3);
		float fSlow6 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 + 1.0f));
		float fSlow7 = 2.0f * fSlow6;
		float fSlow8 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 * fSlow2 + 1.0f));
		float fSlow9 = 2.0f * fSlow8;
		float fSlow10 = 2.0f * fSlow1;
		float fSlow11 = float(fHslider1);
		float fSlow12 = 1.0f / float(fHslider2);
		float fSlow13 = std::max<float>(std::fabs(fSlow12), 1.0f);
		float fSlow14 = 1.0f / fSlow13;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fRec9[0] = fSlow5 * fRec10[1] + fSlow4 * fRec9[1];
			fRec10[0] = float(1 - iVec0[1]) + fSlow4 * fRec10[1] - fSlow5 * fRec9[1];
			iRec11[0] = 1103515245 * iRec11[1] + 12345;
			fRec8[0] = (((fRec9[1] <= 0.0f) & (fRec9[0] > 0.0f)) ? 4.656613e-10f * float(iRec11[0]) : fRec8[1]);
			float fTemp0 = fRec8[0] - fRec6[1];
			fRec6[0] = fRec6[1] + fSlow7 * fTemp0;
			float fRec7 = fRec6[1] + fSlow6 * fTemp0;
			float fTemp1 = fRec7 - (fSlow2 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow9 * fTemp1;
			float fTemp2 = fRec3[1] + fSlow8 * fTemp1;
			fRec4[0] = fRec4[1] + fSlow10 * fTemp2;
			float fRec5 = fRec4[1] + fSlow1 * fTemp2;
			float fTemp3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * std::pow(2e+01f, std::max<float>(0.0f, std::min<float>(1.0f, fSlow11 * fRec5 + 0.5f))), 1.5676547f)));
			float fTemp4 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp3 * (fSlow12 + fTemp3) + 1.0f));
			float fTemp5 = fRec0[1] + fSlow13 * fTemp3 * (float(input0[i0]) - fSlow14 * (fSlow12 * fRec0[1] + fSlow14 * (fSlow13 * fTemp3 * fRec0[1] + fRec1[1]))) * fTemp4;
			fRec0[0] = 2.0f * fTemp5 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow13 * fTemp3 * fTemp5) - fRec1[1];
			float fRec2 = fSlow14 * fTemp5;
			output0[i0] = FAUSTFLOAT(2.0f * fRec2);
			float fTemp6 = fRec12[1] + fSlow13 * fTemp3 * fTemp4 * (float(input1[i0]) - fSlow14 * (fSlow12 * fRec12[1] + fSlow14 * (fSlow13 * fTemp3 * fRec12[1] + fRec13[1])));
			fRec12[0] = 2.0f * fTemp6 - fRec12[1];
			fRec13[0] = 2.0f * (fRec13[1] + fSlow13 * fTemp3 * fTemp6) - fRec13[1];
			float fRec14 = fSlow14 * fTemp6;
			output1[i0] = FAUSTFLOAT(2.0f * fRec14);
			iVec0[1] = iVec0[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			iRec11[1] = iRec11[0];
			fRec8[1] = fRec8[0];
			fRec6[1] = fRec6[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
		}
	}
};
dsp* makeFlb_chaos()    { return new Flb_chaos(); }

/* link with : "" */
class Flb_resfb : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	int IOTA0;
	int iConst3;
	float fConst4;
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider3;
	float fRec0[65536];
	float fRec5[2];
	float fRec6[2];
	float fRec4[65536];
 public:
	Flb_resfb() {}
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
		float fConst2 = 0.5f * fConst0;
		iConst3 = int(fConst2) + 1;
		fConst4 = float(iConst3);
		fConst5 = fConst2 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4.2e+02f);
		fHslider1 = FAUSTFLOAT(3.0f);
		fHslider2 = FAUSTFLOAT(0.012f);
		fHslider3 = FAUSTFLOAT(1.6f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 65536; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec5[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 65536; l5 = l5 + 1) {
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
	virtual Flb_resfb* clone() {
		return new Flb_resfb();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Size", &fHslider2, FAUSTFLOAT(0.012f), FAUSTFLOAT(0.0005f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0001995f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Note", &fHslider0, FAUSTFLOAT(4.2e+02f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(3.94f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0115f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Feedback", &fHslider3, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.5f), FAUSTFLOAT(0.0025f));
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
		float fSlow5 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider2), fConst5));
		int iSlow6 = int(std::min<float>(fConst4, fSlow5));
		int iSlow7 = std::min<int>(iConst3, std::max<int>(0, iSlow6 + 1)) + 1;
		float fSlow8 = std::floor(fSlow5);
		float fSlow9 = fSlow5 - fSlow8;
		int iSlow10 = std::min<int>(iConst3, std::max<int>(0, iSlow6)) + 1;
		float fSlow11 = fSlow8 + (1.0f - fSlow5);
		float fSlow12 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * (fSlow1 + fSlow0) + 1.0f));
		float fSlow13 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fRec1[1] + fSlow12 * (fSlow11 * fRec0[(IOTA0 - iSlow10) & 65535] + fSlow9 * fRec0[(IOTA0 - iSlow7) & 65535] - fSlow4 * (fSlow1 * fRec1[1] + fSlow4 * (fSlow3 * fRec1[1] + fRec2[1])));
			fRec1[0] = 2.0f * fTemp0 - fRec1[1];
			fRec2[0] = 2.0f * (fRec2[1] + fSlow3 * fTemp0) - fRec2[1];
			float fRec3 = fSlow4 * fTemp0;
			fRec0[IOTA0 & 65535] = tanhf(0.9f * (float(input0[i0]) + fSlow13 * fRec3));
			output0[i0] = FAUSTFLOAT(fRec0[IOTA0 & 65535]);
			float fTemp1 = fRec5[1] + fSlow12 * (fSlow11 * fRec4[(IOTA0 - iSlow10) & 65535] + fSlow9 * fRec4[(IOTA0 - iSlow7) & 65535] - fSlow4 * (fSlow1 * fRec5[1] + fSlow4 * (fSlow3 * fRec5[1] + fRec6[1])));
			fRec5[0] = 2.0f * fTemp1 - fRec5[1];
			fRec6[0] = 2.0f * (fRec6[1] + fSlow3 * fTemp1) - fRec6[1];
			float fRec7 = fSlow4 * fTemp1;
			fRec4[IOTA0 & 65535] = tanhf(0.9f * (float(input1[i0]) + fSlow13 * fRec7));
			output1[i0] = FAUSTFLOAT(fRec4[IOTA0 & 65535]);
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFlb_resfb()    { return new Flb_resfb(); }

class Flb_pmodSIG0 {
  private:
	int iVec2[2];
	int iRec0[2];
  public:
	int getNumInputsFlb_pmodSIG0() {
		return 0;
	}
	int getNumOutputsFlb_pmodSIG0() {
		return 1;
	}
	void instanceInitFlb_pmodSIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec0[l3] = 0;
		}
	}
	void fillFlb_pmodSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec0[0] = (iVec2[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec2[1] = iVec2[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Flb_pmodSIG0* newFlb_pmodSIG0() { return (Flb_pmodSIG0*)new Flb_pmodSIG0(); }
static void deleteFlb_pmodSIG0(Flb_pmodSIG0* dsp) { delete dsp; }
static float ftbl0Flb_pmodSIG0[65536];
class Flb_pmod : public dsp {
 private:
	int IOTA0;
	float fVec0[1024];
	int iVec1[2];
	int fSampleRate;
	float fConst0;
	int iConst2;
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fConst4;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fVec3[1024];
 public:
	Flb_pmod() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Flb_pmodSIG0* sig0 = newFlb_pmodSIG0();
		sig0->instanceInitFlb_pmodSIG0(sample_rate);
		sig0->fillFlb_pmodSIG0(65536, ftbl0Flb_pmodSIG0);
		deleteFlb_pmodSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		fConst4 = 1.0f / fConst0;
		fConst5 = fConst1 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.8e+02f);
		fHslider1 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 1024; l0 = l0 + 1) {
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
		for (int l6 = 0; l6 < 1024; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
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
	virtual Flb_pmod* clone() {
		return new Flb_pmod();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Bend", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(5.0f), FAUSTFLOAT(2.5e+03f), FAUSTFLOAT(2.495f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst4 * float(fHslider0);
		float fSlow1 = 1.0737418e+09f * (fSlow0 - std::rint(fSlow0));
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(16777216.0f * (fSlow1 - fSlow2));
		int iSlow4 = int(fSlow2);
		float fSlow5 = 0.0018f * float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[IOTA0 & 1023] = fTemp0;
			iVec1[0] = 1;
			int iTemp1 = 1 - iVec1[1];
			int iTemp2 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp1) ? 0 : (iSlow4 + iRec1[1] + (iTemp2 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * ftbl0Flb_pmodSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))] + 0.002f), fConst5));
			int iTemp4 = int(std::min<float>(fConst3, fTemp3));
			int iTemp5 = std::min<int>(iConst2, std::max<int>(0, iTemp4 + 1));
			float fTemp6 = std::floor(fTemp3);
			float fTemp7 = fTemp3 - fTemp6;
			float fTemp8 = fTemp6 + (1.0f - fTemp3);
			int iTemp9 = std::min<int>(iConst2, std::max<int>(0, iTemp4));
			output0[i0] = FAUSTFLOAT(fVec0[(IOTA0 - iTemp9) & 1023] * fTemp8 + fTemp7 * fVec0[(IOTA0 - iTemp5) & 1023]);
			float fTemp10 = float(input1[i0]);
			fVec3[IOTA0 & 1023] = fTemp10;
			output1[i0] = FAUSTFLOAT(fTemp8 * fVec3[(IOTA0 - iTemp9) & 1023] + fTemp7 * fVec3[(IOTA0 - iTemp5) & 1023]);
			IOTA0 = IOTA0 + 1;
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
		}
	}
};
dsp* makeFlb_pmod()    { return new Flb_pmod(); }

class Flb_ampq : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fRec1[2];
 public:
	Flb_ampq() {}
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
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.05f);
		fHslider1 = FAUSTFLOAT(5.0f);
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
	virtual Flb_ampq* clone() {
		return new Flb_ampq();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Settle", &fHslider0, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.005f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.000595f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Steps", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(16.0f), FAUSTFLOAT(0.015f));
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
		float fSlow4 = 2.0f * fSlow3;
		float fSlow5 = 0.5f / fSlow3;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? fConst2 : fSlow2);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			output0[i0] = FAUSTFLOAT(fTemp0 * (fSlow5 * std::floor(fSlow4 * fRec0[0] + 0.5f) + 0.02f) / (fRec0[0] + 0.02f));
			float fTemp3 = float(input1[i0]);
			float fTemp4 = std::fabs(fTemp3);
			float fTemp5 = ((fTemp4 > fRec1[1]) ? fConst2 : fSlow2);
			fRec1[0] = fTemp4 * (1.0f - fTemp5) + fRec1[1] * fTemp5;
			output1[i0] = FAUSTFLOAT(fTemp3 * (fSlow5 * std::floor(fSlow4 * fRec1[0] + 0.5f) + 0.02f) / (fRec1[0] + 0.02f));
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFlb_ampq()    { return new Flb_ampq(); }

class Flb_polymetre : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	int iRec0[2];
	int iRec1[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fVec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider4;
	float fVec2[2];
	float fRec3[2];
 public:
	Flb_polymetre() {}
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
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(3.0f);
		fHslider2 = FAUSTFLOAT(1.5f);
		fHslider3 = FAUSTFLOAT(0.9f);
		fHslider4 = FAUSTFLOAT(4.0f);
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
			fVec2[l5] = 0.0f;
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
	virtual Flb_polymetre* clone() {
		return new Flb_polymetre();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Left", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->addHorizontalSlider("Right", &fHslider4, FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider3, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Bar", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0029f));
		ui_interface->declare(&fHslider2, "5", "");
		ui_interface->addHorizontalSlider("Shape", &fHslider2, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.2f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0058f));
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
		float fSlow5 = 5.9604645e-08f * float(fHslider1);
		float fSlow6 = float(fHslider2);
		float fSlow7 = float(fHslider3);
		float fSlow8 = 5.9604645e-08f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow4 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec0[0] >> 6);
			float fTemp3 = fSlow5 * fTemp2;
			float fTemp4 = fSlow7 * (1.0f - std::pow(std::floor(fTemp3) + (1.0f - fTemp3), fSlow6));
			float fTemp5 = 1.0f - fTemp4;
			fVec1[0] = fTemp5;
			fRec2[0] = 0.98f * (fRec2[1] + std::min<float>(3.4028235e+38f, fTemp4 + fVec1[1] + -1.0f));
			output0[i0] = FAUSTFLOAT(float(input0[i0]) * (fRec2[0] + fTemp5));
			float fTemp6 = fSlow8 * fTemp2;
			float fTemp7 = fSlow7 * (1.0f - std::pow(std::floor(fTemp6) + (1.0f - fTemp6), fSlow6));
			float fTemp8 = 1.0f - fTemp7;
			fVec2[0] = fTemp8;
			fRec3[0] = 0.98f * (fRec3[1] + std::min<float>(3.4028235e+38f, fTemp7 + fVec2[1] + -1.0f));
			output1[i0] = FAUSTFLOAT(float(input1[i0]) * (fRec3[0] + fTemp8));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			fVec2[1] = fVec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFlb_polymetre()    { return new Flb_polymetre(); }

class Flb_waveletsSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFlb_waveletsSIG0() {
		return 0;
	}
	int getNumOutputsFlb_waveletsSIG0() {
		return 1;
	}
	void instanceInitFlb_waveletsSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFlb_waveletsSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Flb_waveletsSIG0* newFlb_waveletsSIG0() { return (Flb_waveletsSIG0*)new Flb_waveletsSIG0(); }
static void deleteFlb_waveletsSIG0(Flb_waveletsSIG0* dsp) { delete dsp; }
class Flb_waveletsSIG1 {
  private:
	int iVec2[2];
	int iRec3[2];
  public:
	int getNumInputsFlb_waveletsSIG1() {
		return 0;
	}
	int getNumOutputsFlb_waveletsSIG1() {
		return 1;
	}
	void instanceInitFlb_waveletsSIG1(int sample_rate) {
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iVec2[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec3[l6] = 0;
		}
	}
	void fillFlb_waveletsSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec2[0] = 1;
			iRec3[0] = (iVec2[1] + iRec3[1]) % 65536;
			table[i2] = std::cos(9.58738e-05f * float(iRec3[0]));
			iVec2[1] = iVec2[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Flb_waveletsSIG1* newFlb_waveletsSIG1() { return (Flb_waveletsSIG1*)new Flb_waveletsSIG1(); }
static void deleteFlb_waveletsSIG1(Flb_waveletsSIG1* dsp) { delete dsp; }
static float ftbl0Flb_waveletsSIG0[65536];
static float ftbl1Flb_waveletsSIG1[65536];
class Flb_wavelets : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	float fConst2;
	float fConst3;
	float fRec4[2];
	float fRec5[2];
	float fConst4;
	float fConst5;
	float fRec7[2];
	float fRec8[2];
	float fConst6;
	float fConst7;
	float fRec10[2];
	float fRec11[2];
	float fConst8;
	float fConst9;
	float fRec13[2];
	float fRec14[2];
	float fConst10;
	float fConst11;
	float fRec16[2];
	float fRec17[2];
	FAUSTFLOAT fHslider1;
	float fConst12;
	float fConst13;
	float fRec19[2];
	float fRec20[2];
	float fConst14;
	float fConst15;
	float fRec22[2];
	float fRec23[2];
	float fConst16;
	float fConst17;
	float fRec25[2];
	float fRec26[2];
	float fConst18;
	float fConst19;
	float fRec28[2];
	float fRec29[2];
	float fConst20;
	float fConst21;
	float fRec31[2];
	float fRec32[2];
 public:
	Flb_wavelets() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Flb_waveletsSIG0* sig0 = newFlb_waveletsSIG0();
		sig0->instanceInitFlb_waveletsSIG0(sample_rate);
		sig0->fillFlb_waveletsSIG0(65536, ftbl0Flb_waveletsSIG0);
		Flb_waveletsSIG1* sig1 = newFlb_waveletsSIG1();
		sig1->instanceInitFlb_waveletsSIG1(sample_rate);
		sig1->fillFlb_waveletsSIG1(65536, ftbl1Flb_waveletsSIG1);
		deleteFlb_waveletsSIG0(sig0);
		deleteFlb_waveletsSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(28477.73f / fConst0, 1.5676547f)));
		fConst3 = fConst2 * std::min<float>(3.4028235e+38f, 1.0f / (fConst2 * (fConst2 + 0.5f) + 1.0f));
		fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(10460.14f / fConst0, 1.5676547f)));
		fConst5 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * (fConst4 + 0.5f) + 1.0f));
		fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(3842.1082f / fConst0, 1.5676547f)));
		fConst7 = fConst6 * std::min<float>(3.4028235e+38f, 1.0f / (fConst6 * (fConst6 + 0.5f) + 1.0f));
		fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(1411.2427f / fConst0, 1.5676547f)));
		fConst9 = fConst8 * std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst8 + 0.5f) + 1.0f));
		fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(518.3628f / fConst0, 1.5676547f)));
		fConst11 = fConst10 * std::min<float>(3.4028235e+38f, 1.0f / (fConst10 * (fConst10 + 0.5f) + 1.0f));
		fConst12 = std::tan(std::max<float>(0.0f, std::min<float>(17259.23f / fConst0, 1.5676547f)));
		fConst13 = fConst12 * std::min<float>(3.4028235e+38f, 1.0f / (fConst12 * (fConst12 + 0.5f) + 1.0f));
		fConst14 = std::tan(std::max<float>(0.0f, std::min<float>(6339.4785f / fConst0, 1.5676547f)));
		fConst15 = fConst14 * std::min<float>(3.4028235e+38f, 1.0f / (fConst14 * (fConst14 + 0.5f) + 1.0f));
		fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(2328.5505f / fConst0, 1.5676547f)));
		fConst17 = fConst16 * std::min<float>(3.4028235e+38f, 1.0f / (fConst16 * (fConst16 + 0.5f) + 1.0f));
		fConst18 = std::tan(std::max<float>(0.0f, std::min<float>(855.2986f / fConst0, 1.5676547f)));
		fConst19 = fConst18 * std::min<float>(3.4028235e+38f, 1.0f / (fConst18 * (fConst18 + 0.5f) + 1.0f));
		fConst20 = std::tan(std::max<float>(0.0f, std::min<float>(314.15927f / fConst0, 1.5676547f)));
		fConst21 = fConst20 * std::min<float>(3.4028235e+38f, 1.0f / (fConst20 * (fConst20 + 0.5f) + 1.0f));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(0.9f);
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
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec5[l8] = 0.0f;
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
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec16[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec17[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec19[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec20[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec22[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec23[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec25[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec26[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec28[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec29[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec31[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec32[l26] = 0.0f;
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
	virtual Flb_wavelets* clone() {
		return new Flb_wavelets();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Shuffle", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.02f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00598f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Apart", &fHslider1, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow5 = 1.0f - float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535));
			float fTemp3 = ftbl0Flb_waveletsSIG0[iTemp2];
			float fTemp4 = ftbl1Flb_waveletsSIG1[iTemp2];
			float fTemp5 = float(input0[i0]) + float(input1[i0]);
			float fTemp6 = fRec4[1] + fConst3 * (0.5f * (fTemp5 - fRec4[1]) - (fConst2 * fRec4[1] + fRec5[1]));
			fRec4[0] = 2.0f * fTemp6 - fRec4[1];
			fRec5[0] = 2.0f * (fRec5[1] + fConst2 * fTemp6) - fRec5[1];
			float fRec6 = fTemp6;
			float fTemp7 = fRec7[1] + fConst5 * (0.5f * (fTemp5 - fRec7[1]) - (fConst4 * fRec7[1] + fRec8[1]));
			fRec7[0] = 2.0f * fTemp7 - fRec7[1];
			fRec8[0] = 2.0f * (fRec8[1] + fConst4 * fTemp7) - fRec8[1];
			float fRec9 = fTemp7;
			float fTemp8 = fRec10[1] + fConst7 * (0.5f * (fTemp5 - fRec10[1]) - (fConst6 * fRec10[1] + fRec11[1]));
			fRec10[0] = 2.0f * fTemp8 - fRec10[1];
			fRec11[0] = 2.0f * (fRec11[1] + fConst6 * fTemp8) - fRec11[1];
			float fRec12 = fTemp8;
			float fTemp9 = fRec13[1] + fConst9 * (0.5f * (fTemp5 - fRec13[1]) - (fConst8 * fRec13[1] + fRec14[1]));
			fRec13[0] = 2.0f * fTemp9 - fRec13[1];
			fRec14[0] = 2.0f * (fRec14[1] + fConst8 * fTemp9) - fRec14[1];
			float fRec15 = fTemp9;
			float fTemp10 = fRec16[1] + fConst11 * (0.5f * (fTemp5 - fRec16[1]) - (fConst10 * fRec16[1] + fRec17[1]));
			fRec16[0] = 2.0f * fTemp10 - fRec16[1];
			fRec17[0] = 2.0f * (fRec17[1] + fConst10 * fTemp10) - fRec17[1];
			float fRec18 = fTemp10;
			float fTemp11 = fRec18 * (0.4f * (0.5403023f * fTemp3 + 0.84147096f * fTemp4) + 1.0f) + fRec15 * (0.4f * (0.14112f * fTemp4 - 0.9899925f * fTemp3) + 1.0f) + fRec12 * (0.4f * (0.2836622f * fTemp3 - 0.9589243f * fTemp4) + 1.0f) + fRec9 * (0.4f * (0.75390226f * fTemp3 + 0.6569866f * fTemp4) + 1.0f) + fRec6 * (0.4f * (0.4121185f * fTemp4 - 0.91113025f * fTemp3) + 1.0f);
			float fTemp12 = fRec19[1] + fConst13 * (0.5f * (fTemp5 - fRec19[1]) - (fConst12 * fRec19[1] + fRec20[1]));
			fRec19[0] = 2.0f * fTemp12 - fRec19[1];
			fRec20[0] = 2.0f * (fRec20[1] + fConst12 * fTemp12) - fRec20[1];
			float fRec21 = fTemp12;
			float fTemp13 = fRec22[1] + fConst15 * (0.5f * (fTemp5 - fRec22[1]) - (fConst14 * fRec22[1] + fRec23[1]));
			fRec22[0] = 2.0f * fTemp13 - fRec22[1];
			fRec23[0] = 2.0f * (fRec23[1] + fConst14 * fTemp13) - fRec23[1];
			float fRec24 = fTemp13;
			float fTemp14 = fRec25[1] + fConst17 * (0.5f * (fTemp5 - fRec25[1]) - (fConst16 * fRec25[1] + fRec26[1]));
			fRec25[0] = 2.0f * fTemp14 - fRec25[1];
			fRec26[0] = 2.0f * (fRec26[1] + fConst16 * fTemp14) - fRec26[1];
			float fRec27 = fTemp14;
			float fTemp15 = fRec28[1] + fConst19 * (0.5f * (fTemp5 - fRec28[1]) - (fConst18 * fRec28[1] + fRec29[1]));
			fRec28[0] = 2.0f * fTemp15 - fRec28[1];
			fRec29[0] = 2.0f * (fRec29[1] + fConst18 * fTemp15) - fRec29[1];
			float fRec30 = fTemp15;
			float fTemp16 = fRec31[1] + fConst21 * (0.5f * (fTemp5 - fRec31[1]) - (fConst20 * fRec31[1] + fRec32[1]));
			fRec31[0] = 2.0f * fTemp16 - fRec31[1];
			fRec32[0] = 2.0f * (fRec32[1] + fConst20 * fTemp16) - fRec32[1];
			float fRec33 = fTemp16;
			float fTemp17 = fRec33 * (0.4f * fTemp3 + 1.0f) + fRec30 * (0.4f * (0.9092974f * fTemp4 - 0.41614684f * fTemp3) + 1.0f) + fRec27 * (1.0f - 0.4f * (0.6536436f * fTemp3 + 0.7568025f * fTemp4)) + fRec24 * (0.4f * (0.96017027f * fTemp3 - 0.2794155f * fTemp4) + 1.0f) + fRec21 * (0.4f * (0.98935825f * fTemp4 - 0.14550003f * fTemp3) + 1.0f);
			output0[i0] = FAUSTFLOAT(1.4f * (fTemp17 + fSlow5 * fTemp11));
			output1[i0] = FAUSTFLOAT(1.4f * (fTemp11 + fSlow5 * fTemp17));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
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
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
		}
	}
};
dsp* makeFlb_wavelets()    { return new Flb_wavelets(); }

class Flb_ringsum : public dsp {
 private:
	float fRec11[3];
	float fRec10[3];
	float fRec9[3];
	float fRec8[3];
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec12[2];
	float fRec13[2];
	float fRec17[3];
	float fRec16[3];
	float fRec15[3];
	float fRec14[3];
	float fVec1[2];
	float fRec7[3];
	float fRec6[3];
	float fRec5[3];
	float fRec4[3];
	float fConst2;
	float fRec18[2];
	float fRec19[2];
	float fRec23[3];
	float fRec22[3];
	float fRec21[3];
	float fRec20[3];
	float fVec2[2];
	float fRec3[3];
	float fRec2[3];
	float fRec1[3];
	float fRec0[3];
	float fConst3;
	float fRec24[2];
	float fRec25[2];
	float fRec29[3];
	float fRec28[3];
	float fRec27[3];
	float fRec26[3];
	float fVec3[2];
	FAUSTFLOAT fHslider1;
	float fRec41[3];
	float fRec40[3];
	float fRec39[3];
	float fRec38[3];
	float fRec45[3];
	float fRec44[3];
	float fRec43[3];
	float fRec42[3];
	float fVec4[2];
	float fRec37[3];
	float fRec36[3];
	float fRec35[3];
	float fRec34[3];
	float fRec49[3];
	float fRec48[3];
	float fRec47[3];
	float fRec46[3];
	float fVec5[2];
	float fRec33[3];
	float fRec32[3];
	float fRec31[3];
	float fRec30[3];
	float fRec53[3];
	float fRec52[3];
	float fRec51[3];
	float fRec50[3];
	float fVec6[2];
 public:
	Flb_ringsum() {}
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
		fConst2 = 12.566371f / fConst0;
		fConst3 = 18.849556f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(55.0f);
		fHslider1 = FAUSTFLOAT(0.7f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 3; l0 = l0 + 1) {
			fRec11[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 3; l1 = l1 + 1) {
			fRec10[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 3; l2 = l2 + 1) {
			fRec9[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 3; l3 = l3 + 1) {
			fRec8[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec0[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec12[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec13[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 3; l7 = l7 + 1) {
			fRec17[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 3; l8 = l8 + 1) {
			fRec16[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 3; l9 = l9 + 1) {
			fRec15[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 3; l10 = l10 + 1) {
			fRec14[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec1[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 3; l12 = l12 + 1) {
			fRec7[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 3; l13 = l13 + 1) {
			fRec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 3; l14 = l14 + 1) {
			fRec5[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 3; l15 = l15 + 1) {
			fRec4[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec18[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec19[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 3; l18 = l18 + 1) {
			fRec23[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 3; l19 = l19 + 1) {
			fRec22[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 3; l20 = l20 + 1) {
			fRec21[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 3; l21 = l21 + 1) {
			fRec20[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fVec2[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 3; l23 = l23 + 1) {
			fRec3[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 3; l24 = l24 + 1) {
			fRec2[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 3; l25 = l25 + 1) {
			fRec1[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 3; l26 = l26 + 1) {
			fRec0[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec24[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec25[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 3; l29 = l29 + 1) {
			fRec29[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 3; l30 = l30 + 1) {
			fRec28[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 3; l31 = l31 + 1) {
			fRec27[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 3; l32 = l32 + 1) {
			fRec26[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fVec3[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 3; l34 = l34 + 1) {
			fRec41[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 3; l35 = l35 + 1) {
			fRec40[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 3; l36 = l36 + 1) {
			fRec39[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 3; l37 = l37 + 1) {
			fRec38[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 3; l38 = l38 + 1) {
			fRec45[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 3; l39 = l39 + 1) {
			fRec44[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 3; l40 = l40 + 1) {
			fRec43[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 3; l41 = l41 + 1) {
			fRec42[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fVec4[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 3; l43 = l43 + 1) {
			fRec37[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 3; l44 = l44 + 1) {
			fRec36[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 3; l45 = l45 + 1) {
			fRec35[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 3; l46 = l46 + 1) {
			fRec34[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 3; l47 = l47 + 1) {
			fRec49[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 3; l48 = l48 + 1) {
			fRec48[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 3; l49 = l49 + 1) {
			fRec47[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 3; l50 = l50 + 1) {
			fRec46[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fVec5[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 3; l52 = l52 + 1) {
			fRec33[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 3; l53 = l53 + 1) {
			fRec32[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 3; l54 = l54 + 1) {
			fRec31[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 3; l55 = l55 + 1) {
			fRec30[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 3; l56 = l56 + 1) {
			fRec53[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 3; l57 = l57 + 1) {
			fRec52[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 3; l58 = l58 + 1) {
			fRec51[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 3; l59 = l59 + 1) {
			fRec50[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fVec6[l60] = 0.0f;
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
	virtual Flb_ringsum* clone() {
		return new Flb_ringsum();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Step", &fHslider0, FAUSTFLOAT(55.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(4e+02f), FAUSTFLOAT(0.399f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Ghosts", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst1 * fSlow0;
		float fSlow2 = std::cos(fSlow1);
		float fSlow3 = std::sin(fSlow1);
		float fSlow4 = fConst2 * fSlow0;
		float fSlow5 = std::cos(fSlow4);
		float fSlow6 = std::sin(fSlow4);
		float fSlow7 = fConst3 * fSlow0;
		float fSlow8 = std::cos(fSlow7);
		float fSlow9 = std::sin(fSlow7);
		float fSlow10 = float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fRec11[0] = fTemp0 + 0.1617585f * fRec11[2];
			fRec10[0] = 0.1617585f * fRec11[0] + 0.73302895f * fRec10[2] - fRec11[2];
			fRec9[0] = 0.73302895f * fRec10[0] + 0.9453497f * fRec9[2] - fRec10[2];
			fRec8[0] = 0.9453497f * fRec9[0] + 0.99059916f * fRec8[2] - fRec9[2];
			iVec0[0] = 1;
			fRec12[0] = fSlow3 * fRec13[1] + fSlow2 * fRec12[1];
			float fTemp1 = float(1 - iVec0[1]);
			fRec13[0] = fTemp1 + fSlow2 * fRec13[1] - fSlow3 * fRec12[1];
			float fTemp2 = fRec13[0] * (0.99059916f * fRec8[0] - fRec8[2]);
			fRec17[0] = fTemp0 + 0.47940087f * fRec17[2];
			fRec16[0] = 0.47940087f * fRec17[0] + 0.8762185f * fRec16[2] - fRec17[2];
			fRec15[0] = 0.8762185f * fRec16[0] + 0.9765976f * fRec15[2] - fRec16[2];
			fRec14[0] = 0.9765976f * fRec15[0] + 0.9974992f * fRec14[2] - fRec15[2];
			fVec1[0] = 0.9974992f * fRec14[0] - fRec14[2];
			float fTemp3 = 0.5f * fTemp0 + fRec12[0] * fVec1[1];
			fRec7[0] = fTemp3 + 0.1617585f * fRec7[2] - fTemp2;
			fRec6[0] = 0.1617585f * fRec7[0] + 0.73302895f * fRec6[2] - fRec7[2];
			fRec5[0] = 0.73302895f * fRec6[0] + 0.9453497f * fRec5[2] - fRec6[2];
			fRec4[0] = 0.9453497f * fRec5[0] + 0.99059916f * fRec4[2] - fRec5[2];
			fRec18[0] = fSlow6 * fRec19[1] + fSlow5 * fRec18[1];
			fRec19[0] = fTemp1 + fSlow5 * fRec19[1] - fSlow6 * fRec18[1];
			float fTemp4 = fRec19[0] * (0.99059916f * fRec4[0] - fRec4[2]);
			fRec23[0] = fTemp3 + 0.47940087f * fRec23[2] - fTemp2;
			fRec22[0] = 0.47940087f * fRec23[0] + 0.8762185f * fRec22[2] - fRec23[2];
			fRec21[0] = 0.8762185f * fRec22[0] + 0.9765976f * fRec21[2] - fRec22[2];
			fRec20[0] = 0.9765976f * fRec21[0] + 0.9974992f * fRec20[2] - fRec21[2];
			fVec2[0] = 0.9974992f * fRec20[0] - fRec20[2];
			float fTemp5 = 0.5f * (fTemp3 - fTemp2) + fRec18[0] * fVec2[1];
			fRec3[0] = fTemp5 + 0.1617585f * fRec3[2] - fTemp4;
			fRec2[0] = 0.1617585f * fRec3[0] + 0.73302895f * fRec2[2] - fRec3[2];
			fRec1[0] = 0.73302895f * fRec2[0] + 0.9453497f * fRec1[2] - fRec2[2];
			fRec0[0] = 0.9453497f * fRec1[0] + 0.99059916f * fRec0[2] - fRec1[2];
			fRec24[0] = fSlow9 * fRec25[1] + fSlow8 * fRec24[1];
			fRec25[0] = fTemp1 + fSlow8 * fRec25[1] - fSlow9 * fRec24[1];
			fRec29[0] = fTemp5 + 0.47940087f * fRec29[2] - fTemp4;
			fRec28[0] = 0.47940087f * fRec29[0] + 0.8762185f * fRec28[2] - fRec29[2];
			fRec27[0] = 0.8762185f * fRec28[0] + 0.9765976f * fRec27[2] - fRec28[2];
			fRec26[0] = 0.9765976f * fRec27[0] + 0.9974992f * fRec26[2] - fRec27[2];
			fVec3[0] = 0.9974992f * fRec26[0] - fRec26[2];
			output0[i0] = FAUSTFLOAT(0.6f * fTemp0 + fSlow10 * (0.5f * (fTemp5 - fTemp4) + fRec24[0] * fVec3[1] - fRec25[0] * (0.99059916f * fRec0[0] - fRec0[2])));
			float fTemp6 = float(input1[i0]);
			fRec41[0] = fTemp6 + 0.1617585f * fRec41[2];
			fRec40[0] = 0.1617585f * fRec41[0] + 0.73302895f * fRec40[2] - fRec41[2];
			fRec39[0] = 0.73302895f * fRec40[0] + 0.9453497f * fRec39[2] - fRec40[2];
			fRec38[0] = 0.9453497f * fRec39[0] + 0.99059916f * fRec38[2] - fRec39[2];
			float fTemp7 = fRec13[0] * (0.99059916f * fRec38[0] - fRec38[2]);
			fRec45[0] = fTemp6 + 0.47940087f * fRec45[2];
			fRec44[0] = 0.47940087f * fRec45[0] + 0.8762185f * fRec44[2] - fRec45[2];
			fRec43[0] = 0.8762185f * fRec44[0] + 0.9765976f * fRec43[2] - fRec44[2];
			fRec42[0] = 0.9765976f * fRec43[0] + 0.9974992f * fRec42[2] - fRec43[2];
			fVec4[0] = 0.9974992f * fRec42[0] - fRec42[2];
			float fTemp8 = 0.5f * fTemp6 + fRec12[0] * fVec4[1];
			fRec37[0] = fTemp8 + 0.1617585f * fRec37[2] - fTemp7;
			fRec36[0] = 0.1617585f * fRec37[0] + 0.73302895f * fRec36[2] - fRec37[2];
			fRec35[0] = 0.73302895f * fRec36[0] + 0.9453497f * fRec35[2] - fRec36[2];
			fRec34[0] = 0.9453497f * fRec35[0] + 0.99059916f * fRec34[2] - fRec35[2];
			float fTemp9 = fRec19[0] * (0.99059916f * fRec34[0] - fRec34[2]);
			fRec49[0] = fTemp8 + 0.47940087f * fRec49[2] - fTemp7;
			fRec48[0] = 0.47940087f * fRec49[0] + 0.8762185f * fRec48[2] - fRec49[2];
			fRec47[0] = 0.8762185f * fRec48[0] + 0.9765976f * fRec47[2] - fRec48[2];
			fRec46[0] = 0.9765976f * fRec47[0] + 0.9974992f * fRec46[2] - fRec47[2];
			fVec5[0] = 0.9974992f * fRec46[0] - fRec46[2];
			float fTemp10 = 0.5f * (fTemp8 - fTemp7) + fRec18[0] * fVec5[1];
			fRec33[0] = fTemp10 + 0.1617585f * fRec33[2] - fTemp9;
			fRec32[0] = 0.1617585f * fRec33[0] + 0.73302895f * fRec32[2] - fRec33[2];
			fRec31[0] = 0.73302895f * fRec32[0] + 0.9453497f * fRec31[2] - fRec32[2];
			fRec30[0] = 0.9453497f * fRec31[0] + 0.99059916f * fRec30[2] - fRec31[2];
			fRec53[0] = fTemp10 + 0.47940087f * fRec53[2] - fTemp9;
			fRec52[0] = 0.47940087f * fRec53[0] + 0.8762185f * fRec52[2] - fRec53[2];
			fRec51[0] = 0.8762185f * fRec52[0] + 0.9765976f * fRec51[2] - fRec52[2];
			fRec50[0] = 0.9765976f * fRec51[0] + 0.9974992f * fRec50[2] - fRec51[2];
			fVec6[0] = 0.9974992f * fRec50[0] - fRec50[2];
			output1[i0] = FAUSTFLOAT(0.6f * fTemp6 + fSlow10 * (0.5f * (fTemp10 - fTemp9) + fRec24[0] * fVec6[1] - fRec25[0] * (0.99059916f * fRec30[0] - fRec30[2])));
			fRec11[2] = fRec11[1];
			fRec11[1] = fRec11[0];
			fRec10[2] = fRec10[1];
			fRec10[1] = fRec10[0];
			fRec9[2] = fRec9[1];
			fRec9[1] = fRec9[0];
			fRec8[2] = fRec8[1];
			fRec8[1] = fRec8[0];
			iVec0[1] = iVec0[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec17[2] = fRec17[1];
			fRec17[1] = fRec17[0];
			fRec16[2] = fRec16[1];
			fRec16[1] = fRec16[0];
			fRec15[2] = fRec15[1];
			fRec15[1] = fRec15[0];
			fRec14[2] = fRec14[1];
			fRec14[1] = fRec14[0];
			fVec1[1] = fVec1[0];
			fRec7[2] = fRec7[1];
			fRec7[1] = fRec7[0];
			fRec6[2] = fRec6[1];
			fRec6[1] = fRec6[0];
			fRec5[2] = fRec5[1];
			fRec5[1] = fRec5[0];
			fRec4[2] = fRec4[1];
			fRec4[1] = fRec4[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec23[2] = fRec23[1];
			fRec23[1] = fRec23[0];
			fRec22[2] = fRec22[1];
			fRec22[1] = fRec22[0];
			fRec21[2] = fRec21[1];
			fRec21[1] = fRec21[0];
			fRec20[2] = fRec20[1];
			fRec20[1] = fRec20[0];
			fVec2[1] = fVec2[0];
			fRec3[2] = fRec3[1];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec29[2] = fRec29[1];
			fRec29[1] = fRec29[0];
			fRec28[2] = fRec28[1];
			fRec28[1] = fRec28[0];
			fRec27[2] = fRec27[1];
			fRec27[1] = fRec27[0];
			fRec26[2] = fRec26[1];
			fRec26[1] = fRec26[0];
			fVec3[1] = fVec3[0];
			fRec41[2] = fRec41[1];
			fRec41[1] = fRec41[0];
			fRec40[2] = fRec40[1];
			fRec40[1] = fRec40[0];
			fRec39[2] = fRec39[1];
			fRec39[1] = fRec39[0];
			fRec38[2] = fRec38[1];
			fRec38[1] = fRec38[0];
			fRec45[2] = fRec45[1];
			fRec45[1] = fRec45[0];
			fRec44[2] = fRec44[1];
			fRec44[1] = fRec44[0];
			fRec43[2] = fRec43[1];
			fRec43[1] = fRec43[0];
			fRec42[2] = fRec42[1];
			fRec42[1] = fRec42[0];
			fVec4[1] = fVec4[0];
			fRec37[2] = fRec37[1];
			fRec37[1] = fRec37[0];
			fRec36[2] = fRec36[1];
			fRec36[1] = fRec36[0];
			fRec35[2] = fRec35[1];
			fRec35[1] = fRec35[0];
			fRec34[2] = fRec34[1];
			fRec34[1] = fRec34[0];
			fRec49[2] = fRec49[1];
			fRec49[1] = fRec49[0];
			fRec48[2] = fRec48[1];
			fRec48[1] = fRec48[0];
			fRec47[2] = fRec47[1];
			fRec47[1] = fRec47[0];
			fRec46[2] = fRec46[1];
			fRec46[1] = fRec46[0];
			fVec5[1] = fVec5[0];
			fRec33[2] = fRec33[1];
			fRec33[1] = fRec33[0];
			fRec32[2] = fRec32[1];
			fRec32[1] = fRec32[0];
			fRec31[2] = fRec31[1];
			fRec31[1] = fRec31[0];
			fRec30[2] = fRec30[1];
			fRec30[1] = fRec30[0];
			fRec53[2] = fRec53[1];
			fRec53[1] = fRec53[0];
			fRec52[2] = fRec52[1];
			fRec52[1] = fRec52[0];
			fRec51[2] = fRec51[1];
			fRec51[1] = fRec51[0];
			fRec50[2] = fRec50[1];
			fRec50[1] = fRec50[0];
			fVec6[1] = fVec6[0];
		}
	}
};
dsp* makeFlb_ringsum()    { return new Flb_ringsum(); }

class Flb_decimflowSIG0 {
  private:
	int iVec1[2];
	int iRec5[2];
  public:
	int getNumInputsFlb_decimflowSIG0() {
		return 0;
	}
	int getNumOutputsFlb_decimflowSIG0() {
		return 1;
	}
	void instanceInitFlb_decimflowSIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec5[l2] = 0;
		}
	}
	void fillFlb_decimflowSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec5[0] = (iVec1[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec1[1] = iVec1[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Flb_decimflowSIG0* newFlb_decimflowSIG0() { return (Flb_decimflowSIG0*)new Flb_decimflowSIG0(); }
static void deleteFlb_decimflowSIG0(Flb_decimflowSIG0* dsp) { delete dsp; }
static float ftbl0Flb_decimflowSIG0[65536];
class Flb_decimflow : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider2;
	int iRec3[2];
	int iRec4[2];
	float fVec2[2];
	float fRec2[2];
	float fConst3;
	float fConst4;
	float fRec0[2];
	float fRec10[2];
	float fRec8[2];
 public:
	Flb_decimflow() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Flb_decimflowSIG0* sig0 = newFlb_decimflowSIG0();
		sig0->instanceInitFlb_decimflowSIG0(sample_rate);
		sig0->fillFlb_decimflowSIG0(65536, ftbl0Flb_decimflowSIG0);
		deleteFlb_decimflowSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		float fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(37699.113f / fConst0, 1.5676547f)));
		fConst3 = fConst2 * std::min<float>(3.4028235e+38f, 1.0f / (fConst2 + 1.0f));
		fConst4 = 2.0f * fConst3;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(6.0f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(9e+03f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec6[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec7[l4] = 0;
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
			fRec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec0[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec10[l10] = 0.0f;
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
	virtual Flb_decimflow* clone() {
		return new Flb_decimflow();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider2, FAUSTFLOAT(9e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(2.4e+04f), FAUSTFLOAT(23.5f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Range", &fHslider0, FAUSTFLOAT(6.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.019f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.02f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00798f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst1 * float(fHslider1);
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow5 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = fConst1 * std::min<float>(4e+04f, fSlow6 * std::pow(fSlow0, ftbl0Flb_decimflowSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))]));
			float fTemp3 = 1.0737418e+09f * (fTemp2 - std::rint(fTemp2));
			float fTemp4 = std::floor(fTemp3);
			int iTemp5 = iRec4[1] + int(16777216.0f * (fTemp3 - fTemp4));
			iRec3[0] = ((iTemp0) ? 0 : (iRec3[1] + int(fTemp4) + (iTemp5 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp5 & 16777215);
			float fTemp6 = float(iRec3[0] >> 6);
			fVec2[0] = fTemp6;
			int iTemp7 = float((5.9604645e-08f * (fTemp6 - fVec2[1])) < 0.0f) > 0.5f;
			fRec2[0] = ((iTemp7) ? float(input0[i0]) : fRec2[1]);
			float fTemp8 = fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fConst4 * fTemp8;
			float fRec1 = fRec0[1] + fConst3 * fTemp8;
			output0[i0] = FAUSTFLOAT(fRec1);
			fRec10[0] = ((iTemp7) ? float(input1[i0]) : fRec10[1]);
			float fTemp9 = fRec10[0] - fRec8[1];
			fRec8[0] = fRec8[1] + fConst4 * fTemp9;
			float fRec9 = fRec8[1] + fConst3 * fTemp9;
			output1[i0] = FAUSTFLOAT(fRec9);
			iVec0[1] = iVec0[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec2[1] = fVec2[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec10[1] = fRec10[0];
			fRec8[1] = fRec8[0];
		}
	}
};
dsp* makeFlb_decimflow()    { return new Flb_decimflow(); }

static float Flb_gravity_faustpower7_f(float value) {
	return value * value * value * value * value * value * value;
}
static float Flb_gravity_faustpower5_f(float value) {
	return value * value * value * value * value;
}
static float Flb_gravity_faustpower3_f(float value) {
	return value * value * value;
}
static float Flb_gravity_faustpower8_f(float value) {
	return value * value * value * value * value * value * value * value;
}
static float Flb_gravity_faustpower6_f(float value) {
	return value * value * value * value * value * value;
}
static float Flb_gravity_faustpower4_f(float value) {
	return value * value * value * value;
}
static float Flb_gravity_faustpower2_f(float value) {
	return value * value;
}
class Flb_gravity : public dsp {
 private:
	int IOTA0;
	float fVec0[131072];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider2;
 public:
	Flb_gravity() {}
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
		fHslider0 = FAUSTFLOAT(0.68f);
		fHslider1 = FAUSTFLOAT(0.9f);
		fHslider2 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 131072; l0 = l0 + 1) {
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
	virtual Flb_gravity* clone() {
		return new Flb_gravity();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Height", &fHslider1, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.1f), FAUSTFLOAT(2.5f), FAUSTFLOAT(0.0024f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Bounce", &fHslider0, FAUSTFLOAT(0.68f), FAUSTFLOAT(0.3f), FAUSTFLOAT(0.92f), FAUSTFLOAT(0.00062f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * (1.0f - std::pow(fSlow0, 9.0f)), 1.31e+05f));
		int iSlow3 = int(std::min<float>(131073.0f, fSlow2));
		int iSlow4 = std::min<int>(131073, std::max<int>(0, iSlow3 + 1));
		float fSlow5 = std::floor(fSlow2);
		float fSlow6 = fSlow2 - fSlow5;
		int iSlow7 = std::min<int>(131073, std::max<int>(0, iSlow3));
		float fSlow8 = fSlow5 + (1.0f - fSlow2);
		float fSlow9 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * (1.0f - Flb_gravity_faustpower7_f(fSlow0)), 1.31e+05f));
		int iSlow10 = int(std::min<float>(131073.0f, fSlow9));
		int iSlow11 = std::min<int>(131073, std::max<int>(0, iSlow10 + 1));
		float fSlow12 = std::floor(fSlow9);
		float fSlow13 = fSlow9 - fSlow12;
		int iSlow14 = std::min<int>(131073, std::max<int>(0, iSlow10));
		float fSlow15 = fSlow12 + (1.0f - fSlow9);
		float fSlow16 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * (1.0f - Flb_gravity_faustpower5_f(fSlow0)), 1.31e+05f));
		int iSlow17 = int(std::min<float>(131073.0f, fSlow16));
		int iSlow18 = std::min<int>(131073, std::max<int>(0, iSlow17 + 1));
		float fSlow19 = std::floor(fSlow16);
		float fSlow20 = fSlow16 - fSlow19;
		int iSlow21 = std::min<int>(131073, std::max<int>(0, iSlow17));
		float fSlow22 = fSlow19 + (1.0f - fSlow16);
		float fSlow23 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * (1.0f - Flb_gravity_faustpower3_f(fSlow0)), 1.31e+05f));
		int iSlow24 = int(std::min<float>(131073.0f, fSlow23));
		int iSlow25 = std::min<int>(131073, std::max<int>(0, iSlow24 + 1));
		float fSlow26 = std::floor(fSlow23);
		float fSlow27 = fSlow23 - fSlow26;
		int iSlow28 = std::min<int>(131073, std::max<int>(0, iSlow24));
		float fSlow29 = fSlow26 + (1.0f - fSlow23);
		float fSlow30 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * (1.0f - fSlow0), 1.31e+05f));
		int iSlow31 = int(std::min<float>(131073.0f, fSlow30));
		int iSlow32 = std::min<int>(131073, std::max<int>(0, iSlow31 + 1));
		float fSlow33 = std::floor(fSlow30);
		float fSlow34 = fSlow30 - fSlow33;
		int iSlow35 = std::min<int>(131073, std::max<int>(0, iSlow31));
		float fSlow36 = fSlow33 + (1.0f - fSlow30);
		float fSlow37 = float(fHslider2);
		float fSlow38 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * (1.0f - std::pow(fSlow0, 1e+01f)), 1.31e+05f));
		int iSlow39 = int(std::min<float>(131073.0f, fSlow38));
		int iSlow40 = std::min<int>(131073, std::max<int>(0, iSlow39 + 1));
		float fSlow41 = std::floor(fSlow38);
		float fSlow42 = fSlow38 - fSlow41;
		int iSlow43 = std::min<int>(131073, std::max<int>(0, iSlow39));
		float fSlow44 = fSlow41 + (1.0f - fSlow38);
		float fSlow45 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * (1.0f - Flb_gravity_faustpower8_f(fSlow0)), 1.31e+05f));
		int iSlow46 = int(std::min<float>(131073.0f, fSlow45));
		int iSlow47 = std::min<int>(131073, std::max<int>(0, iSlow46 + 1));
		float fSlow48 = std::floor(fSlow45);
		float fSlow49 = fSlow45 - fSlow48;
		int iSlow50 = std::min<int>(131073, std::max<int>(0, iSlow46));
		float fSlow51 = fSlow48 + (1.0f - fSlow45);
		float fSlow52 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * (1.0f - Flb_gravity_faustpower6_f(fSlow0)), 1.31e+05f));
		int iSlow53 = int(std::min<float>(131073.0f, fSlow52));
		int iSlow54 = std::min<int>(131073, std::max<int>(0, iSlow53 + 1));
		float fSlow55 = std::floor(fSlow52);
		float fSlow56 = fSlow52 - fSlow55;
		int iSlow57 = std::min<int>(131073, std::max<int>(0, iSlow53));
		float fSlow58 = fSlow55 + (1.0f - fSlow52);
		float fSlow59 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * (1.0f - Flb_gravity_faustpower4_f(fSlow0)), 1.31e+05f));
		int iSlow60 = int(std::min<float>(131073.0f, fSlow59));
		int iSlow61 = std::min<int>(131073, std::max<int>(0, iSlow60 + 1));
		float fSlow62 = std::floor(fSlow59);
		float fSlow63 = fSlow59 - fSlow62;
		int iSlow64 = std::min<int>(131073, std::max<int>(0, iSlow60));
		float fSlow65 = fSlow62 + (1.0f - fSlow59);
		float fSlow66 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * (1.0f - Flb_gravity_faustpower2_f(fSlow0)), 1.31e+05f));
		int iSlow67 = int(std::min<float>(131073.0f, fSlow66));
		int iSlow68 = std::min<int>(131073, std::max<int>(0, iSlow67 + 1));
		float fSlow69 = std::floor(fSlow66);
		float fSlow70 = fSlow66 - fSlow69;
		int iSlow71 = std::min<int>(131073, std::max<int>(0, iSlow67));
		float fSlow72 = fSlow69 + (1.0f - fSlow66);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = fTemp1 + fTemp0;
			fVec0[IOTA0 & 131071] = fTemp2;
			output0[i0] = FAUSTFLOAT(fTemp1 + fSlow37 * (0.5f * (fSlow36 * fVec0[(IOTA0 - iSlow35) & 131071] + fSlow34 * fVec0[(IOTA0 - iSlow32) & 131071]) + 0.3698f * (fSlow29 * fVec0[(IOTA0 - iSlow28) & 131071] + fSlow27 * fVec0[(IOTA0 - iSlow25) & 131071]) + 0.27350408f * (fSlow22 * fVec0[(IOTA0 - iSlow21) & 131071] + fSlow20 * fVec0[(IOTA0 - iSlow18) & 131071]) + 0.20228362f * (fSlow15 * fVec0[(IOTA0 - iSlow14) & 131071] + fSlow13 * fVec0[(IOTA0 - iSlow11) & 131071]) + 0.14960897f * (fSlow8 * fVec0[(IOTA0 - iSlow7) & 131071] + fSlow6 * fVec0[(IOTA0 - iSlow4) & 131071])));
			output1[i0] = FAUSTFLOAT(fTemp0 + fSlow37 * (0.43f * (fSlow72 * fVec0[(IOTA0 - iSlow71) & 131071] + fSlow70 * fVec0[(IOTA0 - iSlow68) & 131071]) + 0.318028f * (fSlow65 * fVec0[(IOTA0 - iSlow64) & 131071] + fSlow63 * fVec0[(IOTA0 - iSlow61) & 131071]) + 0.2352135f * (fSlow58 * fVec0[(IOTA0 - iSlow57) & 131071] + fSlow56 * fVec0[(IOTA0 - iSlow54) & 131071]) + 0.1739639f * (fSlow51 * fVec0[(IOTA0 - iSlow50) & 131071] + fSlow49 * fVec0[(IOTA0 - iSlow47) & 131071]) + 0.1286637f * (fSlow44 * fVec0[(IOTA0 - iSlow43) & 131071] + fSlow42 * fVec0[(IOTA0 - iSlow40) & 131071])));
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFlb_gravity()    { return new Flb_gravity(); }

class Flb_reso3SIG0 {
  private:
	int iVec1[2];
	int iRec3[2];
  public:
	int getNumInputsFlb_reso3SIG0() {
		return 0;
	}
	int getNumOutputsFlb_reso3SIG0() {
		return 1;
	}
	void instanceInitFlb_reso3SIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec3[l2] = 0;
		}
	}
	void fillFlb_reso3SIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec3[0] = (iVec1[1] + iRec3[1]) % 65536;
			table[i1] = std::cos(9.58738e-05f * float(iRec3[0]));
			iVec1[1] = iVec1[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Flb_reso3SIG0* newFlb_reso3SIG0() { return (Flb_reso3SIG0*)new Flb_reso3SIG0(); }
static void deleteFlb_reso3SIG0(Flb_reso3SIG0* dsp) { delete dsp; }
class Flb_reso3SIG1 {
  private:
	int iVec2[2];
	int iRec6[2];
  public:
	int getNumInputsFlb_reso3SIG1() {
		return 0;
	}
	int getNumOutputsFlb_reso3SIG1() {
		return 1;
	}
	void instanceInitFlb_reso3SIG1(int sample_rate) {
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iVec2[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec6[l6] = 0;
		}
	}
	void fillFlb_reso3SIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec2[0] = 1;
			iRec6[0] = (iVec2[1] + iRec6[1]) % 65536;
			table[i2] = std::sin(9.58738e-05f * float(iRec6[0]));
			iVec2[1] = iVec2[0];
			iRec6[1] = iRec6[0];
		}
	}
};
static Flb_reso3SIG1* newFlb_reso3SIG1() { return (Flb_reso3SIG1*)new Flb_reso3SIG1(); }
static void deleteFlb_reso3SIG1(Flb_reso3SIG1* dsp) { delete dsp; }
static float ftbl0Flb_reso3SIG0[65536];
static float ftbl1Flb_reso3SIG1[65536];
class Flb_reso3 : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec4[2];
	int iRec5[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst2;
	FAUSTFLOAT fHslider3;
	float fRec0[2];
	float fRec1[2];
	float fConst3;
	int iRec10[2];
	int iRec11[2];
	float fRec7[2];
	float fRec8[2];
	float fConst4;
	int iRec15[2];
	int iRec16[2];
	float fRec12[2];
	float fRec13[2];
	float fRec17[2];
	float fRec18[2];
	float fRec20[2];
	float fRec21[2];
	float fRec23[2];
	float fRec24[2];
 public:
	Flb_reso3() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Flb_reso3SIG0* sig0 = newFlb_reso3SIG0();
		sig0->instanceInitFlb_reso3SIG0(sample_rate);
		sig0->fillFlb_reso3SIG0(65536, ftbl0Flb_reso3SIG0);
		Flb_reso3SIG1* sig1 = newFlb_reso3SIG1();
		sig1->instanceInitFlb_reso3SIG1(sample_rate);
		sig1->fillFlb_reso3SIG1(65536, ftbl1Flb_reso3SIG1);
		deleteFlb_reso3SIG0(sig0);
		deleteFlb_reso3SIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.66f / fConst0;
		fConst2 = 3.1415927f / fConst0;
		fConst3 = 1.33f / fConst0;
		fConst4 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.35f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(7e+02f);
		fHslider3 = FAUSTFLOAT(9.0f);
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
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec0[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec1[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec10[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec11[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec7[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec8[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec15[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec16[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec12[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec13[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec17[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec18[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec20[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec21[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec23[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec24[l22] = 0.0f;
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
	virtual Flb_reso3* clone() {
		return new Flb_reso3();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider3, FAUSTFLOAT(9.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.039f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Centre", &fHslider2, FAUSTFLOAT(7e+02f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(3.9f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Push", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.02f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00798f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst1 * fSlow0;
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = float(fHslider1);
		float fSlow7 = fConst2 * float(fHslider2);
		float fSlow8 = 1.0f / float(fHslider3);
		float fSlow9 = std::max<float>(std::fabs(fSlow8), 1.0f);
		float fSlow10 = 1.0f / fSlow9;
		float fSlow11 = fConst3 * fSlow0;
		float fSlow12 = 1.0737418e+09f * (fSlow11 - std::rint(fSlow11));
		float fSlow13 = std::floor(fSlow12);
		int iSlow14 = int(16777216.0f * (fSlow12 - fSlow13));
		int iSlow15 = int(fSlow13);
		float fSlow16 = fConst4 * fSlow0;
		float fSlow17 = 1.0737418e+09f * (fSlow16 - std::rint(fSlow16));
		float fSlow18 = std::floor(fSlow17);
		int iSlow19 = int(16777216.0f * (fSlow17 - fSlow18));
		int iSlow20 = int(fSlow18);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec5[1];
			iRec4[0] = ((iTemp0) ? 0 : (iSlow5 + iRec4[1] + (iTemp1 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec4[0] >> 6)), 65535));
			float fTemp3 = std::tan(std::max<float>(0.0f, std::min<float>(fSlow7 * std::pow(2.0f, -(fSlow6 * (0.4902608f * ftbl1Flb_reso3SIG1[iTemp2] + 0.8715758f * ftbl0Flb_reso3SIG0[iTemp2]))), 1.5676547f)));
			float fTemp4 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp3 * (fSlow8 + fTemp3) + 1.0f));
			float fTemp5 = float(input0[i0]);
			float fTemp6 = fRec0[1] + fSlow9 * fTemp3 * (fTemp5 - fSlow10 * (fSlow8 * fRec0[1] + fSlow10 * (fSlow9 * fTemp3 * fRec0[1] + fRec1[1]))) * fTemp4;
			fRec0[0] = 2.0f * fTemp6 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow9 * fTemp3 * fTemp6) - fRec1[1];
			float fRec2 = fSlow10 * fTemp6;
			int iTemp7 = iSlow14 + iRec11[1];
			iRec10[0] = ((iTemp0) ? 0 : (iSlow15 + iRec10[1] + (iTemp7 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp0) ? 0 : iTemp7 & 16777215);
			int iTemp8 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec10[0] >> 6)), 65535));
			float fTemp9 = std::tan(std::max<float>(0.0f, std::min<float>(fSlow7 * std::pow(2.0f, fSlow6 * (0.86320937f * ftbl0Flb_reso3SIG0[iTemp8] - 0.5048461f * ftbl1Flb_reso3SIG1[iTemp8])), 1.5676547f)));
			float fTemp10 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp9 * (fSlow8 + fTemp9) + 1.0f));
			float fTemp11 = fRec7[1] + fSlow9 * fTemp9 * (fTemp5 - fSlow10 * (fSlow8 * fRec7[1] + fSlow10 * (fSlow9 * fTemp9 * fRec7[1] + fRec8[1]))) * fTemp10;
			fRec7[0] = 2.0f * fTemp11 - fRec7[1];
			fRec8[0] = 2.0f * (fRec8[1] + fSlow9 * fTemp9 * fTemp11) - fRec8[1];
			float fRec9 = fSlow10 * fTemp11;
			int iTemp12 = iSlow19 + iRec16[1];
			iRec15[0] = ((iTemp0) ? 0 : (iSlow20 + iRec15[1] + (iTemp12 >> 24)) & 1073741823);
			iRec16[0] = ((iTemp0) ? 0 : iTemp12 & 16777215);
			float fTemp13 = std::tan(std::max<float>(0.0f, std::min<float>(fSlow7 * std::pow(2.0f, fSlow6 * ftbl1Flb_reso3SIG1[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec15[0] >> 6)), 65535))]), 1.5676547f)));
			float fTemp14 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp13 * (fSlow8 + fTemp13) + 1.0f));
			float fTemp15 = fRec12[1] + fSlow9 * fTemp13 * (fTemp5 - fSlow10 * (fSlow8 * fRec12[1] + fSlow10 * (fSlow9 * fTemp13 * fRec12[1] + fRec13[1]))) * fTemp14;
			fRec12[0] = 2.0f * fTemp15 - fRec12[1];
			fRec13[0] = 2.0f * (fRec13[1] + fSlow9 * fTemp13 * fTemp15) - fRec13[1];
			float fRec14 = fSlow10 * fTemp15;
			output0[i0] = FAUSTFLOAT(1.5f * (fRec14 + fRec9 + fRec2));
			float fTemp16 = float(input1[i0]);
			float fTemp17 = fRec17[1] + fSlow9 * fTemp3 * fTemp4 * (fTemp16 - fSlow10 * (fSlow8 * fRec17[1] + fSlow10 * (fSlow9 * fTemp3 * fRec17[1] + fRec18[1])));
			fRec17[0] = 2.0f * fTemp17 - fRec17[1];
			fRec18[0] = 2.0f * (fRec18[1] + fSlow9 * fTemp3 * fTemp17) - fRec18[1];
			float fRec19 = fSlow10 * fTemp17;
			float fTemp18 = fRec20[1] + fSlow9 * fTemp9 * fTemp10 * (fTemp16 - fSlow10 * (fSlow8 * fRec20[1] + fSlow10 * (fSlow9 * fTemp9 * fRec20[1] + fRec21[1])));
			fRec20[0] = 2.0f * fTemp18 - fRec20[1];
			fRec21[0] = 2.0f * (fRec21[1] + fSlow9 * fTemp9 * fTemp18) - fRec21[1];
			float fRec22 = fSlow10 * fTemp18;
			float fTemp19 = fRec23[1] + fSlow9 * fTemp13 * fTemp14 * (fTemp16 - fSlow10 * (fSlow8 * fRec23[1] + fSlow10 * (fSlow9 * fTemp13 * fRec23[1] + fRec24[1])));
			fRec23[0] = 2.0f * fTemp19 - fRec23[1];
			fRec24[0] = 2.0f * (fRec24[1] + fSlow9 * fTemp13 * fTemp19) - fRec24[1];
			float fRec25 = fSlow10 * fTemp19;
			output1[i0] = FAUSTFLOAT(1.5f * (fRec25 + fRec22 + fRec19));
			iVec0[1] = iVec0[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			iRec15[1] = iRec15[0];
			iRec16[1] = iRec16[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
		}
	}
};
dsp* makeFlb_reso3()    { return new Flb_reso3(); }

class Fds_hooverSIG0 {
  private:
	int iVec4[2];
	int iRec12[2];
  public:
	int getNumInputsFds_hooverSIG0() {
		return 0;
	}
	int getNumOutputsFds_hooverSIG0() {
		return 1;
	}
	void instanceInitFds_hooverSIG0(int sample_rate) {
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iVec4[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec12[l12] = 0;
		}
	}
	void fillFds_hooverSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec4[0] = 1;
			iRec12[0] = (iVec4[1] + iRec12[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec12[0]));
			iVec4[1] = iVec4[0];
			iRec12[1] = iRec12[0];
		}
	}
};
static Fds_hooverSIG0* newFds_hooverSIG0() { return (Fds_hooverSIG0*)new Fds_hooverSIG0(); }
static void deleteFds_hooverSIG0(Fds_hooverSIG0* dsp) { delete dsp; }
class Fds_hooverSIG1 {
  private:
	int iVec5[2];
	int iRec15[2];
  public:
	int getNumInputsFds_hooverSIG1() {
		return 0;
	}
	int getNumOutputsFds_hooverSIG1() {
		return 1;
	}
	void instanceInitFds_hooverSIG1(int sample_rate) {
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iVec5[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec15[l16] = 0;
		}
	}
	void fillFds_hooverSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec5[0] = 1;
			iRec15[0] = (iVec5[1] + iRec15[1]) % 65536;
			table[i2] = std::cos(9.58738e-05f * float(iRec15[0]));
			iVec5[1] = iVec5[0];
			iRec15[1] = iRec15[0];
		}
	}
};
static Fds_hooverSIG1* newFds_hooverSIG1() { return (Fds_hooverSIG1*)new Fds_hooverSIG1(); }
static void deleteFds_hooverSIG1(Fds_hooverSIG1* dsp) { delete dsp; }
static float Fds_hoover_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Fds_hooverSIG0[65536];
static float ftbl1Fds_hooverSIG1[65536];
class Fds_hoover : public dsp {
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
	float fConst6;
	float fRec6[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	int iRec7[2];
	int iRec8[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	int iRec10[2];
	int iRec11[2];
	float fVec2[2];
	int IOTA0;
	float fVec3[8192];
	int iConst10;
	int iConst11;
	int iRec13[2];
	int iRec14[2];
	int iRec16[2];
	int iRec17[2];
	float fVec6[2];
	float fVec7[8192];
	int iConst15;
	int iConst16;
	int iRec18[2];
	int iRec19[2];
	int iRec20[2];
	int iRec21[2];
	float fVec8[2];
	float fVec9[8192];
	int iConst20;
	int iConst21;
	int iRec22[2];
	int iRec23[2];
	float fConst22;
	float fVec10[2];
	float fConst23;
	float fRec5[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider6;
 public:
	Fds_hoover() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fds_hooverSIG0* sig0 = newFds_hooverSIG0();
		sig0->instanceInitFds_hooverSIG0(sample_rate);
		sig0->fillFds_hooverSIG0(65536, ftbl0Fds_hooverSIG0);
		Fds_hooverSIG1* sig1 = newFds_hooverSIG1();
		sig1->instanceInitFds_hooverSIG1(sample_rate);
		sig1->fillFds_hooverSIG1(65536, ftbl1Fds_hooverSIG1);
		deleteFds_hooverSIG0(sig0);
		deleteFds_hooverSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.12f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.005f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 0.1f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst5 = 3.1415927f / fConst0;
		fConst6 = 1.0f / fConst0;
		float fConst7 = 1.5f / fConst0;
		float fConst8 = 1.0737418e+09f * (fConst7 - std::rint(fConst7));
		float fConst9 = std::floor(fConst8);
		iConst10 = int(16777216.0f * (fConst8 - fConst9));
		iConst11 = int(fConst9);
		float fConst12 = 1.1f / fConst0;
		float fConst13 = 1.0737418e+09f * (fConst12 - std::rint(fConst12));
		float fConst14 = std::floor(fConst13);
		iConst15 = int(16777216.0f * (fConst13 - fConst14));
		iConst16 = int(fConst14);
		float fConst17 = 0.7f / fConst0;
		float fConst18 = 1.0737418e+09f * (fConst17 - std::rint(fConst17));
		float fConst19 = std::floor(fConst18);
		iConst20 = int(16777216.0f * (fConst18 - fConst19));
		iConst21 = int(fConst19);
		fConst22 = 0.25f * fConst0;
		fConst23 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(6e+03f);
		fHslider1 = FAUSTFLOAT(0.05f);
		fHslider2 = FAUSTFLOAT(0.25f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(0.7f);
		fHslider5 = FAUSTFLOAT(0.012f);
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
			iRec7[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec8[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec10[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec11[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec2[l9] = 0.0f;
		}
		IOTA0 = 0;
		for (int l10 = 0; l10 < 8192; l10 = l10 + 1) {
			fVec3[l10] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec13[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec14[l14] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec16[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec17[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fVec6[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 8192; l20 = l20 + 1) {
			fVec7[l20] = 0.0f;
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
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			iRec21[l24] = 0;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fVec8[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 8192; l26 = l26 + 1) {
			fVec9[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			iRec22[l27] = 0;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			iRec23[l28] = 0;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fVec10[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec5[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec2[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec3[l32] = 0.0f;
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
	virtual Fds_hoover* clone() {
		return new Fds_hoover();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider5, "1", "");
		ui_interface->addHorizontalSlider("Detune", &fHslider5, FAUSTFLOAT(0.012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.05f), FAUSTFLOAT(5e-05f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->addHorizontalSlider("Sub", &fHslider4, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(6e+03f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(13.4f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Fall", &fHslider2, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0007f));
		ui_interface->declare(&fHslider1, "5", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Fall time", &fHslider1, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.00049f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider6, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider0), 1.5676547f)));
		float fSlow4 = fSlow3 + 1.4142135f;
		float fSlow5 = float(fHslider1);
		int iSlow6 = std::fabs(fSlow5) < 1.1920929e-07f;
		float fSlow7 = ((iSlow6) ? 0.0f : std::exp(-(fConst6 / ((iSlow6) ? 1.0f : fSlow5))));
		float fSlow8 = float(fHslider2);
		float fSlow9 = float(fHslider3);
		float fSlow10 = 0.5f * fSlow9;
		float fSlow11 = float(fHslider4);
		float fSlow12 = float(fHslider5);
		float fSlow13 = fSlow9 * (fSlow12 + 1.0f);
		float fSlow14 = fSlow9 * (1.0f - fSlow12);
		float fSlow15 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 * fSlow4 + 1.0f));
		float fSlow16 = 2.0f * fSlow15;
		float fSlow17 = 2.0f * fSlow3;
		float fSlow18 = float(fHslider6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = fSlow0 - fVec1[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec6[1]) ? 0.0f : fSlow7);
			fRec6[0] = fTemp1 * (1.0f - fTemp2) + fRec6[1] * fTemp2;
			float fTemp3 = 1.0f - fSlow8 * fRec6[0];
			float fTemp4 = std::fabs(fSlow10 * fTemp3);
			float fTemp5 = fConst6 * fTemp4;
			float fTemp6 = 1.0737418e+09f * (fTemp5 - std::floor(fTemp5));
			float fTemp7 = std::floor(fTemp6);
			int iTemp8 = iRec8[1] + int(16777216.0f * (fTemp6 - fTemp7));
			int iTemp9 = iRec7[1] + int(fTemp7) + (iTemp8 >> 24);
			iRec7[0] = iTemp9 & 1073741823;
			iRec8[0] = iTemp8 & 16777215;
			int iRec9 = iTemp9;
			float fTemp10 = float(iRec9 & 1073741823);
			float fTemp11 = fSlow11 * (2.0f * ((iRec9 > 1073741823) ? 9.313226e-10f * fTemp10 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp4)) + 1.0f : 9.313226e-10f * fTemp10) + (-1.0f - fTemp5));
			float fTemp12 = std::max<float>(fSlow13 * fTemp3, 23.44895f);
			float fTemp13 = std::max<float>(2e+01f, std::fabs(fTemp12));
			int iTemp14 = 1 - iVec0[1];
			float fTemp15 = fConst6 * fTemp13;
			float fTemp16 = 1.0737418e+09f * (fTemp15 - std::rint(fTemp15));
			float fTemp17 = std::floor(fTemp16);
			int iTemp18 = iRec11[1] + int(16777216.0f * (fTemp16 - fTemp17));
			iRec10[0] = ((iTemp14) ? 0 : (iRec10[1] + int(fTemp17) + (iTemp18 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp14) ? 0 : iTemp18 & 16777215);
			float fTemp19 = Fds_hoover_faustpower2_f(1.1920929e-07f * float(iRec10[0] >> 6) + -1.0f);
			fVec2[0] = fTemp19;
			float fTemp20 = float(iVec0[1]);
			float fTemp21 = fTemp20 * (fTemp19 - fVec2[1]) / fTemp13;
			fVec3[IOTA0 & 8191] = fTemp21;
			int iTemp22 = iConst10 + iRec14[1];
			iRec13[0] = ((iTemp14) ? 0 : (iConst11 + iRec13[1] + (iTemp22 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp14) ? 0 : iTemp22 & 16777215);
			int iTemp23 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec13[0] >> 6)), 65535));
			float fTemp24 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst0 * ((0.5f - 0.35f * (0.9092974f * ftbl1Fds_hooverSIG1[iTemp23] - 0.41614684f * ftbl0Fds_hooverSIG0[iTemp23])) / fTemp12)));
			int iTemp25 = int(fTemp24);
			float fTemp26 = std::floor(fTemp24);
			float fTemp27 = std::max<float>(fSlow9 * fTemp3, 23.44895f);
			float fTemp28 = std::max<float>(2e+01f, std::fabs(fTemp27));
			float fTemp29 = fConst6 * fTemp28;
			float fTemp30 = 1.0737418e+09f * (fTemp29 - std::rint(fTemp29));
			float fTemp31 = std::floor(fTemp30);
			int iTemp32 = iRec17[1] + int(16777216.0f * (fTemp30 - fTemp31));
			iRec16[0] = ((iTemp14) ? 0 : (iRec16[1] + int(fTemp31) + (iTemp32 >> 24)) & 1073741823);
			iRec17[0] = ((iTemp14) ? 0 : iTemp32 & 16777215);
			float fTemp33 = Fds_hoover_faustpower2_f(1.1920929e-07f * float(iRec16[0] >> 6) + -1.0f);
			fVec6[0] = fTemp33;
			float fTemp34 = fTemp20 * (fTemp33 - fVec6[1]) / fTemp28;
			fVec7[IOTA0 & 8191] = fTemp34;
			int iTemp35 = iConst15 + iRec19[1];
			iRec18[0] = ((iTemp14) ? 0 : (iConst16 + iRec18[1] + (iTemp35 >> 24)) & 1073741823);
			iRec19[0] = ((iTemp14) ? 0 : iTemp35 & 16777215);
			int iTemp36 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec18[0] >> 6)), 65535));
			float fTemp37 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst0 * ((0.5f - 0.35f * (0.5403023f * ftbl0Fds_hooverSIG0[iTemp36] + 0.84147096f * ftbl1Fds_hooverSIG1[iTemp36])) / fTemp27)));
			int iTemp38 = int(fTemp37);
			float fTemp39 = std::floor(fTemp37);
			float fTemp40 = std::max<float>(fSlow14 * fTemp3, 23.44895f);
			float fTemp41 = std::max<float>(2e+01f, std::fabs(fTemp40));
			float fTemp42 = fConst6 * fTemp41;
			float fTemp43 = 1.0737418e+09f * (fTemp42 - std::rint(fTemp42));
			float fTemp44 = std::floor(fTemp43);
			int iTemp45 = iRec21[1] + int(16777216.0f * (fTemp43 - fTemp44));
			iRec20[0] = ((iTemp14) ? 0 : (iRec20[1] + int(fTemp44) + (iTemp45 >> 24)) & 1073741823);
			iRec21[0] = ((iTemp14) ? 0 : iTemp45 & 16777215);
			float fTemp46 = Fds_hoover_faustpower2_f(1.1920929e-07f * float(iRec20[0] >> 6) + -1.0f);
			fVec8[0] = fTemp46;
			float fTemp47 = fTemp20 * (fTemp46 - fVec8[1]) / fTemp41;
			fVec9[IOTA0 & 8191] = fTemp47;
			int iTemp48 = iConst20 + iRec23[1];
			iRec22[0] = ((iTemp14) ? 0 : (iConst21 + iRec22[1] + (iTemp48 >> 24)) & 1073741823);
			iRec23[0] = ((iTemp14) ? 0 : iTemp48 & 16777215);
			float fTemp49 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst0 * ((0.5f - 0.35f * ftbl0Fds_hooverSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec22[0] >> 6)), 65535))]) / fTemp40)));
			int iTemp50 = int(fTemp49);
			float fTemp51 = std::floor(fTemp49);
			float fTemp52 = fConst22 * (fTemp47 - fVec9[(IOTA0 - iTemp50) & 8191] * (fTemp51 + (1.0f - fTemp49)) - (fTemp49 - fTemp51) * fVec9[(IOTA0 - (iTemp50 + 1)) & 8191] + (fTemp34 - fVec7[(IOTA0 - iTemp38) & 8191] * (fTemp39 + (1.0f - fTemp37)) - (fTemp37 - fTemp39) * fVec7[(IOTA0 - (iTemp38 + 1)) & 8191]) + (fTemp21 - fVec3[(IOTA0 - iTemp25) & 8191] * (fTemp26 + (1.0f - fTemp24)) - (fTemp24 - fTemp26) * fVec3[(IOTA0 - (iTemp25 + 1)) & 8191]));
			fVec10[0] = fTemp52 + fTemp11;
			fRec5[0] = fTemp11 + fConst23 * fRec5[1] + fTemp52 - fVec10[1];
			float fTemp53 = 0.4f * fRec5[0];
			float fTemp54 = fTemp53 - (fSlow4 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fSlow16 * fTemp54;
			float fTemp55 = fRec2[1] + fSlow15 * fTemp54;
			fRec3[0] = fRec3[1] + fSlow17 * fTemp55;
			float fRec4 = fRec3[1] + fSlow3 * fTemp55;
			output0[i0] = FAUSTFLOAT(fSlow18 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fConst4 * (fConst2 - fRec1[0]) + 1.0f, 0.9f)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fRec6[1] = fRec6[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			fVec2[1] = fVec2[0];
			IOTA0 = IOTA0 + 1;
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			iRec16[1] = iRec16[0];
			iRec17[1] = iRec17[0];
			fVec6[1] = fVec6[0];
			iRec18[1] = iRec18[0];
			iRec19[1] = iRec19[0];
			iRec20[1] = iRec20[0];
			iRec21[1] = iRec21[0];
			fVec8[1] = fVec8[0];
			iRec22[1] = iRec22[0];
			iRec23[1] = iRec23[0];
			fVec10[1] = fVec10[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFds_hoover()    { return new Fds_hoover(); }

/* link with : "" */
class Fds_wobbleSIG0 {
  private:
	int iVec2[2];
	int iRec5[2];
  public:
	int getNumInputsFds_wobbleSIG0() {
		return 0;
	}
	int getNumOutputsFds_wobbleSIG0() {
		return 1;
	}
	void instanceInitFds_wobbleSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec5[l5] = 0;
		}
	}
	void fillFds_wobbleSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec5[0] = (iVec2[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec2[1] = iVec2[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fds_wobbleSIG0* newFds_wobbleSIG0() { return (Fds_wobbleSIG0*)new Fds_wobbleSIG0(); }
static void deleteFds_wobbleSIG0(Fds_wobbleSIG0* dsp) { delete dsp; }
static float ftbl0Fds_wobbleSIG0[65536];
static float Fds_wobble_faustpower2_f(float value) {
	return value * value;
}
class Fds_wobble : public dsp {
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
	FAUSTFLOAT fHslider1;
	float fConst3;
	int iRec6[2];
	int iRec7[2];
	float fConst4;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	int iRec8[2];
	int iRec9[2];
	float fVec3[2];
	float fConst5;
	int IOTA0;
	float fVec4[4096];
	float fConst6;
	float fConst7;
	int iRec10[2];
	int iRec11[2];
	int iRec12[2];
	int iRec13[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
 public:
	Fds_wobble() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fds_wobbleSIG0* sig0 = newFds_wobbleSIG0();
		sig0->instanceInitFds_wobbleSIG0(sample_rate);
		sig0->fillFds_wobbleSIG0(65536, ftbl0Fds_wobbleSIG0);
		deleteFds_wobbleSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.06f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.005f * fConst0);
		fConst3 = 1.0f / fConst0;
		fConst4 = 282.74335f / fConst0;
		fConst5 = 0.25f * fConst0;
		fConst6 = 0.5f * fConst0;
		fConst7 = 0.5f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(4e+01f);
		fHslider1 = FAUSTFLOAT(3.0f);
		fHslider2 = FAUSTFLOAT(3.0f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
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
			fVec3[l10] = 0.0f;
		}
		IOTA0 = 0;
		for (int l11 = 0; l11 < 4096; l11 = l11 + 1) {
			fVec4[l11] = 0.0f;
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
	virtual Fds_wobble* clone() {
		return new Fds_wobble();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Range", &fHslider0, FAUSTFLOAT(4e+01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(9e+01f), FAUSTFLOAT(0.088f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Wobble", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(16.0f), FAUSTFLOAT(0.0158f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Edge", &fHslider2, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0093f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->addHorizontalSlider("Dirt", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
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
		float fSlow4 = fConst3 * float(fHslider1);
		float fSlow5 = 1.0737418e+09f * (fSlow4 - std::rint(fSlow4));
		float fSlow6 = std::floor(fSlow5);
		int iSlow7 = int(16777216.0f * (fSlow5 - fSlow6));
		int iSlow8 = int(fSlow6);
		float fSlow9 = 1.0f / float(fHslider2);
		float fSlow10 = std::max<float>(std::fabs(fSlow9), 1.0f);
		float fSlow11 = 1.0f / fSlow10;
		float fSlow12 = float(fHslider3);
		float fSlow13 = std::fabs(0.5f * fSlow12);
		float fSlow14 = fConst3 * fSlow13;
		float fSlow15 = std::max<float>(0.5015f * fSlow12, 23.44895f);
		float fSlow16 = std::max<float>(2e+01f, std::fabs(fSlow15));
		float fSlow17 = fConst3 * fSlow16;
		float fSlow18 = 1.0737418e+09f * (fSlow17 - std::rint(fSlow17));
		float fSlow19 = std::floor(fSlow18);
		int iSlow20 = int(16777216.0f * (fSlow18 - fSlow19));
		int iSlow21 = int(fSlow19);
		float fSlow22 = fConst5 / fSlow16;
		float fSlow23 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fSlow15));
		int iSlow24 = int(fSlow23);
		int iSlow25 = iSlow24 + 1;
		float fSlow26 = std::floor(fSlow23);
		float fSlow27 = fSlow23 - fSlow26;
		float fSlow28 = fSlow26 + (1.0f - fSlow23);
		float fSlow29 = fConst7 * fSlow12;
		float fSlow30 = 1.0737418e+09f * (fSlow29 - std::rint(fSlow29));
		float fSlow31 = std::floor(fSlow30);
		int iSlow32 = int(16777216.0f * (fSlow30 - fSlow31));
		int iSlow33 = int(fSlow31);
		float fSlow34 = 1.0737418e+09f * (fSlow14 - std::floor(fSlow14));
		float fSlow35 = std::floor(fSlow34);
		int iSlow36 = int(16777216.0f * (fSlow34 - fSlow35));
		int iSlow37 = int(fSlow35);
		float fSlow38 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow13));
		float fSlow39 = 1.0f / Fds_wobble_faustpower2_f(fSlow10);
		float fSlow40 = float(fHslider4) + 1.0f;
		float fSlow41 = 0.9f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow7 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow8 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * std::pow(fSlow3, 0.5f * (ftbl0Fds_wobbleSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))] + 1.0f)), 1.5676547f)));
			int iTemp3 = iSlow20 + iRec9[1];
			iRec8[0] = ((iTemp0) ? 0 : (iSlow21 + iRec8[1] + (iTemp3 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp0) ? 0 : iTemp3 & 16777215);
			float fTemp4 = Fds_wobble_faustpower2_f(1.1920929e-07f * float(iRec8[0] >> 6) + -1.0f);
			fVec3[0] = fTemp4;
			float fTemp5 = fSlow22 * float(iVec0[1]) * (fTemp4 - fVec3[1]);
			fVec4[IOTA0 & 4095] = fTemp5;
			int iTemp6 = iSlow32 + iRec11[1];
			iRec10[0] = ((iTemp0) ? 0 : (iSlow33 + iRec10[1] + (iTemp6 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp0) ? 0 : iTemp6 & 16777215);
			int iTemp7 = iSlow36 + iRec13[1];
			int iTemp8 = iSlow37 + iRec12[1] + (iTemp7 >> 24);
			iRec12[0] = iTemp8 & 1073741823;
			iRec13[0] = iTemp7 & 16777215;
			int iRec14 = iTemp8;
			float fTemp9 = float(iRec14 & 1073741823);
			float fTemp10 = fRec2[1] + fSlow10 * fTemp2 * (0.45f * (2.0f * ((iRec14 > 1073741823) ? fSlow38 * fTemp9 + 1.0f : 9.313226e-10f * fTemp9) + fTemp5 + 0.8f * ftbl0Fds_wobbleSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec10[0] >> 6)), 65535))] + (-1.0f - (fSlow28 * fVec4[(IOTA0 - iSlow24) & 4095] + fSlow27 * fVec4[(IOTA0 - iSlow25) & 4095])) - fSlow14) - fSlow11 * (fSlow9 * fRec2[1] + fSlow11 * (fSlow10 * fTemp2 * fRec2[1] + fRec3[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp2 * (fSlow9 + fTemp2) + 1.0f));
			fRec2[0] = 2.0f * fTemp10 - fRec2[1];
			float fTemp11 = fRec3[1] + fSlow10 * fTemp2 * fTemp10;
			fRec3[0] = 2.0f * fTemp11 - fRec3[1];
			float fRec4 = fSlow39 * fTemp11;
			output0[i0] = FAUSTFLOAT(fSlow41 * tanhf(fSlow40 * fRec4) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fVec3[1] = fVec3[0];
			IOTA0 = IOTA0 + 1;
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFds_wobble()    { return new Fds_wobble(); }

class Fds_pianohouse : public dsp {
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
	int IOTA0;
	FAUSTFLOAT fHslider1;
	float fConst6;
	float fVec1[2];
	FAUSTFLOAT fHslider2;
	int iRec8[2];
	float fConst7;
	float fRec9[2];
	float fRec7[8192];
	float fConst8;
	FAUSTFLOAT fHslider3;
	float fVec2[2];
	float fRec10[8192];
	float fConst9;
	float fVec3[2];
	float fRec11[16384];
	float fVec4[2];
	float fRec12[16384];
	float fRec4[2];
	float fRec5[2];
	float fConst11;
	float fConst12;
	float fRec2[2];
	FAUSTFLOAT fHslider4;
 public:
	Fds_pianohouse() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.06f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		float fConst3 = std::max<float>(0.001f, std::min<float>(2.4e+03f, 0.499f * fConst0)) / fConst0;
		fConst4 = 12566.371f / (fConst0 * std::sin(6.2831855f * fConst3));
		fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst3, 1.5676547f)));
		fConst6 = 0.499301f * fConst0;
		fConst7 = std::exp(-(1111.1111f / fConst0));
		fConst8 = 0.5f * fConst0;
		fConst9 = 0.998602f * fConst0;
		float fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(502.65482f / fConst0, 1.5676547f)));
		fConst11 = std::min<float>(3.4028235e+38f, 1.0f / (fConst10 + 1.0f));
		fConst12 = 2.0f * fConst10 * fConst11;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(6.0f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(1.3f);
		fHslider3 = FAUSTFLOAT(0.85f);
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
		IOTA0 = 0;
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec8[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec9[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 8192; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 8192; l8 = l8 + 1) {
			fRec10[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec3[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 16384; l10 = l10 + 1) {
			fRec11[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec4[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 16384; l12 = l12 + 1) {
			fRec12[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec4[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec5[l14] = 0.0f;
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
	virtual Fds_pianohouse* clone() {
		return new Fds_pianohouse();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(1.3f), FAUSTFLOAT(0.2f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0048f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Bright", &fHslider3, FAUSTFLOAT(0.85f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Bite", &fHslider0, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.014f));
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
		float fSlow5 = fConst4 * std::pow(1e+01f, 0.05f * std::fabs(fSlow3));
		float fSlow6 = ((iSlow4) ? fConst4 : fSlow5);
		float fSlow7 = std::min<float>(3.4028235e+38f, 1.0f / (fConst5 * (fConst5 + fSlow6) + 1.0f));
		float fSlow8 = std::max<float>(std::fabs(fSlow6), 1.0f);
		float fSlow9 = float(fHslider1);
		float fSlow10 = std::max<float>(3.0f, fConst6 / fSlow9 + -2.6f);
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
		float fSlow31 = fSlow9 * float(fHslider2);
		float fSlow32 = std::pow(0.001f, 0.499301f / fSlow31);
		float fSlow33 = float(fHslider3);
		float fSlow34 = std::max<float>(3.0f, fSlow33 + fConst8 / fSlow9 + -3.5f);
		float fSlow35 = fSlow34 + -1.499995f;
		int iSlow36 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow35)));
		int iSlow37 = std::min<int>(8196, std::max<int>(0, iSlow36 + 4)) + 1;
		float fSlow38 = std::floor(fSlow35);
		float fSlow39 = fSlow34 + (-3.0f - fSlow38);
		float fSlow40 = fSlow34 + (-2.0f - fSlow38);
		float fSlow41 = fSlow34 + (-1.0f - fSlow38);
		float fSlow42 = fSlow34 - fSlow38;
		float fSlow43 = fSlow42 * fSlow41;
		float fSlow44 = fSlow43 * fSlow40;
		float fSlow45 = 0.041666668f * fSlow44 * fSlow39;
		int iSlow46 = std::min<int>(8196, std::max<int>(0, iSlow36 + 3)) + 1;
		float fSlow47 = 0.16666667f * fSlow44;
		int iSlow48 = std::min<int>(8196, std::max<int>(0, iSlow36 + 2)) + 1;
		float fSlow49 = 0.25f * fSlow43;
		int iSlow50 = std::min<int>(8196, std::max<int>(0, iSlow36 + 1)) + 1;
		float fSlow51 = 0.16666667f * fSlow42;
		int iSlow52 = std::min<int>(8196, std::max<int>(0, iSlow36)) + 1;
		float fSlow53 = 0.041666668f * fSlow41;
		float fSlow54 = fSlow34 + (-4.0f - fSlow38);
		float fSlow55 = 1.0f - fSlow33;
		float fSlow56 = fSlow33 + 1.0f;
		float fSlow57 = 0.5f * std::pow(0.001f, 0.5f / fSlow31);
		float fSlow58 = std::max<float>(3.0f, fConst9 / fSlow9 + -2.6f);
		float fSlow59 = fSlow58 + -1.499995f;
		int iSlow60 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow59)));
		int iSlow61 = std::min<int>(8196, std::max<int>(0, iSlow60 + 4)) + 1;
		float fSlow62 = std::floor(fSlow59);
		float fSlow63 = fSlow58 + (-3.0f - fSlow62);
		float fSlow64 = fSlow58 + (-2.0f - fSlow62);
		float fSlow65 = fSlow58 + (-1.0f - fSlow62);
		float fSlow66 = fSlow58 - fSlow62;
		float fSlow67 = fSlow66 * fSlow65;
		float fSlow68 = fSlow67 * fSlow64;
		float fSlow69 = 0.041666668f * fSlow68 * fSlow63;
		int iSlow70 = std::min<int>(8196, std::max<int>(0, iSlow60 + 3)) + 1;
		float fSlow71 = 0.16666667f * fSlow68;
		int iSlow72 = std::min<int>(8196, std::max<int>(0, iSlow60 + 2)) + 1;
		float fSlow73 = 0.25f * fSlow67;
		int iSlow74 = std::min<int>(8196, std::max<int>(0, iSlow60 + 1)) + 1;
		float fSlow75 = 0.16666667f * fSlow66;
		int iSlow76 = std::min<int>(8196, std::max<int>(0, iSlow60)) + 1;
		float fSlow77 = 0.041666668f * fSlow65;
		float fSlow78 = fSlow58 + (-4.0f - fSlow62);
		float fSlow79 = std::pow(0.001f, 0.998602f / fSlow31);
		float fSlow80 = std::max<float>(3.0f, fSlow33 + fConst0 / fSlow9 + -3.5f);
		float fSlow81 = fSlow80 + -1.499995f;
		int iSlow82 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow81)));
		int iSlow83 = std::min<int>(8196, std::max<int>(0, iSlow82 + 4)) + 1;
		float fSlow84 = std::floor(fSlow81);
		float fSlow85 = fSlow80 + (-3.0f - fSlow84);
		float fSlow86 = fSlow80 + (-2.0f - fSlow84);
		float fSlow87 = fSlow80 + (-1.0f - fSlow84);
		float fSlow88 = fSlow80 - fSlow84;
		float fSlow89 = fSlow88 * fSlow87;
		float fSlow90 = fSlow89 * fSlow86;
		float fSlow91 = 0.041666668f * fSlow90 * fSlow85;
		int iSlow92 = std::min<int>(8196, std::max<int>(0, iSlow82 + 3)) + 1;
		float fSlow93 = 0.16666667f * fSlow90;
		int iSlow94 = std::min<int>(8196, std::max<int>(0, iSlow82 + 2)) + 1;
		float fSlow95 = 0.25f * fSlow89;
		int iSlow96 = std::min<int>(8196, std::max<int>(0, iSlow82 + 1)) + 1;
		float fSlow97 = 0.16666667f * fSlow88;
		int iSlow98 = std::min<int>(8196, std::max<int>(0, iSlow82)) + 1;
		float fSlow99 = 0.041666668f * fSlow87;
		float fSlow100 = fSlow80 + (-4.0f - fSlow84);
		float fSlow101 = 0.5f * std::pow(0.001f, 1.0f / fSlow31);
		float fSlow102 = ((iSlow4) ? fSlow5 : fConst4);
		float fSlow103 = 0.9f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			float fTemp0 = fSlow30 * (fSlow15 * (fSlow16 * (fSlow29 * fRec7[(IOTA0 - iSlow28) & 8191] - fSlow27 * fRec7[(IOTA0 - iSlow26) & 8191]) + fSlow25 * fRec7[(IOTA0 - iSlow24) & 8191]) - fSlow23 * fRec7[(IOTA0 - iSlow22) & 8191]) + fSlow21 * fRec7[(IOTA0 - iSlow13) & 8191];
			fVec1[0] = fTemp0;
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			float fTemp1 = fSlow0 - fVec0[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec9[1]) ? 0.0f : fConst7);
			fRec9[0] = fTemp2 * (1.0f - fTemp3) + fRec9[1] * fTemp3;
			float fTemp4 = fRec9[0] * float(iRec8[0]);
			float fTemp5 = 4.656613e-10f * fTemp4;
			fRec7[IOTA0 & 8191] = fTemp5 + fSlow32 * (0.95f * fTemp0 + 0.05f * fVec1[1]);
			float fTemp6 = fSlow54 * (fSlow39 * (fSlow40 * (fSlow53 * fRec10[(IOTA0 - iSlow52) & 8191] - fSlow51 * fRec10[(IOTA0 - iSlow50) & 8191]) + fSlow49 * fRec10[(IOTA0 - iSlow48) & 8191]) - fSlow47 * fRec10[(IOTA0 - iSlow46) & 8191]) + fSlow45 * fRec10[(IOTA0 - iSlow37) & 8191];
			fVec2[0] = fTemp6;
			float fTemp7 = 6.519258e-10f * fTemp4;
			fRec10[IOTA0 & 8191] = fTemp7 + fSlow57 * (fSlow56 * fTemp6 + fSlow55 * fVec2[1]);
			float fTemp8 = fSlow78 * (fSlow63 * (fSlow64 * (fSlow77 * fRec11[(IOTA0 - iSlow76) & 16383] - fSlow75 * fRec11[(IOTA0 - iSlow74) & 16383]) + fSlow73 * fRec11[(IOTA0 - iSlow72) & 16383]) - fSlow71 * fRec11[(IOTA0 - iSlow70) & 16383]) + fSlow69 * fRec11[(IOTA0 - iSlow61) & 16383];
			fVec3[0] = fTemp8;
			fRec11[IOTA0 & 16383] = fTemp5 + fSlow79 * (0.95f * fTemp8 + 0.05f * fVec3[1]);
			float fTemp9 = fSlow100 * (fSlow85 * (fSlow86 * (fSlow99 * fRec12[(IOTA0 - iSlow98) & 16383] - fSlow97 * fRec12[(IOTA0 - iSlow96) & 16383]) + fSlow95 * fRec12[(IOTA0 - iSlow94) & 16383]) - fSlow93 * fRec12[(IOTA0 - iSlow92) & 16383]) + fSlow91 * fRec12[(IOTA0 - iSlow83) & 16383];
			fVec4[0] = fTemp9;
			fRec12[IOTA0 & 16383] = fSlow101 * (fSlow56 * fTemp9 + fSlow55 * fVec4[1]) + fTemp7;
			float fTemp10 = fRec12[IOTA0 & 16383] + fRec11[IOTA0 & 16383] + 0.55f * (fRec10[IOTA0 & 8191] + fRec7[IOTA0 & 8191]) - (fSlow6 * fRec4[1] + (fConst5 * fSlow8 * fRec4[1] + fRec5[1]) / fSlow8) / fSlow8;
			float fTemp11 = fRec4[1] + fConst5 * fSlow8 * fTemp10 * fSlow7;
			fRec4[0] = 2.0f * fTemp11 - fRec4[1];
			float fTemp12 = fRec5[1] + fConst5 * fSlow8 * fTemp11;
			fRec5[0] = 2.0f * fTemp12 - fRec5[1];
			float fRec6 = fTemp10 * fSlow7 + (fTemp11 * fSlow102 + fTemp12 / fSlow8) / fSlow8;
			float fTemp13 = fRec6 - fRec2[1];
			fRec2[0] = fRec2[1] + fConst12 * fTemp13;
			float fRec3 = fConst11 * fTemp13;
			output0[i0] = FAUSTFLOAT(fSlow103 * fRec3 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			iRec8[1] = iRec8[0];
			fRec9[1] = fRec9[0];
			fVec2[1] = fVec2[0];
			fVec3[1] = fVec3[0];
			fVec4[1] = fVec4[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFds_pianohouse()    { return new Fds_pianohouse(); }

class Fds_organ909 : public dsp {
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
	float fConst4;
	int iRec2[2];
	int iRec3[2];
	float fConst5;
	float fRec4[2];
	FAUSTFLOAT fHslider2;
	float fConst6;
	int iRec5[2];
	int iRec6[2];
	float fConst7;
	int iRec7[2];
	int iRec8[2];
	float fRec9[2];
	FAUSTFLOAT fHslider3;
 public:
	Fds_organ909() {}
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
		fConst2 = std::max<float>(1.0f, 0.001f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 1.0f / fConst0;
		fConst5 = std::exp(-(2e+01f / fConst0));
		fConst6 = 0.5f / fConst0;
		fConst7 = 1.5f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.6f);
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
			fRec4[l6] = 0.0f;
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
	virtual Fds_organ909* clone() {
		return new Fds_organ909();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Knock", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.04f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00196f));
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
		float fSlow4 = 0.45f / std::max<float>(1.0f, fConst0 * fSlow3);
		float fSlow5 = float(fHslider1);
		float fSlow6 = fConst4 * fSlow5;
		float fSlow7 = 1.0737418e+09f * (fSlow6 - std::rint(fSlow6));
		float fSlow8 = std::floor(fSlow7);
		int iSlow9 = int(16777216.0f * (fSlow7 - fSlow8));
		int iSlow10 = int(fSlow8);
		float fSlow11 = float(fHslider2);
		float fSlow12 = fConst6 * fSlow5;
		float fSlow13 = 1.0737418e+09f * (fSlow12 - std::rint(fSlow12));
		float fSlow14 = std::floor(fSlow13);
		int iSlow15 = int(16777216.0f * (fSlow13 - fSlow14));
		int iSlow16 = int(fSlow14);
		float fSlow17 = fConst7 * fSlow5;
		float fSlow18 = 1.0737418e+09f * (fSlow17 - std::rint(fSlow17));
		float fSlow19 = std::floor(fSlow18);
		int iSlow20 = int(16777216.0f * (fSlow18 - fSlow19));
		int iSlow21 = int(fSlow19);
		int iSlow22 = std::fabs(fSlow3) < 1.1920929e-07f;
		float fSlow23 = ((iSlow22) ? 0.0f : std::exp(-(fConst4 / ((iSlow22) ? 1.0f : fSlow3))));
		float fSlow24 = 0.8f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow9 + iRec3[1];
			iRec2[0] = ((iTemp0) ? 0 : (iSlow10 + iRec2[1] + (iTemp1 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec2[0] >> 6);
			float fTemp3 = std::sin(6.2831855f * (fTemp2 - std::floor(fTemp2)));
			float fTemp4 = fSlow0 - fVec1[1];
			float fTemp5 = fTemp4 * float(fTemp4 > 0.0f);
			float fTemp6 = ((fTemp5 > fRec4[1]) ? 0.0f : fConst5);
			fRec4[0] = fTemp5 * (1.0f - fTemp6) + fRec4[1] * fTemp6;
			int iTemp7 = iSlow15 + iRec6[1];
			iRec5[0] = ((iTemp0) ? 0 : (iSlow16 + iRec5[1] + (iTemp7 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp0) ? 0 : iTemp7 & 16777215);
			float fTemp8 = 5.9604645e-08f * float(iRec5[0] >> 6) + fSlow11 * fRec4[0] * fTemp3;
			int iTemp9 = iSlow20 + iRec8[1];
			iRec7[0] = ((iTemp0) ? 0 : (iSlow21 + iRec7[1] + (iTemp9 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp0) ? 0 : iTemp9 & 16777215);
			float fTemp10 = 5.9604645e-08f * float(iRec7[0] >> 6);
			float fTemp11 = ((fTemp5 > fRec9[1]) ? 0.0f : fSlow23);
			fRec9[0] = fTemp5 * (1.0f - fTemp11) + fRec9[1] * fTemp11;
			output0[i0] = FAUSTFLOAT(fSlow24 * (0.35f * fRec9[0] * std::sin(6.2831855f * (fTemp10 - std::floor(fTemp10))) + std::sin(6.2831855f * (fTemp8 - std::floor(fTemp8))) + 0.5f * fTemp3) * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fSlow4 * (fConst2 - fRec1[0]) + 1.0f, 0.55f)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			fRec4[1] = fRec4[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFds_organ909()    { return new Fds_organ909(); }

static float Fds_pluckdeep_faustpower2_f(float value) {
	return value * value;
}
class Fds_pluckdeep : public dsp {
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
	int IOTA0;
	int iConst6;
	int iConst7;
	float fConst9;
	int iConst10;
	int iConst11;
	float fConst12;
	float fConst14;
	float fConst15;
	float fRec3[2];
	float fVec2[2];
	int iRec8[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst16;
	float fConst17;
	int iRec9[2];
	int iRec10[2];
	int iRec12[2];
	int iRec13[2];
	int iRec16[2];
	int iRec17[2];
	float fVec3[2];
	float fConst18;
	float fVec4[4096];
	float fConst19;
	float fConst20;
	float fRec15[2];
	float fConst21;
	float fRec5[2];
	float fRec6[2];
	float fRec2[65536];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
 public:
	Fds_pluckdeep() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.9f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.002f * fConst0);
		fConst3 = 1.0f / fConst2;
		float fConst4 = std::max<float>(0.0f, std::min<float>(0.24f * fConst0, 1.31e+05f));
		int iConst5 = int(std::min<float>(131073.0f, fConst4));
		iConst6 = std::min<int>(131073, std::max<int>(0, iConst5 + 1));
		iConst7 = iConst6 + 1;
		float fConst8 = std::floor(fConst4);
		fConst9 = fConst4 - fConst8;
		iConst10 = std::min<int>(131073, std::max<int>(0, iConst5));
		iConst11 = iConst10 + 1;
		fConst12 = fConst8 + (1.0f - fConst4);
		float fConst13 = std::tan(std::max<float>(0.0f, std::min<float>(6911.504f / fConst0, 1.5676547f)));
		fConst14 = fConst13 * std::min<float>(3.4028235e+38f, 1.0f / (fConst13 + 1.0f));
		fConst15 = 2.0f * fConst14;
		fConst16 = 3.1415927f / fConst0;
		fConst17 = 1.0f / fConst0;
		fConst18 = 0.25f * fConst0;
		fConst19 = 0.5f * fConst0;
		fConst20 = 1.0f - 48.0f / fConst0;
		fConst21 = 4.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.16f);
		fHslider1 = FAUSTFLOAT(1.8e+03f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.3f);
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
		IOTA0 = 0;
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec8[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec9[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec10[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec12[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec13[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec16[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec17[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fVec3[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 4096; l14 = l14 + 1) {
			fVec4[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec5[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec6[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 65536; l18 = l18 + 1) {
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
	virtual Fds_pluckdeep* clone() {
		return new Fds_pluckdeep();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Open", &fHslider1, FAUSTFLOAT(1.8e+03f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.9f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Close", &fHslider0, FAUSTFLOAT(0.16f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00148f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Echo", &fHslider3, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow3 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = float(fHslider1);
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::fabs(0.997f * fSlow5);
		float fSlow7 = fConst17 * fSlow6;
		float fSlow8 = 1.0737418e+09f * (fSlow7 - std::floor(fSlow7));
		float fSlow9 = std::floor(fSlow8);
		int iSlow10 = int(16777216.0f * (fSlow8 - fSlow9));
		int iSlow11 = int(fSlow9);
		float fSlow12 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow6));
		float fSlow13 = std::fabs(1.003f * fSlow5);
		float fSlow14 = fConst17 * fSlow13;
		float fSlow15 = 1.0737418e+09f * (fSlow14 - std::floor(fSlow14));
		float fSlow16 = std::floor(fSlow15);
		int iSlow17 = int(16777216.0f * (fSlow15 - fSlow16));
		int iSlow18 = int(fSlow16);
		float fSlow19 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow13));
		float fSlow20 = std::max<float>(fSlow5, 23.44895f);
		float fSlow21 = std::max<float>(2e+01f, std::fabs(fSlow20));
		float fSlow22 = fConst17 * fSlow21;
		float fSlow23 = 1.0737418e+09f * (fSlow22 - std::rint(fSlow22));
		float fSlow24 = std::floor(fSlow23);
		int iSlow25 = int(16777216.0f * (fSlow23 - fSlow24));
		int iSlow26 = int(fSlow24);
		float fSlow27 = fConst18 / fSlow21;
		float fSlow28 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst19 / fSlow20));
		int iSlow29 = int(fSlow28);
		int iSlow30 = iSlow29 + 1;
		float fSlow31 = std::floor(fSlow28);
		float fSlow32 = fSlow28 - fSlow31;
		float fSlow33 = fSlow31 + (1.0f - fSlow28);
		float fSlow34 = fConst21 * fSlow5;
		float fSlow35 = float(fHslider3);
		float fSlow36 = 0.7f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = fConst12 * fRec2[(IOTA0 - iConst11) & 65535] + fConst9 * fRec2[(IOTA0 - iConst7) & 65535] - fRec3[1];
			fRec3[0] = fRec3[1] + fConst15 * fTemp0;
			float fRec4 = fRec3[1] + fConst14 * fTemp0;
			float fTemp1 = fSlow0 - fVec1[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			fVec2[0] = fTemp2;
			iRec8[0] = (iRec8[1] + (iRec8[1] > 0)) * (fTemp2 <= fVec2[1]) + (fTemp2 > fVec2[1]);
			float fTemp3 = float(iRec8[0]);
			float fTemp4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst16 * std::min<float>(1.2e+04f, fSlow5 + fSlow4 * std::max<float>(0.0f, std::min<float>(fConst3 * fTemp3, fSlow3 * (fConst2 - fTemp3) + 1.0f)) + 1.5e+02f), 1.5676547f)));
			int iTemp5 = iSlow10 + iRec10[1];
			int iTemp6 = iSlow11 + iRec9[1] + (iTemp5 >> 24);
			iRec9[0] = iTemp6 & 1073741823;
			iRec10[0] = iTemp5 & 16777215;
			int iRec11 = iTemp6;
			float fTemp7 = float(iRec11 & 1073741823);
			int iTemp8 = iSlow17 + iRec13[1];
			int iTemp9 = iSlow18 + iRec12[1] + (iTemp8 >> 24);
			iRec12[0] = iTemp9 & 1073741823;
			iRec13[0] = iTemp8 & 16777215;
			int iRec14 = iTemp9;
			float fTemp10 = float(iRec14 & 1073741823);
			int iTemp11 = 1 - iVec0[1];
			int iTemp12 = iSlow25 + iRec17[1];
			iRec16[0] = ((iTemp11) ? 0 : (iSlow26 + iRec16[1] + (iTemp12 >> 24)) & 1073741823);
			iRec17[0] = ((iTemp11) ? 0 : iTemp12 & 16777215);
			float fTemp13 = Fds_pluckdeep_faustpower2_f(1.1920929e-07f * float(iRec16[0] >> 6) + -1.0f);
			fVec3[0] = fTemp13;
			float fTemp14 = fSlow27 * float(iVec0[1]) * (fTemp13 - fVec3[1]);
			fVec4[IOTA0 & 4095] = fTemp14;
			fRec15[0] = fConst20 * fRec15[1] + fTemp14 - (fSlow33 * fVec4[(IOTA0 - iSlow29) & 4095] + fSlow32 * fVec4[(IOTA0 - iSlow30) & 4095]);
			float fTemp15 = fRec5[1] + fTemp4 * (fSlow34 * fRec15[0] + 0.4f * (2.0f * ((iRec14 > 1073741823) ? fSlow19 * fTemp10 + 1.0f : 9.313226e-10f * fTemp10) + -1.0f - fSlow14 + (2.0f * ((iRec11 > 1073741823) ? fSlow12 * fTemp7 + 1.0f : 9.313226e-10f * fTemp7) + -1.0f - fSlow7)) + fRec5[1] * (-0.625f - fTemp4) - fRec6[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp4 * (fTemp4 + 0.625f) + 1.0f));
			fRec5[0] = 2.0f * fTemp15 - fRec5[1];
			float fTemp16 = fRec6[1] + fTemp4 * fTemp15;
			fRec6[0] = 2.0f * fTemp16 - fRec6[1];
			float fRec7 = fTemp16;
			fRec2[IOTA0 & 65535] = fRec7 + 0.45f * fRec4;
			output0[i0] = FAUSTFLOAT(fSlow36 * (fRec7 + fSlow35 * (fConst12 * fRec2[(IOTA0 - iConst10) & 65535] + fConst9 * fRec2[(IOTA0 - iConst6) & 65535])) * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], 1.0f) - fConst1 * float(iRec0[0])));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			IOTA0 = IOTA0 + 1;
			fRec3[1] = fRec3[0];
			fVec2[1] = fVec2[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			iRec16[1] = iRec16[0];
			iRec17[1] = iRec17[0];
			fVec3[1] = fVec3[0];
			fRec15[1] = fRec15[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFds_pluckdeep()    { return new Fds_pluckdeep(); }

/* link with : "" */
class Fds_screechSIG0 {
  private:
	int iVec2[2];
	int iRec5[2];
  public:
	int getNumInputsFds_screechSIG0() {
		return 0;
	}
	int getNumOutputsFds_screechSIG0() {
		return 1;
	}
	void instanceInitFds_screechSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec5[l5] = 0;
		}
	}
	void fillFds_screechSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec5[0] = (iVec2[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec2[1] = iVec2[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fds_screechSIG0* newFds_screechSIG0() { return (Fds_screechSIG0*)new Fds_screechSIG0(); }
static void deleteFds_screechSIG0(Fds_screechSIG0* dsp) { delete dsp; }
static float ftbl0Fds_screechSIG0[65536];
class Fds_screech : public dsp {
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
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst4;
	FAUSTFLOAT fHslider3;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider4;
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider5;
 public:
	Fds_screech() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fds_screechSIG0* sig0 = newFds_screechSIG0();
		sig0->instanceInitFds_screechSIG0(sample_rate);
		sig0->fillFds_screechSIG0(65536, ftbl0Fds_screechSIG0);
		deleteFds_screechSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.06f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.004f * fConst0);
		fConst3 = 1.0f / fConst0;
		fConst4 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(7.0f);
		fHslider1 = FAUSTFLOAT(5.0f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(9.0f);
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
	virtual Fds_screech* clone() {
		return new Fds_screech();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider4, FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Howl", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.013f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Shake", &fHslider0, FAUSTFLOAT(7.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0195f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider3, FAUSTFLOAT(9.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(25.0f), FAUSTFLOAT(0.024f));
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
		float fSlow3 = fConst3 * float(fHslider0);
		float fSlow4 = 1.0737418e+09f * (fSlow3 - std::rint(fSlow3));
		float fSlow5 = std::floor(fSlow4);
		int iSlow6 = int(16777216.0f * (fSlow4 - fSlow5));
		int iSlow7 = int(fSlow5);
		float fSlow8 = float(fHslider2);
		float fSlow9 = fSlow8 * float(fHslider1);
		float fSlow10 = 1.0f / float(fHslider3);
		float fSlow11 = std::max<float>(std::fabs(fSlow10), 1.0f);
		float fSlow12 = 1.0f / fSlow11;
		float fSlow13 = std::fabs(fSlow8);
		float fSlow14 = fConst3 * fSlow13;
		float fSlow15 = 1.0737418e+09f * (fSlow14 - std::floor(fSlow14));
		float fSlow16 = std::floor(fSlow15);
		int iSlow17 = int(16777216.0f * (fSlow15 - fSlow16));
		int iSlow18 = int(fSlow16);
		float fSlow19 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow13));
		float fSlow20 = std::pow(1e+01f, 0.05f * float(fHslider4));
		float fSlow21 = 0.6f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow6 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow7 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * std::min<float>(1.2e+04f, fSlow9 * (0.3f * ftbl0Fds_screechSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))] + 1.0f)), 1.5676547f)));
			int iTemp3 = iSlow17 + iRec9[1];
			int iTemp4 = iSlow18 + iRec8[1] + (iTemp3 >> 24);
			iRec8[0] = iTemp4 & 1073741823;
			iRec9[0] = iTemp3 & 16777215;
			int iRec10 = iTemp4;
			float fTemp5 = float(iRec10 & 1073741823);
			float fTemp6 = fRec2[1] + fSlow11 * fTemp2 * (tanhf(fSlow20 * (2.0f * ((iRec10 > 1073741823) ? fSlow19 * fTemp5 + 1.0f : 9.313226e-10f * fTemp5) + -1.0f - fSlow14)) - fSlow12 * (fSlow10 * fRec2[1] + fSlow12 * (fSlow11 * fTemp2 * fRec2[1] + fRec3[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp2 * (fSlow10 + fTemp2) + 1.0f));
			fRec2[0] = 2.0f * fTemp6 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fSlow11 * fTemp2 * fTemp6) - fRec3[1];
			float fRec4 = fSlow12 * fTemp6;
			output0[i0] = FAUSTFLOAT(fSlow21 * tanhf(2.0f * fRec4) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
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
		}
	}
};
dsp* makeFds_screech()    { return new Fds_screech(); }

class Fds_stabchord : public dsp {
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
	float fVec1[2];
	int iRec5[2];
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider1;
	float fConst6;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst7;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider4;
	int iRec9[2];
	int iRec10[2];
	FAUSTFLOAT fHslider5;
	int iRec12[2];
	int iRec13[2];
	int iRec15[2];
	int iRec16[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider6;
 public:
	Fds_stabchord() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.002f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = std::max<float>(1.0f, 0.001f * fConst0);
		fConst5 = 1.0f / fConst4;
		fConst6 = 3.1415927f / fConst0;
		fConst7 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.2f);
		fHslider1 = FAUSTFLOAT(6e+03f);
		fHslider2 = FAUSTFLOAT(1e+01f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(7.0f);
		fHslider5 = FAUSTFLOAT(3.0f);
		fHslider6 = FAUSTFLOAT(0.8f);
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
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec5[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec6[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec7[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec9[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec10[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec12[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec13[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec15[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec16[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec2[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec3[l14] = 0.0f;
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
	virtual Fds_stabchord* clone() {
		return new Fds_stabchord();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider5, "1", "");
		ui_interface->addHorizontalSlider("Third", &fHslider5, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->addHorizontalSlider("Fifth", &fHslider4, FAUSTFLOAT(7.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Top", &fHslider2, FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Open", &fHslider1, FAUSTFLOAT(6e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(1.3e+04f), FAUSTFLOAT(12.7f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider0, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.03f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00197f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider6, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = 0.65f / fSlow3;
		float fSlow5 = 1.0f / fSlow3;
		float fSlow6 = float(fHslider1);
		float fSlow7 = float(fHslider3);
		float fSlow8 = std::fabs(fSlow7 * std::pow(2.0f, 0.083333336f * float(fHslider2)));
		float fSlow9 = fConst7 * fSlow8;
		float fSlow10 = 1.0737418e+09f * (fSlow9 - std::floor(fSlow9));
		float fSlow11 = std::floor(fSlow10);
		int iSlow12 = int(16777216.0f * (fSlow10 - fSlow11));
		int iSlow13 = int(fSlow11);
		float fSlow14 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow8));
		float fSlow15 = std::fabs(fSlow7 * std::pow(2.0f, 0.083333336f * float(fHslider4)));
		float fSlow16 = fConst7 * fSlow15;
		float fSlow17 = 1.0737418e+09f * (fSlow16 - std::floor(fSlow16));
		float fSlow18 = std::floor(fSlow17);
		int iSlow19 = int(16777216.0f * (fSlow17 - fSlow18));
		int iSlow20 = int(fSlow18);
		float fSlow21 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow15));
		float fSlow22 = std::fabs(fSlow7 * std::pow(2.0f, 0.083333336f * float(fHslider5)));
		float fSlow23 = fConst7 * fSlow22;
		float fSlow24 = 1.0737418e+09f * (fSlow23 - std::floor(fSlow23));
		float fSlow25 = std::floor(fSlow24);
		int iSlow26 = int(16777216.0f * (fSlow24 - fSlow25));
		int iSlow27 = int(fSlow25);
		float fSlow28 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow22));
		float fSlow29 = std::fabs(fSlow7);
		float fSlow30 = fConst7 * fSlow29;
		float fSlow31 = 1.0737418e+09f * (fSlow30 - std::floor(fSlow30));
		float fSlow32 = std::floor(fSlow31);
		int iSlow33 = int(16777216.0f * (fSlow31 - fSlow32));
		int iSlow34 = int(fSlow32);
		float fSlow35 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow29));
		float fSlow36 = fConst7 * (fSlow8 + fSlow29 + fSlow22 + fSlow15);
		float fSlow37 = float(fHslider6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			fVec1[0] = fTemp1;
			iRec5[0] = (iRec5[1] + (iRec5[1] > 0)) * (fTemp1 <= fVec1[1]) + (fTemp1 > fVec1[1]);
			float fTemp2 = float(iRec5[0]);
			float fTemp3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * std::min<float>(1.4e+04f, fSlow6 * std::max<float>(0.0f, std::min<float>(fConst5 * fTemp2, fSlow5 * (fConst4 - fTemp2) + 1.0f)) + 4e+02f), 1.5676547f)));
			int iTemp4 = iSlow12 + iRec7[1];
			int iTemp5 = iSlow13 + iRec6[1] + (iTemp4 >> 24);
			iRec6[0] = iTemp5 & 1073741823;
			iRec7[0] = iTemp4 & 16777215;
			int iRec8 = iTemp5;
			float fTemp6 = float(iRec8 & 1073741823);
			int iTemp7 = iSlow19 + iRec10[1];
			int iTemp8 = iSlow20 + iRec9[1] + (iTemp7 >> 24);
			iRec9[0] = iTemp8 & 1073741823;
			iRec10[0] = iTemp7 & 16777215;
			int iRec11 = iTemp8;
			float fTemp9 = float(iRec11 & 1073741823);
			int iTemp10 = iSlow26 + iRec13[1];
			int iTemp11 = iSlow27 + iRec12[1] + (iTemp10 >> 24);
			iRec12[0] = iTemp11 & 1073741823;
			iRec13[0] = iTemp10 & 16777215;
			int iRec14 = iTemp11;
			float fTemp12 = float(iRec14 & 1073741823);
			int iTemp13 = iSlow33 + iRec16[1];
			int iTemp14 = iSlow34 + iRec15[1] + (iTemp13 >> 24);
			iRec15[0] = iTemp14 & 1073741823;
			iRec16[0] = iTemp13 & 16777215;
			int iRec17 = iTemp14;
			float fTemp15 = float(iRec17 & 1073741823);
			float fTemp16 = fRec2[1] - fTemp3 * (fRec3[1] + 0.35f * (fSlow36 + 2.0f * (1.0f - (((iRec17 > 1073741823) ? fSlow35 * fTemp15 + 1.0f : 9.313226e-10f * fTemp15) + ((iRec14 > 1073741823) ? fSlow28 * fTemp12 + 1.0f : 9.313226e-10f * fTemp12)) + (1.0f - (((iRec11 > 1073741823) ? fSlow21 * fTemp9 + 1.0f : 9.313226e-10f * fTemp9) + ((iRec8 > 1073741823) ? fSlow14 * fTemp6 + 1.0f : 9.313226e-10f * fTemp6))))) + 0.71428573f * fRec2[1] + fTemp3 * fRec2[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp3 * (fTemp3 + 0.71428573f) + 1.0f));
			fRec2[0] = 2.0f * fTemp16 - fRec2[1];
			float fTemp17 = fRec3[1] + fTemp3 * fTemp16;
			fRec3[0] = 2.0f * fTemp17 - fRec3[1];
			float fRec4 = fTemp17;
			output0[i0] = FAUSTFLOAT(fSlow37 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fSlow4 * (fConst2 - fRec1[0]) + 1.0f, 0.35f)) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fVec1[1] = fVec1[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			iRec15[1] = iRec15[0];
			iRec16[1] = iRec16[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFds_stabchord()    { return new Fds_stabchord(); }

/* link with : "" */
class Fds_tomline : public dsp {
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
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst4;
	int iRec4[2];
	int iRec5[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
 public:
	Fds_tomline() {}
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.002f * fConst0);
		fConst3 = 1.0f / fConst0;
		fConst4 = 0.5f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(8.0f);
		fHslider1 = FAUSTFLOAT(3.0f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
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
	virtual Fds_tomline* clone() {
		return new Fds_tomline();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Tight", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0095f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->addHorizontalSlider("Dirt", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.019f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Hit", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.004f));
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
		float fSlow3 = fConst3 * float(fHslider0);
		float fSlow4 = 1.0737418e+09f * (fSlow3 - std::rint(fSlow3));
		float fSlow5 = std::floor(fSlow4);
		int iSlow6 = int(16777216.0f * (fSlow4 - fSlow5));
		int iSlow7 = int(fSlow5);
		float fSlow8 = float(fHslider1);
		float fSlow9 = 0.8f * float(fHslider2);
		float fSlow10 = fConst4 * float(fHslider3);
		float fSlow11 = float(fHslider4) + 1.0f;
		float fSlow12 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow6 + iRec3[1];
			iRec2[0] = ((iTemp0) ? 0 : (iSlow7 + iRec2[1] + (iTemp1 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 1.0f - 5.9604645e-08f * float(iRec2[0] >> 6);
			float fTemp3 = fSlow10 * (fSlow9 * std::pow(fTemp2, 14.0f) + 1.0f);
			float fTemp4 = 1.0737418e+09f * (fTemp3 - std::rint(fTemp3));
			float fTemp5 = std::floor(fTemp4);
			int iTemp6 = iRec5[1] + int(16777216.0f * (fTemp4 - fTemp5));
			iRec4[0] = ((iTemp0) ? 0 : (iRec4[1] + int(fTemp5) + (iTemp6 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp0) ? 0 : iTemp6 & 16777215);
			float fTemp7 = 5.9604645e-08f * float(iRec4[0] >> 6);
			output0[i0] = FAUSTFLOAT(fSlow12 * tanhf(fSlow11 * std::sin(6.2831855f * (fTemp7 - std::floor(fTemp7))) * std::pow(fTemp2, fSlow8)) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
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
dsp* makeFds_tomline()    { return new Fds_tomline(); }

class Fhs_whineSIG0 {
  private:
	int iVec2[2];
	int iRec7[2];
  public:
	int getNumInputsFhs_whineSIG0() {
		return 0;
	}
	int getNumOutputsFhs_whineSIG0() {
		return 1;
	}
	void instanceInitFhs_whineSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec7[l5] = 0;
		}
	}
	void fillFhs_whineSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec7[0] = (iVec2[1] + iRec7[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec7[0]));
			iVec2[1] = iVec2[0];
			iRec7[1] = iRec7[0];
		}
	}
};
static Fhs_whineSIG0* newFhs_whineSIG0() { return (Fhs_whineSIG0*)new Fhs_whineSIG0(); }
static void deleteFhs_whineSIG0(Fhs_whineSIG0* dsp) { delete dsp; }
static float ftbl0Fhs_whineSIG0[65536];
class Fhs_whine : public dsp {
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
	int iConst7;
	int iConst8;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fVec3[2];
	FAUSTFLOAT fHslider3;
	float fConst9;
	float fRec10[2];
	int iRec5[2];
	int iRec6[2];
	int iRec11[2];
	int iRec12[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider4;
 public:
	Fhs_whine() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fhs_whineSIG0* sig0 = newFhs_whineSIG0();
		sig0->instanceInitFhs_whineSIG0(sample_rate);
		sig0->fillFhs_whineSIG0(65536, ftbl0Fhs_whineSIG0);
		deleteFhs_whineSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.08f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.01f * fConst0);
		fConst3 = 3.1415927f / fConst0;
		float fConst4 = 5.7f / fConst0;
		float fConst5 = 1.0737418e+09f * (fConst4 - std::rint(fConst4));
		float fConst6 = std::floor(fConst5);
		iConst7 = int(16777216.0f * (fConst5 - fConst6));
		iConst8 = int(fConst6);
		fConst9 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(3.5e+03f);
		fHslider1 = FAUSTFLOAT(0.007f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.06f);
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
			iRec8[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec9[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec10[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec5[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec6[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec11[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec12[l13] = 0;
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
	virtual Fhs_whine* clone() {
		return new Fhs_whine();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(3.5e+03f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(1e+04f), FAUSTFLOAT(9.2f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Glide", &fHslider3, FAUSTFLOAT(0.06f), FAUSTFLOAT(0.002f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.000498f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Vibrato", &fHslider1, FAUSTFLOAT(0.007f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.03f), FAUSTFLOAT(3e-05f));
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
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * float(fHslider0), 1.5676547f)));
		float fSlow4 = fSlow3 + 1.4142135f;
		float fSlow5 = float(fHslider1);
		float fSlow6 = float(fHslider2);
		float fSlow7 = float(fHslider3);
		int iSlow8 = std::fabs(fSlow7) < 1.1920929e-07f;
		float fSlow9 = ((iSlow8) ? 0.0f : std::exp(-(fConst9 / ((iSlow8) ? 1.0f : fSlow7))));
		float fSlow10 = 2.0f * fSlow6;
		float fSlow11 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 * fSlow4 + 1.0f));
		float fSlow12 = 2.0f * fSlow11;
		float fSlow13 = 2.0f * fSlow3;
		float fSlow14 = 0.8f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iConst7 + iRec9[1];
			iRec8[0] = ((iTemp0) ? 0 : (iConst8 + iRec8[1] + (iTemp1 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			fVec3[0] = fSlow6;
			fRec10[0] = fSlow9 * (fRec10[1] + std::min<float>(3.4028235e+38f, -(2.0f * (fSlow6 - fVec3[1]))));
			float fTemp2 = (fSlow10 + fRec10[0]) * (fSlow5 * ftbl0Fhs_whineSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec8[0] >> 6)), 65535))] + 1.0f);
			float fTemp3 = fConst9 * fTemp2;
			float fTemp4 = 1.0737418e+09f * (fTemp3 - std::rint(fTemp3));
			float fTemp5 = std::floor(fTemp4);
			int iTemp6 = iRec6[1] + int(16777216.0f * (fTemp4 - fTemp5));
			iRec5[0] = ((iTemp0) ? 0 : (iRec5[1] + int(fTemp5) + (iTemp6 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp0) ? 0 : iTemp6 & 16777215);
			float fTemp7 = 5.9604645e-08f * float(iRec5[0] >> 6);
			float fTemp8 = std::fabs(fTemp2);
			float fTemp9 = fConst9 * fTemp8;
			float fTemp10 = 1.0737418e+09f * (fTemp9 - std::floor(fTemp9));
			float fTemp11 = std::floor(fTemp10);
			int iTemp12 = iRec12[1] + int(16777216.0f * (fTemp10 - fTemp11));
			int iTemp13 = iRec11[1] + int(fTemp11) + (iTemp12 >> 24);
			iRec11[0] = iTemp13 & 1073741823;
			iRec12[0] = iTemp12 & 16777215;
			int iRec13 = iTemp13;
			float fTemp14 = float(iRec13 & 1073741823);
			float fTemp15 = 0.4f * (2.0f * ((iRec13 > 1073741823) ? 9.313226e-10f * fTemp14 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp8)) + 1.0f : 9.313226e-10f * fTemp14) + (-1.0f - fTemp9)) + 0.5f * std::sin(6.2831855f * (fTemp7 - std::floor(fTemp7)));
			float fTemp16 = fTemp15 - (fSlow4 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fSlow12 * fTemp16;
			float fTemp17 = fRec2[1] + fSlow11 * fTemp16;
			fRec3[0] = fRec3[1] + fSlow13 * fTemp17;
			float fRec4 = fRec3[1] + fSlow3 * fTemp17;
			output0[i0] = FAUSTFLOAT(fSlow14 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fVec3[1] = fVec3[0];
			fRec10[1] = fRec10[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFhs_whine()    { return new Fhs_whine(); }

/* link with : "" */
class Fhs_rhodesySIG0 {
  private:
	int iVec4[2];
	int iRec13[2];
  public:
	int getNumInputsFhs_rhodesySIG0() {
		return 0;
	}
	int getNumOutputsFhs_rhodesySIG0() {
		return 1;
	}
	void instanceInitFhs_rhodesySIG0(int sample_rate) {
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iVec4[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec13[l12] = 0;
		}
	}
	void fillFhs_rhodesySIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec4[0] = 1;
			iRec13[0] = (iVec4[1] + iRec13[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec13[0]));
			iVec4[1] = iVec4[0];
			iRec13[1] = iRec13[0];
		}
	}
};
static Fhs_rhodesySIG0* newFhs_rhodesySIG0() { return (Fhs_rhodesySIG0*)new Fhs_rhodesySIG0(); }
static void deleteFhs_rhodesySIG0(Fhs_rhodesySIG0* dsp) { delete dsp; }
static float ftbl0Fhs_rhodesySIG0[65536];
class Fhs_rhodesy : public dsp {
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
	float fConst5;
	int iConst9;
	int iConst10;
	int iRec3[2];
	int iRec4[2];
	float fVec2[2];
	float fVec3[2];
	int iRec5[2];
	float fRec2[2];
	int iRec6[2];
	FAUSTFLOAT fHslider1;
	float fConst11;
	int iConst15;
	int iConst16;
	int iRec14[2];
	int iRec15[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst17;
	int iRec11[2];
	int iRec12[2];
	float fConst18;
	float fRec16[2];
	float fConst19;
	int iRec17[2];
	int iRec18[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fConst20;
	float fRec9[2];
	float fVec5[2];
	float fConst21;
	float fRec8[2];
 public:
	Fhs_rhodesy() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fhs_rhodesySIG0* sig0 = newFhs_rhodesySIG0();
		sig0->instanceInitFhs_rhodesySIG0(sample_rate);
		sig0->fillFhs_rhodesySIG0(65536, ftbl0Fhs_rhodesySIG0);
		deleteFhs_rhodesySIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.003f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst5 = 1.0f / std::max<float>(1.0f, 0.01f * fConst0);
		float fConst6 = 6.0f / fConst0;
		float fConst7 = 1.0737418e+09f * (fConst6 - std::rint(fConst6));
		float fConst8 = std::floor(fConst7);
		iConst9 = int(16777216.0f * (fConst7 - fConst8));
		iConst10 = int(fConst8);
		fConst11 = tanhf(0.2f);
		float fConst12 = 0.8f / fConst0;
		float fConst13 = 1.0737418e+09f * (fConst12 - std::rint(fConst12));
		float fConst14 = std::floor(fConst13);
		iConst15 = int(16777216.0f * (fConst13 - fConst14));
		iConst16 = int(fConst14);
		fConst17 = 7.0f / fConst0;
		fConst18 = std::exp(-(1e+01f / fConst0));
		fConst19 = 1.0f / fConst0;
		fConst20 = 3.1415927f / fConst0;
		fConst21 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.6f);
		fHslider1 = FAUSTFLOAT(0.15f);
		fHslider2 = FAUSTFLOAT(0.004f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(0.8f);
		fHslider5 = FAUSTFLOAT(2.2e+03f);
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
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec5[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec2[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec6[l10] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec14[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec15[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec11[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec12[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec16[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec17[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec18[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec9[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fVec5[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec8[l22] = 0.0f;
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
	virtual Fhs_rhodesy* clone() {
		return new Fhs_rhodesy();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider5, "1", "");
		ui_interface->declare(&fHslider5, "scale", "log");
		ui_interface->declare(&fHslider5, "unit", "Hz");
		ui_interface->addHorizontalSlider("Dust", &fHslider5, FAUSTFLOAT(2.2e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(7.5f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Crackle", &fHslider1, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider0, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.2f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0058f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Wobble", &fHslider2, FAUSTFLOAT(0.004f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.02f), FAUSTFLOAT(2e-05f));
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
		float fSlow3 = 0.9f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = 1.8626452e-10f * float(fHslider1);
		float fSlow5 = float(fHslider2);
		float fSlow6 = float(fHslider3);
		float fSlow7 = fConst17 * fSlow6;
		float fSlow8 = fConst19 * fSlow6;
		float fSlow9 = float(fHslider4);
		float fSlow10 = 0.35f * fSlow9;
		float fSlow11 = std::tan(std::max<float>(0.0f, std::min<float>(fConst20 * float(fHslider5), 1.5676547f)));
		float fSlow12 = fSlow11 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow11 + 1.0f));
		float fSlow13 = 2.0f * fSlow12;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = float(iRec0[0]);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iConst9 + iRec4[1];
			iRec3[0] = ((iTemp1) ? 0 : (iConst10 + iRec3[1] + (iTemp2 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = float(iRec3[0] >> 6);
			fVec2[0] = fTemp3;
			float fTemp4 = fTemp3 - fVec2[1];
			fVec3[0] = fTemp4;
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			fRec2[0] = ((((5.9604645e-08f * fVec3[1]) <= 0.0f) & ((5.9604645e-08f * fTemp4) > 0.0f)) ? 4.656613e-10f * float(iRec5[0]) : fRec2[1]);
			float fTemp5 = 0.5f * (fRec2[0] + 1.0f);
			int iTemp6 = 1103515245 * (iRec6[1] + 12345);
			iRec6[0] = 1103515245 * (iTemp6 + 12345);
			int iRec7 = iTemp6;
			int iTemp7 = iConst15 + iRec15[1];
			iRec14[0] = ((iTemp1) ? 0 : (iConst16 + iRec14[1] + (iTemp7 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp1) ? 0 : iTemp7 & 16777215);
			float fTemp8 = fSlow5 * ftbl0Fhs_rhodesySIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec14[0] >> 6)), 65535))] + 1.0f;
			float fTemp9 = fSlow7 * fTemp8;
			float fTemp10 = 1.0737418e+09f * (fTemp9 - std::rint(fTemp9));
			float fTemp11 = std::floor(fTemp10);
			int iTemp12 = iRec12[1] + int(16777216.0f * (fTemp10 - fTemp11));
			iRec11[0] = ((iTemp1) ? 0 : (iRec11[1] + int(fTemp11) + (iTemp12 >> 24)) & 1073741823);
			iRec12[0] = ((iTemp1) ? 0 : iTemp12 & 16777215);
			float fTemp13 = 5.9604645e-08f * float(iRec11[0] >> 6);
			float fTemp14 = fSlow0 - fVec1[1];
			float fTemp15 = fTemp14 * float(fTemp14 > 0.0f);
			float fTemp16 = ((fTemp15 > fRec16[1]) ? 0.0f : fConst18);
			fRec16[0] = fTemp15 * (1.0f - fTemp16) + fRec16[1] * fTemp16;
			float fTemp17 = fSlow8 * fTemp8;
			float fTemp18 = 1.0737418e+09f * (fTemp17 - std::rint(fTemp17));
			float fTemp19 = std::floor(fTemp18);
			int iTemp20 = iRec18[1] + int(16777216.0f * (fTemp18 - fTemp19));
			iRec17[0] = ((iTemp1) ? 0 : (iRec17[1] + int(fTemp19) + (iTemp20 >> 24)) & 1073741823);
			iRec18[0] = ((iTemp1) ? 0 : iTemp20 & 16777215);
			float fTemp21 = 5.9604645e-08f * float(iRec17[0] >> 6);
			float fTemp22 = fTemp21 + fSlow10 * std::sin(6.2831855f * (fTemp21 - std::floor(fTemp21)));
			float fTemp23 = std::sin(6.2831855f * (fTemp22 - std::floor(fTemp22))) + 0.05f * fRec16[0] * std::sin(6.2831855f * (fTemp13 - std::floor(fTemp13))) - fRec9[1];
			fRec9[0] = fRec9[1] + fSlow13 * fTemp23;
			float fRec10 = fRec9[1] + fSlow12 * fTemp23;
			float fTemp24 = tanhf(fRec10 + 0.2f);
			fVec5[0] = fTemp24 - fConst11;
			fRec8[0] = fTemp24 + fConst21 * fRec8[1] - fVec5[1] - fConst11;
			output0[i0] = FAUSTFLOAT(fSlow9 * (fRec8[0] + fSlow4 * float(iRec7) * float(((5.9604645e-08f * fTemp3) >= fTemp5) * ((5.9604645e-08f * fVec2[1]) < fTemp5)) * std::max<float>(0.0f, std::min<float>(fConst5 * fRec1[0], 1.0f) - fConst4 * fTemp0)) * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fSlow3 * (fConst2 - fRec1[0]) + 1.0f, 0.1f)) * (1.0f - fConst1 * fTemp0)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec2[1] = fVec2[0];
			fVec3[1] = fVec3[0];
			iRec5[1] = iRec5[0];
			fRec2[1] = fRec2[0];
			iRec6[1] = iRec6[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			fRec16[1] = fRec16[0];
			iRec17[1] = iRec17[0];
			iRec18[1] = iRec18[0];
			fRec9[1] = fRec9[0];
			fVec5[1] = fVec5[0];
			fRec8[1] = fRec8[0];
		}
	}
};
dsp* makeFhs_rhodesy()    { return new Fhs_rhodesy(); }

/* link with : "" */
class Fhs_glide808 : public dsp {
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
	float fRec2[2];
	float fConst4;
	float fRec7[2];
	FAUSTFLOAT fHslider1;
	float fVec2[2];
	FAUSTFLOAT fHslider2;
	float fRec8[2];
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fConst5;
	float fRec3[2];
	FAUSTFLOAT fHslider5;
 public:
	Fhs_glide808() {}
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.001f * fConst0);
		fConst3 = 1.0f / fConst0;
		fConst4 = std::exp(-(83.333336f / fConst0));
		fConst5 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.4f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.05f);
		fHslider3 = FAUSTFLOAT(4.0f);
		fHslider4 = FAUSTFLOAT(1.8e+03f);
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
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec8[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec5[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec6[l9] = 0;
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
	virtual Fhs_glide808* clone() {
		return new Fhs_glide808();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Slide", &fHslider2, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.001f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.000499f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Dirt", &fHslider3, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.018f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider4, FAUSTFLOAT(1.8e+03f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(7.8f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider0, FAUSTFLOAT(1.4f), FAUSTFLOAT(0.1f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0059f));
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
		int iSlow4 = std::fabs(fSlow3) < 1.1920929e-07f;
		float fSlow5 = ((iSlow4) ? 0.0f : std::exp(-(fConst3 / ((iSlow4) ? 1.0f : fSlow3))));
		float fSlow6 = float(fHslider1);
		float fSlow7 = float(fHslider2);
		int iSlow8 = std::fabs(fSlow7) < 1.1920929e-07f;
		float fSlow9 = ((iSlow8) ? 0.0f : std::exp(-(fConst3 / ((iSlow8) ? 1.0f : fSlow7))));
		float fSlow10 = 0.5f * fSlow6;
		float fSlow11 = float(fHslider3) + 1.0f;
		float fSlow12 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider4), 1.5676547f)));
		float fSlow13 = fSlow12 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow12 + 1.0f));
		float fSlow14 = 2.0f * fSlow13;
		float fSlow15 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = fSlow0 - fVec1[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec2[1]) ? 0.0f : fSlow5);
			fRec2[0] = fTemp1 * (1.0f - fTemp2) + fRec2[1] * fTemp2;
			int iTemp3 = 1 - iVec0[1];
			float fTemp4 = ((fTemp1 > fRec7[1]) ? 0.0f : fConst4);
			fRec7[0] = fTemp1 * (1.0f - fTemp4) + fRec7[1] * fTemp4;
			fVec2[0] = fSlow6;
			fRec8[0] = fSlow9 * (std::min<float>(3.4028235e+38f, -(0.5f * (fSlow6 - fVec2[1]))) + fRec8[1]);
			float fTemp5 = fConst3 * (fSlow10 + fRec8[0]) * (1.2f * fRec7[0] + 1.0f);
			float fTemp6 = 1.0737418e+09f * (fTemp5 - std::rint(fTemp5));
			float fTemp7 = std::floor(fTemp6);
			int iTemp8 = iRec6[1] + int(16777216.0f * (fTemp6 - fTemp7));
			iRec5[0] = ((iTemp3) ? 0 : (iRec5[1] + int(fTemp7) + (iTemp8 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp3) ? 0 : iTemp8 & 16777215);
			float fTemp9 = 5.9604645e-08f * float(iRec5[0] >> 6);
			float fTemp10 = tanhf(fSlow11 * std::sin(6.2831855f * (fTemp9 - std::floor(fTemp9)))) - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow14 * fTemp10;
			float fRec4 = fRec3[1] + fSlow13 * fTemp10;
			output0[i0] = FAUSTFLOAT(fSlow15 * fRec4 * fRec2[0] * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) - fConst1 * float(iRec0[0])));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec7[1] = fRec7[0];
			fVec2[1] = fVec2[0];
			fRec8[1] = fRec8[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFhs_glide808()    { return new Fhs_glide808(); }

class Fhs_choirstabSIG0 {
  private:
	int iVec2[2];
	int iRec5[2];
  public:
	int getNumInputsFhs_choirstabSIG0() {
		return 0;
	}
	int getNumOutputsFhs_choirstabSIG0() {
		return 1;
	}
	void instanceInitFhs_choirstabSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec5[l5] = 0;
		}
	}
	void fillFhs_choirstabSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec5[0] = (iVec2[1] + iRec5[1]) % 65536;
			table[i1] = std::cos(9.58738e-05f * float(iRec5[0]));
			iVec2[1] = iVec2[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fhs_choirstabSIG0* newFhs_choirstabSIG0() { return (Fhs_choirstabSIG0*)new Fhs_choirstabSIG0(); }
static void deleteFhs_choirstabSIG0(Fhs_choirstabSIG0* dsp) { delete dsp; }
class Fhs_choirstabSIG1 {
  private:
	int iVec3[2];
	int iRec8[2];
  public:
	int getNumInputsFhs_choirstabSIG1() {
		return 0;
	}
	int getNumOutputsFhs_choirstabSIG1() {
		return 1;
	}
	void instanceInitFhs_choirstabSIG1(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec3[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec8[l9] = 0;
		}
	}
	void fillFhs_choirstabSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec3[0] = 1;
			iRec8[0] = (iVec3[1] + iRec8[1]) % 65536;
			table[i2] = std::sin(9.58738e-05f * float(iRec8[0]));
			iVec3[1] = iVec3[0];
			iRec8[1] = iRec8[0];
		}
	}
};
static Fhs_choirstabSIG1* newFhs_choirstabSIG1() { return (Fhs_choirstabSIG1*)new Fhs_choirstabSIG1(); }
static void deleteFhs_choirstabSIG1(Fhs_choirstabSIG1* dsp) { delete dsp; }
static float ftbl0Fhs_choirstabSIG0[65536];
static float ftbl1Fhs_choirstabSIG1[65536];
class Fhs_choirstab : public dsp {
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
	FAUSTFLOAT fHslider3;
	float fConst4;
	int iConst8;
	int iConst9;
	int iRec6[2];
	int iRec7[2];
	float fConst10;
	int iConst14;
	int iConst15;
	int iRec12[2];
	int iRec13[2];
	int iRec9[2];
	int iRec10[2];
	int iConst19;
	int iConst20;
	int iRec17[2];
	int iRec18[2];
	int iRec14[2];
	int iRec15[2];
	int iConst24;
	int iConst25;
	int iRec22[2];
	int iRec23[2];
	int iRec19[2];
	int iRec20[2];
	int iConst29;
	int iConst30;
	int iRec27[2];
	int iRec28[2];
	int iRec24[2];
	int iRec25[2];
	int iRec29[2];
	int iRec30[2];
	float fRec2[2];
	float fRec3[2];
	float fConst31;
	float fRec32[2];
	float fRec33[2];
	float fConst32;
	float fRec35[2];
	float fRec36[2];
	FAUSTFLOAT fHslider4;
 public:
	Fhs_choirstab() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fhs_choirstabSIG0* sig0 = newFhs_choirstabSIG0();
		sig0->instanceInitFhs_choirstabSIG0(sample_rate);
		sig0->fillFhs_choirstabSIG0(65536, ftbl0Fhs_choirstabSIG0);
		Fhs_choirstabSIG1* sig1 = newFhs_choirstabSIG1();
		sig1->instanceInitFhs_choirstabSIG1(sample_rate);
		sig1->fillFhs_choirstabSIG1(65536, ftbl1Fhs_choirstabSIG1);
		deleteFhs_choirstabSIG0(sig0);
		deleteFhs_choirstabSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.08f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.02f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 8168.141f / fConst0;
		float fConst5 = 5.58f / fConst0;
		float fConst6 = 1.0737418e+09f * (fConst5 - std::rint(fConst5));
		float fConst7 = std::floor(fConst6);
		iConst8 = int(16777216.0f * (fConst6 - fConst7));
		iConst9 = int(fConst7);
		fConst10 = 1.0f / fConst0;
		float fConst11 = 5.21f / fConst0;
		float fConst12 = 1.0737418e+09f * (fConst11 - std::rint(fConst11));
		float fConst13 = std::floor(fConst12);
		iConst14 = int(16777216.0f * (fConst12 - fConst13));
		iConst15 = int(fConst13);
		float fConst16 = 4.84f / fConst0;
		float fConst17 = 1.0737418e+09f * (fConst16 - std::rint(fConst16));
		float fConst18 = std::floor(fConst17);
		iConst19 = int(16777216.0f * (fConst17 - fConst18));
		iConst20 = int(fConst18);
		float fConst21 = 4.47f / fConst0;
		float fConst22 = 1.0737418e+09f * (fConst21 - std::rint(fConst21));
		float fConst23 = std::floor(fConst22);
		iConst24 = int(16777216.0f * (fConst22 - fConst23));
		iConst25 = int(fConst23);
		float fConst26 = 4.1f / fConst0;
		float fConst27 = 1.0737418e+09f * (fConst26 - std::rint(fConst26));
		float fConst28 = std::floor(fConst27);
		iConst29 = int(16777216.0f * (fConst27 - fConst28));
		iConst30 = int(fConst28);
		fConst31 = 3392.9202f / fConst0;
		fConst32 = 2042.0353f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.7f);
		fHslider1 = FAUSTFLOAT(0.3f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.4f);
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
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec12[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec13[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec9[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec10[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec17[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec18[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec14[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec15[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec22[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec23[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec19[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec20[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec27[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			iRec28[l23] = 0;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			iRec24[l24] = 0;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec25[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec29[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			iRec30[l27] = 0;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec2[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec3[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec32[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec33[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec35[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec36[l33] = 0.0f;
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
	virtual Fhs_choirstab* clone() {
		return new Fhs_choirstab();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider0, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00395f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Hold", &fHslider1, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Chipmunk", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow3 = float(fHslider1);
		float fSlow4 = (1.0f - fSlow3) / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::pow(0.003030303f * fSlow5, float(fHslider3));
		float fSlow7 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * fSlow6, 1.5676547f)));
		float fSlow8 = -0.11111111f - fSlow7;
		float fSlow9 = fSlow7 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow7 * (fSlow7 + 0.11111111f) + 1.0f));
		float fSlow10 = std::tan(std::max<float>(0.0f, std::min<float>(fConst31 * fSlow6, 1.5676547f)));
		float fSlow11 = -0.125f - fSlow10;
		float fSlow12 = fSlow10 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow10 * (fSlow10 + 0.125f) + 1.0f));
		float fSlow13 = std::tan(std::max<float>(0.0f, std::min<float>(fConst32 * fSlow6, 1.5676547f)));
		float fSlow14 = -0.16666667f - fSlow13;
		float fSlow15 = fSlow13 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow13 * (fSlow13 + 0.16666667f) + 1.0f));
		float fSlow16 = 0.01171875f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iConst8 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iConst9 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535));
			float fTemp3 = std::fabs(fSlow5 * (0.004f * (0.46851668f * ftbl1Fhs_choirstabSIG1[iTemp2] - 0.8834547f * ftbl0Fhs_choirstabSIG0[iTemp2]) + 1.0f));
			float fTemp4 = fConst10 * fTemp3;
			int iTemp5 = iConst14 + iRec13[1];
			iRec12[0] = ((iTemp0) ? 0 : (iConst15 + iRec12[1] + (iTemp5 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp0) ? 0 : iTemp5 & 16777215);
			int iTemp6 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec12[0] >> 6)), 65535));
			float fTemp7 = std::fabs(fSlow5 * (1.0f - 0.004f * (0.7259323f * ftbl1Fhs_choirstabSIG1[iTemp6] + 0.68776613f * ftbl0Fhs_choirstabSIG0[iTemp6])));
			float fTemp8 = fConst10 * fTemp7;
			float fTemp9 = 1.0737418e+09f * (fTemp8 - std::floor(fTemp8));
			float fTemp10 = std::floor(fTemp9);
			int iTemp11 = iRec10[1] + int(16777216.0f * (fTemp9 - fTemp10));
			int iTemp12 = iRec9[1] + int(fTemp10) + (iTemp11 >> 24);
			iRec9[0] = iTemp12 & 1073741823;
			iRec10[0] = iTemp11 & 16777215;
			int iRec11 = iTemp12;
			float fTemp13 = float(iRec11 & 1073741823);
			int iTemp14 = iConst19 + iRec18[1];
			iRec17[0] = ((iTemp0) ? 0 : (iConst20 + iRec17[1] + (iTemp14 >> 24)) & 1073741823);
			iRec18[0] = ((iTemp0) ? 0 : iTemp14 & 16777215);
			int iTemp15 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec17[0] >> 6)), 65535));
			float fTemp16 = std::fabs(fSlow5 * (0.004f * (0.5155014f * ftbl0Fhs_choirstabSIG0[iTemp15] - 0.8568888f * ftbl1Fhs_choirstabSIG1[iTemp15]) + 1.0f));
			float fTemp17 = fConst10 * fTemp16;
			float fTemp18 = 1.0737418e+09f * (fTemp17 - std::floor(fTemp17));
			float fTemp19 = std::floor(fTemp18);
			int iTemp20 = iRec15[1] + int(16777216.0f * (fTemp18 - fTemp19));
			int iTemp21 = iRec14[1] + int(fTemp19) + (iTemp20 >> 24);
			iRec14[0] = iTemp21 & 1073741823;
			iRec15[0] = iTemp20 & 16777215;
			int iRec16 = iTemp21;
			float fTemp22 = float(iRec16 & 1073741823);
			int iTemp23 = iConst24 + iRec23[1];
			iRec22[0] = ((iTemp0) ? 0 : (iConst25 + iRec22[1] + (iTemp23 >> 24)) & 1073741823);
			iRec23[0] = ((iTemp0) ? 0 : iTemp23 & 16777215);
			int iTemp24 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec22[0] >> 6)), 65535));
			float fTemp25 = std::fabs(fSlow5 * (0.004f * (0.26749882f * ftbl1Fhs_choirstabSIG1[iTemp24] + 0.9635582f * ftbl0Fhs_choirstabSIG0[iTemp24]) + 1.0f));
			float fTemp26 = fConst10 * fTemp25;
			float fTemp27 = 1.0737418e+09f * (fTemp26 - std::floor(fTemp26));
			float fTemp28 = std::floor(fTemp27);
			int iTemp29 = iRec20[1] + int(16777216.0f * (fTemp27 - fTemp28));
			int iTemp30 = iRec19[1] + int(fTemp28) + (iTemp29 >> 24);
			iRec19[0] = iTemp30 & 1073741823;
			iRec20[0] = iTemp29 & 16777215;
			int iRec21 = iTemp30;
			float fTemp31 = float(iRec21 & 1073741823);
			int iTemp32 = iConst29 + iRec28[1];
			iRec27[0] = ((iTemp0) ? 0 : (iConst30 + iRec27[1] + (iTemp32 >> 24)) & 1073741823);
			iRec28[0] = ((iTemp0) ? 0 : iTemp32 & 16777215);
			float fTemp33 = std::fabs(fSlow5 * (0.004f * ftbl1Fhs_choirstabSIG1[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec27[0] >> 6)), 65535))] + 1.0f));
			float fTemp34 = fConst10 * fTemp33;
			float fTemp35 = 1.0737418e+09f * (fTemp34 - std::floor(fTemp34));
			float fTemp36 = std::floor(fTemp35);
			int iTemp37 = iRec25[1] + int(16777216.0f * (fTemp35 - fTemp36));
			int iTemp38 = iRec24[1] + int(fTemp36) + (iTemp37 >> 24);
			iRec24[0] = iTemp38 & 1073741823;
			iRec25[0] = iTemp37 & 16777215;
			int iRec26 = iTemp38;
			float fTemp39 = float(iRec26 & 1073741823);
			float fTemp40 = 1.0737418e+09f * (fTemp4 - std::floor(fTemp4));
			float fTemp41 = std::floor(fTemp40);
			int iTemp42 = iRec30[1] + int(16777216.0f * (fTemp40 - fTemp41));
			int iTemp43 = iRec29[1] + int(fTemp41) + (iTemp42 >> 24);
			iRec29[0] = iTemp43 & 1073741823;
			iRec30[0] = iTemp42 & 16777215;
			int iRec31 = iTemp43;
			float fTemp44 = float(iRec31 & 1073741823);
			float fTemp45 = 0.3f * (2.0f * ((iRec31 > 1073741823) ? 9.313226e-10f * fTemp44 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp3)) + 1.0f : 9.313226e-10f * fTemp44) + (-1.0f - (fConst10 * (fTemp7 + fTemp33 + fTemp25 + fTemp16) + 2.0f * (1.0f - (((iRec26 > 1073741823) ? 9.313226e-10f * fTemp39 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp33)) + 1.0f : 9.313226e-10f * fTemp39) + ((iRec21 > 1073741823) ? 9.313226e-10f * fTemp31 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp25)) + 1.0f : 9.313226e-10f * fTemp31)) + (1.0f - (((iRec16 > 1073741823) ? 9.313226e-10f * fTemp22 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp16)) + 1.0f : 9.313226e-10f * fTemp22) + ((iRec11 > 1073741823) ? 9.313226e-10f * fTemp13 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp7)) + 1.0f : 9.313226e-10f * fTemp13)))) + fTemp4)));
			float fTemp46 = fRec2[1] + fSlow9 * (fTemp45 + fSlow8 * fRec2[1] - fRec3[1]);
			fRec2[0] = 2.0f * fTemp46 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fSlow7 * fTemp46) - fRec3[1];
			float fRec4 = 0.3f * fTemp46;
			float fTemp47 = fRec32[1] + fSlow12 * (fTemp45 + fSlow11 * fRec32[1] - fRec33[1]);
			fRec32[0] = 2.0f * fTemp47 - fRec32[1];
			fRec33[0] = 2.0f * (fRec33[1] + fSlow10 * fTemp47) - fRec33[1];
			float fRec34 = 0.6f * fTemp47;
			float fTemp48 = fRec35[1] + fSlow15 * (fTemp45 + fSlow14 * fRec35[1] - fRec36[1]);
			fRec35[0] = 2.0f * fTemp48 - fRec35[1];
			fRec36[0] = 2.0f * (fRec36[1] + fSlow13 * fTemp48) - fRec36[1];
			float fRec37 = fTemp48;
			output0[i0] = FAUSTFLOAT(fSlow16 * std::floor(256.0f * (fRec37 + fRec34 + fRec4) + 0.5f) * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fSlow4 * (fConst2 - fRec1[0]) + 1.0f, fSlow3)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			iRec17[1] = iRec17[0];
			iRec18[1] = iRec18[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			iRec22[1] = iRec22[0];
			iRec23[1] = iRec23[0];
			iRec19[1] = iRec19[0];
			iRec20[1] = iRec20[0];
			iRec27[1] = iRec27[0];
			iRec28[1] = iRec28[0];
			iRec24[1] = iRec24[0];
			iRec25[1] = iRec25[0];
			iRec29[1] = iRec29[0];
			iRec30[1] = iRec30[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
		}
	}
};
dsp* makeFhs_choirstab()    { return new Fhs_choirstab(); }

class Fhs_fluteloopSIG0 {
  private:
	int iVec2[2];
	int iRec11[2];
  public:
	int getNumInputsFhs_fluteloopSIG0() {
		return 0;
	}
	int getNumOutputsFhs_fluteloopSIG0() {
		return 1;
	}
	void instanceInitFhs_fluteloopSIG0(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec2[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec11[l9] = 0;
		}
	}
	void fillFhs_fluteloopSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec11[0] = (iVec2[1] + iRec11[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec11[0]));
			iVec2[1] = iVec2[0];
			iRec11[1] = iRec11[0];
		}
	}
};
static Fhs_fluteloopSIG0* newFhs_fluteloopSIG0() { return (Fhs_fluteloopSIG0*)new Fhs_fluteloopSIG0(); }
static void deleteFhs_fluteloopSIG0(Fhs_fluteloopSIG0* dsp) { delete dsp; }
static float ftbl0Fhs_fluteloopSIG0[65536];
class Fhs_fluteloop : public dsp {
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
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	int iRec7[2];
	float fRec4[2];
	float fRec5[2];
	FAUSTFLOAT fHslider2;
	float fConst4;
	float fRec10[2];
	FAUSTFLOAT fHslider3;
	float fConst5;
	float fConst6;
	int iConst10;
	int iConst11;
	int iRec12[2];
	int iRec13[2];
	float fConst12;
	int iRec8[2];
	int iRec9[2];
	float fConst13;
	int iRec14[2];
	int iRec15[2];
	FAUSTFLOAT fHslider4;
	float fRec2[2];
	FAUSTFLOAT fHslider5;
 public:
	Fhs_fluteloop() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fhs_fluteloopSIG0* sig0 = newFhs_fluteloopSIG0();
		sig0->instanceInitFhs_fluteloopSIG0(sample_rate);
		sig0->fillFhs_fluteloopSIG0(65536, ftbl0Fhs_fluteloopSIG0);
		deleteFhs_fluteloopSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.12f * fConst0);
		fConst2 = 0.15f / std::max<float>(1.0f, 0.15f * fConst0);
		fConst3 = 3.1415927f / fConst0;
		fConst4 = std::exp(-(2e+01f / fConst0));
		fConst5 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst6 = 1.0f / std::max<float>(1.0f, 0.3f * fConst0);
		float fConst7 = 5.3f / fConst0;
		float fConst8 = 1.0737418e+09f * (fConst7 - std::rint(fConst7));
		float fConst9 = std::floor(fConst8);
		iConst10 = int(16777216.0f * (fConst8 - fConst9));
		iConst11 = int(fConst9);
		fConst12 = 2.0f / fConst0;
		fConst13 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.05f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fHslider3 = FAUSTFLOAT(0.04f);
		fHslider4 = FAUSTFLOAT(4e+03f);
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
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec10[l7] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec12[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec13[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec8[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec9[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec14[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec15[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec2[l16] = 0.0f;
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
	virtual Fhs_fluteloop* clone() {
		return new Fhs_fluteloop();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Breath", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tape", &fHslider4, FAUSTFLOAT(4e+03f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(1e+04f), FAUSTFLOAT(9.1f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider0, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.005f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.000495f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Scoop", &fHslider3, FAUSTFLOAT(0.04f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.15f), FAUSTFLOAT(0.00015f));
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
		float fSlow3 = std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = 1.0f / fSlow3;
		float fSlow5 = float(fHslider1);
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow5, 1.5676547f)));
		float fSlow7 = -0.11111111f - fSlow6;
		float fSlow8 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * (fSlow6 + 0.11111111f) + 1.0f));
		float fSlow9 = float(fHslider2);
		float fSlow10 = float(fHslider3);
		float fSlow11 = fConst12 * fSlow5;
		float fSlow12 = fConst13 * fSlow5;
		float fSlow13 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * float(fHslider4), 1.5676547f)));
		float fSlow14 = fSlow13 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow13 + 1.0f));
		float fSlow15 = 2.0f * fSlow14;
		float fSlow16 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = float(iRec0[0]);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			iRec7[0] = 1103515245 * iRec7[1] + 12345;
			float fTemp1 = fRec4[1] + fSlow8 * (4.656613e-10f * float(iRec7[0]) + fSlow7 * fRec4[1] - fRec5[1]);
			fRec4[0] = 2.0f * fTemp1 - fRec4[1];
			fRec5[0] = 2.0f * (fRec5[1] + fSlow6 * fTemp1) - fRec5[1];
			float fRec6 = fTemp1;
			int iTemp2 = 1 - iVec0[1];
			float fTemp3 = fSlow0 - fVec1[1];
			float fTemp4 = fTemp3 * float(fTemp3 > 0.0f);
			float fTemp5 = ((fTemp4 > fRec10[1]) ? 0.0f : fConst4);
			fRec10[0] = fTemp4 * (1.0f - fTemp5) + fRec10[1] * fTemp5;
			int iTemp6 = iConst10 + iRec13[1];
			iRec12[0] = ((iTemp2) ? 0 : (iConst11 + iRec12[1] + (iTemp6 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp2) ? 0 : iTemp6 & 16777215);
			float fTemp7 = 0.006f * ftbl0Fhs_fluteloopSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec12[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fConst6 * fRec1[0], 1.0f) - fConst5 * fTemp0) + (1.0f - fSlow10 * fRec10[0]);
			float fTemp8 = fSlow11 * fTemp7;
			float fTemp9 = 1.0737418e+09f * (fTemp8 - std::rint(fTemp8));
			float fTemp10 = std::floor(fTemp9);
			int iTemp11 = iRec9[1] + int(16777216.0f * (fTemp9 - fTemp10));
			iRec8[0] = ((iTemp2) ? 0 : (iRec8[1] + int(fTemp10) + (iTemp11 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp2) ? 0 : iTemp11 & 16777215);
			float fTemp12 = 5.9604645e-08f * float(iRec8[0] >> 6);
			float fTemp13 = fSlow12 * fTemp7;
			float fTemp14 = 1.0737418e+09f * (fTemp13 - std::rint(fTemp13));
			float fTemp15 = std::floor(fTemp14);
			int iTemp16 = iRec15[1] + int(16777216.0f * (fTemp14 - fTemp15));
			iRec14[0] = ((iTemp2) ? 0 : (iRec14[1] + int(fTemp15) + (iTemp16 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp2) ? 0 : iTemp16 & 16777215);
			float fTemp17 = 5.9604645e-08f * float(iRec14[0] >> 6);
			float fTemp18 = 0.6f * (std::sin(6.2831855f * (fTemp17 - std::floor(fTemp17))) + 0.2f * std::sin(6.2831855f * (fTemp12 - std::floor(fTemp12)))) + fSlow9 * fRec6 - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow15 * fTemp18;
			float fRec3 = fRec2[1] + fSlow14 * fTemp18;
			output0[i0] = FAUSTFLOAT(fSlow16 * fRec3 * std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], std::max<float>(fConst2 * (fSlow3 - fRec1[0]) + 1.0f, 0.85f)) * (1.0f - fConst1 * fTemp0)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec7[1] = iRec7[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec10[1] = fRec10[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFhs_fluteloop()    { return new Fhs_fluteloop(); }
