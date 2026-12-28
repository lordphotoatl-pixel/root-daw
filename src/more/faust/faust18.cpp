// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

/* link with : "" */
static float Fa_plex_faustpower2_f(float value) {
	return value * value;
}
static float Fa_plex_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_plex : public dsp {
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
	Fa_plex() {}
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
		fConst31 = tanhf(0.25f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(408.40704f / fConst0, 1.5676547f)));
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
		fHslider2 = FAUSTFLOAT(24.0f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(4.0f);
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
	virtual Fa_plex* clone() {
		return new Fa_plex();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Power", &fHslider4, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0095f));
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
		float fSlow1 = 1.9965e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.71215e-09f * fSlow0 - 4.280375e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -7.10875e-12f) + fSlow1 + 4.99125e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 3.09375e-07f * fSlow2;
		float fSlow7 = fSlow2 * (1.2375e-05f * fSlow0 + -2.1175e-08f - fSlow6) + 1.9448e-05f * fSlow0 + 6.677e-07f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.0225f * fSlow0;
		float fSlow13 = 0.00055f * fSlow2;
		float fSlow14 = float(fHslider3);
		float fSlow15 = 0.000125f * fSlow14 + fSlow13 + fSlow12 + 0.0005625f;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow17 = fSlow7 * fSlow4 * fSlow5;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = 1.815e-07f * fSlow14 + fSlow2 * (3.78125e-07f - fSlow6) + fSlow0 * (1.2375e-05f * fSlow2 + 3.476e-06f) + 8.69e-08f;
		float fSlow20 = fSlow2 * (fSlow3 + 4.280375e-11f) + fSlow14 * (fSlow1 + 4.99125e-11f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow16 * (fSlow19 + fConst29 * fSlow18 * fSlow15);
		float fSlow21 = fSlow13 + fSlow12 + 0.0021395f;
		float fSlow22 = Fa_plex_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow17 * fSlow22 * (fSlow21 + fConst29 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst29 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst29 * fSlow7 * Fa_plex_faustpower2_f(fSlow4) * fSlow5 * Fa_plex_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = 8.0f * float(fHslider4);
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.625f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec35[1];
			fRec35[0] = fRec35[1] + fConst34 * fTemp0;
			float fRec36 = fConst33 * fTemp0;
			float fTemp1 = tanhf(fSlow11 * fRec36 + 0.25f) - fRec33[1] - fConst31;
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
dsp* makeFa_plex()    { return new Fa_plex(); }

/* link with : "" */
static float Fa_jcm8_faustpower2_f(float value) {
	return value * value;
}
static float Fa_jcm8_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_jcm8 : public dsp {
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
	float fRec2[64];
	int iConst73;
	float fConst75;
	int iConst76;
	float fConst77;
	FAUSTFLOAT fHslider6;
 public:
	Fa_jcm8() {}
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
		float fConst19 = std::max<float>(0.001f, std::min<float>(1.5e+02f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 753.98224f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = tanhf(0.08f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(-0.35f);
		fConst31 = tanhf(0.2f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(534.07074f / fConst0, 1.5676547f)));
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
		fConst59 = 1194.9813f / fConst20;
		fConst60 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst61 = fConst17 * fConst60;
		fConst62 = 3015.929f / fConst13;
		fConst63 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst64 = fConst10 * fConst63;
		fConst65 = 27007.295f / fConst6;
		fConst66 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst67 = 2.0f * fConst66;
		fConst68 = 2.0f * fConst1;
		fConst69 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst70 = 2.0f * fConst69;
		float fConst71 = std::max<float>(0.0f, 0.00027f * fConst0);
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
		fHslider2 = FAUSTFLOAT(26.0f);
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
		for (int l25 = 0; l25 < 64; l25 = l25 + 1) {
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
	virtual Fa_jcm8* clone() {
		return new Fa_jcm8();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(26.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(52.0f), FAUSTFLOAT(0.052f));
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
		float fSlow1 = 1.6515048e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.2661536e-09f * fSlow0 - 2.7855381e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -8.477725e-12f) + fSlow1 + 3.6333107e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 2.3926057e-07f * fSlow2;
		float fSlow7 = fSlow2 * (1.087548e-05f * fSlow0 + -6.207784e-08f - fSlow6) + 1.892924e-05f * fSlow0 + 5.6658007e-07f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.02247f * fSlow0;
		float fSlow13 = 0.000484f * fSlow2;
		float fSlow14 = float(fHslider3);
		float fSlow15 = 0.0001034f * fSlow14 + fSlow13 + fSlow12 + 0.00049434f;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow17 = fSlow7 * fSlow4 * fSlow5;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = 1.501368e-07f * fSlow14 + fSlow2 * (2.8930617e-07f - fSlow6) + fSlow0 * (1.087548e-05f * fSlow2 + 2.95724e-06f) + 6.505928e-08f;
		float fSlow20 = fSlow2 * (fSlow3 + 2.7855381e-11f) + fSlow14 * (fSlow1 + 3.6333107e-11f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow16 * (fSlow19 + fConst29 * fSlow18 * fSlow15);
		float fSlow21 = fSlow13 + fSlow12 + 0.00204974f;
		float fSlow22 = Fa_jcm8_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow17 * fSlow22 * (fSlow21 + fConst29 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst29 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst29 * fSlow7 * Fa_jcm8_faustpower2_f(fSlow4) * fSlow5 * Fa_jcm8_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = 8.0f * float(fHslider4);
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.6896552f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec35[1];
			fRec35[0] = fRec35[1] + fConst34 * fTemp0;
			float fRec36 = fConst33 * fTemp0;
			float fTemp1 = tanhf(fSlow11 * fRec36 + 0.2f) - fRec33[1] - fConst31;
			fRec33[0] = fRec33[1] + fConst37 * fTemp1;
			float fRec34 = fConst36 * fTemp1;
			float fTemp2 = fRec34 - fRec31[1];
			fRec31[0] = fRec31[1] + fConst40 * fTemp2;
			float fRec32 = fRec31[1] + fConst39 * fTemp2;
			float fTemp3 = tanhf(3.0f * fRec32 + -0.35f) - fRec29[1] - fConst30;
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
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp28;
			float fTemp29 = fSlow31 * (fRec2[IOTA0 & 63] + 0.45f * (fConst77 * fRec2[(IOTA0 - iConst76) & 63] + fConst75 * fRec2[(IOTA0 - iConst73) & 63]));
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
dsp* makeFa_jcm8()    { return new Fa_jcm8(); }

/* link with : "" */
static float Fa_twothou_faustpower2_f(float value) {
	return value * value;
}
static float Fa_twothou_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_twothou : public dsp {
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
	float fRec2[64];
	int iConst73;
	float fConst75;
	int iConst76;
	float fConst77;
	FAUSTFLOAT fHslider6;
 public:
	Fa_twothou() {}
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
		float fConst19 = std::max<float>(0.001f, std::min<float>(1.5e+02f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 753.98224f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = tanhf(0.08f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(-0.2f);
		fConst31 = tanhf(0.25f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(596.9026f / fConst0, 1.5676547f)));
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
		fConst59 = 1194.9813f / fConst20;
		fConst60 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst61 = fConst17 * fConst60;
		fConst62 = 3015.929f / fConst13;
		fConst63 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst64 = fConst10 * fConst63;
		fConst65 = 27007.295f / fConst6;
		fConst66 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst67 = 2.0f * fConst66;
		fConst68 = 2.0f * fConst1;
		fConst69 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst70 = 2.0f * fConst69;
		float fConst71 = std::max<float>(0.0f, 0.00027f * fConst0);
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
		fHslider2 = FAUSTFLOAT(28.0f);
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
		for (int l25 = 0; l25 < 64; l25 = l25 + 1) {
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
	virtual Fa_twothou* clone() {
		return new Fa_twothou();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(28.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(54.0f), FAUSTFLOAT(0.054f));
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
		float fSlow1 = 3.388e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.8513e-09f * fSlow0 - 4.62825e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -3.84175e-11f) + fSlow1 + 8.47e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 3.09375e-07f * fSlow2;
		float fSlow7 = fSlow2 * (1.2375e-05f * fSlow0 + -2.99475e-07f - fSlow6) + 3.1086e-05f * fSlow0 + 1.08515e-06f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.0225f * fSlow0;
		float fSlow13 = 0.00055f * fSlow2;
		float fSlow14 = float(fHslider3);
		float fSlow15 = 0.000125f * fSlow14 + fSlow13 + fSlow12 + 0.0005625f;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow17 = fSlow7 * fSlow4 * fSlow5;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = 3.08e-07f * fSlow14 + fSlow2 * (3.78125e-07f - fSlow6) + fSlow0 * (1.2375e-05f * fSlow2 + 3.982e-06f) + 9.955e-08f;
		float fSlow20 = fSlow2 * (fSlow3 + 4.62825e-11f) + fSlow14 * (fSlow1 + 8.47e-11f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow16 * (fSlow19 + fConst29 * fSlow18 * fSlow15);
		float fSlow21 = fSlow13 + fSlow12 + 0.0031515f;
		float fSlow22 = Fa_twothou_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow17 * fSlow22 * (fSlow21 + fConst29 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst29 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst29 * fSlow7 * Fa_twothou_faustpower2_f(fSlow4) * fSlow5 * Fa_twothou_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = 8.0f * float(fHslider4);
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.6896552f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec35[1];
			fRec35[0] = fRec35[1] + fConst34 * fTemp0;
			float fRec36 = fConst33 * fTemp0;
			float fTemp1 = tanhf(fSlow11 * fRec36 + 0.25f) - fRec33[1] - fConst31;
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
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp28;
			float fTemp29 = fSlow31 * (fRec2[IOTA0 & 63] + 0.45f * (fConst77 * fRec2[(IOTA0 - iConst76) & 63] + fConst75 * fRec2[(IOTA0 - iConst73) & 63]));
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
dsp* makeFa_twothou()    { return new Fa_twothou(); }

/* link with : "" */
static float Fa_m2199_faustpower2_f(float value) {
	return value * value;
}
static float Fa_m2199_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_m2199 : public dsp {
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
	FAUSTFLOAT fHslider6;
 public:
	Fa_m2199() {}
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
		float fConst19 = std::max<float>(0.001f, std::min<float>(162.5f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 816.8141f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(306.3053f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = tanhf(0.08f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(-0.2f);
		fConst31 = tanhf(0.25f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(502.65482f / fConst0, 1.5676547f)));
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
		fConst59 = 1153.7805f / fConst20;
		fConst60 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst61 = fConst17 * fConst60;
		fConst62 = 2827.4333f / fConst13;
		fConst63 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst64 = fConst10 * fConst63;
		fConst65 = 20111.867f / fConst6;
		fConst66 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst67 = 2.0f * fConst66;
		fConst68 = 2.0f * fConst1;
		fConst69 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst70 = 2.0f * fConst69;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(22.0f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(2.0f);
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
	virtual Fa_m2199* clone() {
		return new Fa_m2199();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(22.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Power", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0095f));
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
		float fSlow1 = 1.932875e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.0561781e-09f * fSlow0 - 1.0561781e-10f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -8.766969e-11f) + fSlow1 + 1.932875e-10f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 1.3879687e-06f * fSlow2;
		float fSlow7 = fSlow2 * (1.3879688e-05f * fSlow0 + -1.6311938e-06f - fSlow6) + 3.1989373e-05f * fSlow0 + 3.5279375e-06f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.0118125f * fSlow0;
		float fSlow13 = 0.001175f * fSlow2;
		float fSlow14 = float(fHslider3);
		float fSlow15 = 6.25e-05f * fSlow14 + fSlow13 + fSlow12 + 0.00118125f;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow17 = fSlow7 * fSlow4 * fSlow5;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = 3.29e-07f * fSlow14 + fSlow2 * (1.4614062e-06f - fSlow6) + fSlow0 * (1.3879688e-05f * fSlow2 + 1.063375e-06f) + 1.063375e-07f;
		float fSlow20 = fSlow2 * (fSlow3 + 1.0561781e-10f) + fSlow14 * (fSlow1 + 1.932875e-10f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow16 * (fSlow19 + fConst29 * fSlow18 * fSlow15);
		float fSlow21 = fSlow13 + fSlow12 + 0.00650775f;
		float fSlow22 = Fa_m2199_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow17 * fSlow22 * (fSlow21 + fConst29 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst29 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst29 * fSlow7 * Fa_m2199_faustpower2_f(fSlow4) * fSlow5 * Fa_m2199_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = 8.0f * float(fHslider4);
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = std::pow(1e+01f, 0.05f * (float(fHslider6) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec35[1];
			fRec35[0] = fRec35[1] + fConst34 * fTemp0;
			float fRec36 = fConst33 * fTemp0;
			float fTemp1 = tanhf(fSlow11 * fRec36 + 0.25f) - fRec33[1] - fConst31;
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
			float fRec2 = fRec1[1] + fConst1 * fTemp28;
			float fTemp29 = fSlow31 * fRec2;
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
		}
	}
};
dsp* makeFa_m2199()    { return new Fa_m2199(); }

/* link with : "" */
static float Fa_eastern_faustpower2_f(float value) {
	return value * value;
}
static float Fa_eastern_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_eastern : public dsp {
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
	float fRec29[2];
	float fConst42;
	float fConst43;
	float fRec27[2];
	FAUSTFLOAT fHslider3;
	float fRec23[2];
	float fRec24[2];
	float fRec25[2];
	FAUSTFLOAT fHslider4;
	float fConst44;
	float fConst45;
	float fRec22[2];
	float fVec0[2];
	float fConst46;
	float fRec21[2];
	float fConst48;
	float fConst49;
	float fConst50;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fRec37[2];
	float fConst51;
	float fConst52;
	float fRec15[2];
	float fConst53;
	float fRec16[2];
	float fConst54;
	float fConst55;
	float fRec12[2];
	float fRec13[2];
	float fConst56;
	float fConst57;
	float fConst58;
	float fRec9[2];
	float fRec10[2];
	float fConst59;
	float fConst60;
	float fConst61;
	float fRec6[2];
	float fRec7[2];
	float fConst62;
	float fConst63;
	float fConst64;
	float fRec3[2];
	float fConst65;
	float fRec4[2];
	float fConst66;
	float fConst67;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[128];
	int iConst70;
	float fConst72;
	int iConst73;
	float fConst74;
	FAUSTFLOAT fHslider6;
 public:
	Fa_eastern() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(11309.733f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(2.1e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 7916.8135f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(378.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 2795.699f / fConst13;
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
		fConst28 = tanhf(0.08f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(-0.2f);
		fConst31 = tanhf(0.35f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(219.91148f / fConst0, 1.5676547f)));
		fConst33 = std::min<float>(3.4028235e+38f, 1.0f / (fConst32 + 1.0f));
		fConst34 = 2.0f * fConst32 * fConst33;
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(157.07964f / fConst0, 1.5676547f)));
		fConst36 = std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst35 * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(29845.13f / fConst0, 1.5676547f)));
		fConst39 = fConst38 * std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = 2.0f * fConst39;
		float fConst41 = std::tan(std::max<float>(0.0f, std::min<float>(26703.537f / fConst0, 1.5676547f)));
		fConst42 = fConst41 * std::min<float>(3.4028235e+38f, 1.0f / (fConst41 + 1.0f));
		fConst43 = 2.0f * fConst42;
		fConst44 = std::exp(-(7.142857f / fConst0));
		fConst45 = std::exp(-(2.5e+02f / fConst0));
		fConst46 = std::pow(0.995f, 4.41e+04f / fConst0);
		float fConst47 = std::tan(std::max<float>(0.0f, std::min<float>(9424.778f / fConst0, 1.5676547f)));
		fConst48 = std::min<float>(3.4028235e+38f, 1.0f / (fConst47 + 1.0f));
		fConst49 = fConst47 * fConst48;
		fConst50 = 2.0f * fConst49;
		fConst51 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst52 = 2.0f * fConst51;
		fConst53 = 2.0f * fConst26;
		fConst54 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst55 = fConst24 * fConst54;
		fConst56 = 1262.6118f / fConst20;
		fConst57 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst58 = fConst17 * fConst57;
		fConst59 = 1979.2034f / fConst13;
		fConst60 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst61 = fConst10 * fConst60;
		fConst62 = 11182.796f / fConst6;
		fConst63 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst64 = 2.0f * fConst63;
		fConst65 = 2.0f * fConst1;
		fConst66 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst67 = 2.0f * fConst66;
		float fConst68 = std::max<float>(0.0f, 0.0004f * fConst0);
		int iConst69 = int(std::min<float>(257.0f, fConst68));
		iConst70 = std::min<int>(257, std::max<int>(0, iConst69 + 1));
		float fConst71 = std::floor(fConst68);
		fConst72 = fConst68 - fConst71;
		iConst73 = std::min<int>(257, std::max<int>(0, iConst69));
		fConst74 = fConst71 + (1.0f - fConst68);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(24.0f);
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
	virtual Fa_eastern* clone() {
		return new Fa_eastern();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.05f));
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
		float fSlow1 = 5.34578e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.2443157e-09f * fSlow0 - 1.2443156e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -4.1014643e-11f) + fSlow1 + 5.34578e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 4.9434e-08f * fSlow2;
		float fSlow7 = fSlow2 * (4.9434e-06f * fSlow0 + -1.26346e-07f - fSlow6) + 2.888996e-05f * fSlow0 + 7.748796e-07f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.02247f * fSlow0;
		float fSlow13 = 0.00022f * fSlow2;
		float fSlow14 = float(fHslider3);
		float fSlow15 = 0.000235f * fSlow14 + fSlow13 + fSlow12 + 0.0002247f;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow17 = fSlow7 * fSlow4 * fSlow5;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = 4.8598e-07f * fSlow14 + fSlow2 * (1.01134e-07f - fSlow6) + fSlow0 * (4.9434e-06f * fSlow2 + 6.14196e-06f) + 6.14196e-08f;
		float fSlow20 = fSlow2 * (fSlow3 + 1.2443156e-11f) + fSlow14 * (fSlow1 + 5.34578e-11f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow16 * (fSlow19 + fConst29 * fSlow18 * fSlow15);
		float fSlow21 = fSlow13 + fSlow12 + 0.0025277f;
		float fSlow22 = Fa_eastern_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow17 * fSlow22 * (fSlow21 + fConst29 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst29 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst29 * fSlow7 * Fa_eastern_faustpower2_f(fSlow4) * fSlow5 * Fa_eastern_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = 8.0f * float(fHslider4);
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.625f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec35[1];
			fRec35[0] = fRec35[1] + fConst34 * fTemp0;
			float fRec36 = fConst33 * fTemp0;
			float fTemp1 = tanhf(fSlow11 * fRec36 + 0.35f) - fRec33[1] - fConst31;
			fRec33[0] = fRec33[1] + fConst37 * fTemp1;
			float fRec34 = fConst36 * fTemp1;
			float fTemp2 = fRec34 - fRec31[1];
			fRec31[0] = fRec31[1] + fConst40 * fTemp2;
			float fRec32 = fRec31[1] + fConst39 * fTemp2;
			float fTemp3 = tanhf(3.0f * fRec32 + -0.2f) - fRec29[1] - fConst30;
			fRec29[0] = fRec29[1] + fConst34 * fTemp3;
			float fRec30 = fConst33 * fTemp3;
			float fTemp4 = fRec30 - fRec27[1];
			fRec27[0] = fRec27[1] + fConst43 * fTemp4;
			float fRec28 = fRec27[1] + fConst42 * fTemp4;
			float fTemp5 = fRec23[1] + fSlow5 * (fSlow20 * fRec28 + fSlow10 * (fRec24[1] + fSlow9 * fRec25[1]));
			float fTemp6 = fSlow23 * fTemp5;
			float fTemp7 = fSlow9 * (fRec25[1] + fSlow27 * (fSlow15 * fRec28 - fSlow26 * fTemp5 - fSlow25 * fTemp5));
			fRec23[0] = 2.0f * (fRec23[1] + fSlow9 * (fTemp7 + fSlow24 * fRec28 + fRec24[1] - fTemp6)) - fRec23[1];
			fRec24[0] = 2.0f * (fRec24[1] + fTemp7) - fRec24[1];
			fRec25[0] = 2.0f * (fRec25[1] - fSlow28 * fTemp5) - fRec25[1];
			float fRec26 = fTemp6;
			float fTemp8 = std::fabs(fSlow29 * fRec26);
			float fTemp9 = ((fTemp8 > fRec22[1]) ? fConst45 : fConst44);
			fRec22[0] = fTemp8 * (1.0f - fTemp9) + fRec22[1] * fTemp9;
			float fTemp10 = tanhf(fSlow29 * (fRec26 / (0.8f * fRec22[0] + 1.0f)) + 0.08f);
			fVec0[0] = fTemp10 - fConst28;
			fRec21[0] = fConst46 * fRec21[1] + fTemp10 - fVec0[1] - fConst28;
			float fTemp11 = fRec21[0] - fRec19[1];
			fRec19[0] = fRec19[1] + fConst50 * fTemp11;
			float fRec20 = fConst48 * fTemp11;
			float fTemp12 = fRec21[0] - fRec37[1];
			fRec37[0] = fRec37[1] + fConst50 * fTemp12;
			float fRec38 = fRec37[1] + fConst49 * fTemp12;
			float fTemp13 = fRec38 + fSlow30 * fRec20;
			float fTemp14 = fTemp13 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst52 * fTemp14;
			float fTemp15 = fRec15[1] + fConst51 * fTemp14;
			fRec16[0] = fRec16[1] + fConst53 * fTemp15;
			float fRec17 = fTemp15;
			float fRec18 = fRec16[1] + fConst26 * fTemp15;
			float fTemp16 = fTemp13 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp17 = fRec12[1] + fConst55 * fTemp16;
			fRec12[0] = 2.0f * fTemp17 - fRec12[1];
			float fTemp18 = fRec13[1] + fConst24 * fTemp17;
			fRec13[0] = 2.0f * fTemp18 - fRec13[1];
			float fRec14 = fConst54 * fTemp16 + fConst25 * (fConst25 * fTemp18 + fConst56 * fTemp17);
			float fTemp19 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp20 = fRec9[1] + fConst58 * fTemp19;
			fRec9[0] = 2.0f * fTemp20 - fRec9[1];
			float fTemp21 = fRec10[1] + fConst17 * fTemp20;
			fRec10[0] = 2.0f * fTemp21 - fRec10[1];
			float fRec11 = fConst57 * fTemp19 + fConst18 * (fConst18 * fTemp21 + fConst59 * fTemp20);
			float fTemp22 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp23 = fRec6[1] + fConst61 * fTemp22;
			fRec6[0] = 2.0f * fTemp23 - fRec6[1];
			float fTemp24 = fRec7[1] + fConst10 * fTemp23;
			fRec7[0] = 2.0f * fTemp24 - fRec7[1];
			float fRec8 = fConst60 * fTemp22 + fConst11 * (fConst11 * fTemp24 + fConst62 * fTemp23);
			float fTemp25 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst64 * fTemp25;
			float fTemp26 = fRec3[1] + fConst63 * fTemp25;
			fRec4[0] = fRec4[1] + fConst65 * fTemp26;
			float fRec5 = fRec4[1] + fConst1 * fTemp26;
			float fTemp27 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst67 * fTemp27;
			float fTemp28 = fRec0[1] + fConst66 * fTemp27;
			fRec1[0] = fRec1[1] + fConst65 * fTemp28;
			fRec2[IOTA0 & 127] = fRec1[1] + fConst1 * fTemp28;
			float fTemp29 = fSlow31 * (fRec2[IOTA0 & 127] + 0.6f * (fConst74 * fRec2[(IOTA0 - iConst73) & 127] + fConst72 * fRec2[(IOTA0 - iConst70) & 127]));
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
dsp* makeFa_eastern()    { return new Fa_eastern(); }

/* link with : "" */
static float Fa_groove_faustpower2_f(float value) {
	return value * value;
}
static float Fa_groove_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_groove : public dsp {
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
	float fRec2[64];
	int iConst73;
	float fConst75;
	int iConst76;
	float fConst77;
	FAUSTFLOAT fHslider6;
 public:
	Fa_groove() {}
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
		float fConst19 = std::max<float>(0.001f, std::min<float>(112.5f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 565.4867f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(212.05751f / fConst0, 1.5676547f)));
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
		fConst59 = 798.7712f / fConst20;
		fConst60 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst61 = fConst17 * fConst60;
		fConst62 = 2733.1855f / fConst13;
		fConst63 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst64 = fConst10 * fConst63;
		fConst65 = 19441.47f / fConst6;
		fConst66 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst67 = 2.0f * fConst66;
		fConst68 = 2.0f * fConst1;
		fConst69 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst70 = 2.0f * fConst69;
		float fConst71 = std::max<float>(0.0f, 0.00021f * fConst0);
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
		fHslider2 = FAUSTFLOAT(2e+01f);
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
		for (int l25 = 0; l25 < 64; l25 = l25 + 1) {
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
	virtual Fa_groove* clone() {
		return new Fa_groove();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(46.0f), FAUSTFLOAT(0.046f));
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
		float fSlow1 = 3.4031007e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.4413133e-09f * fSlow0 - 3.1708892e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -4.3159327e-11f) + fSlow1 + 7.4868216e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 2.3926057e-07f * fSlow2;
		float fSlow7 = fSlow2 * (1.087548e-05f * fSlow0 + -4.3475785e-07f - fSlow6) + 3.659304e-05f * fSlow0 + 1.1144197e-06f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.02247f * fSlow0;
		float fSlow13 = 0.000484f * fSlow2;
		float fSlow14 = float(fHslider3);
		float fSlow15 = 0.0001034f * fSlow14 + fSlow13 + fSlow12 + 0.00049434f;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow17 = fSlow7 * fSlow4 * fSlow5;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = 3.093728e-07f * fSlow14 + fSlow2 * (2.8930617e-07f - fSlow6) + fSlow0 * (1.087548e-05f * fSlow2 + 3.68104e-06f) + 8.098288e-08f;
		float fSlow20 = fSlow2 * (fSlow3 + 3.1708892e-11f) + fSlow14 * (fSlow1 + 7.4868216e-11f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow16 * (fSlow19 + fConst29 * fSlow18 * fSlow15);
		float fSlow21 = fSlow13 + fSlow12 + 0.00358974f;
		float fSlow22 = Fa_groove_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow17 * fSlow22 * (fSlow21 + fConst29 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst29 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst29 * fSlow7 * Fa_groove_faustpower2_f(fSlow4) * fSlow5 * Fa_groove_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = 8.0f * float(fHslider4);
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.6666667f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -6.0f));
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
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp28;
			float fTemp29 = fSlow31 * (fRec2[IOTA0 & 63] + 0.5f * (fConst77 * fRec2[(IOTA0 - iConst76) & 63] + fConst75 * fRec2[(IOTA0 - iConst73) & 63]));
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
dsp* makeFa_groove()    { return new Fa_groove(); }

/* link with : "" */
static float Fa_gib_faustpower2_f(float value) {
	return value * value;
}
static float Fa_gib_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_gib : public dsp {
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
	FAUSTFLOAT fHslider6;
 public:
	Fa_gib() {}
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
		float fConst5 = std::max<float>(0.001f, std::min<float>(2.3e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 8670.796f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(414.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 3061.956f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		float fConst19 = std::max<float>(0.001f, std::min<float>(225.0f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 1130.9734f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(424.11502f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = tanhf(0.08f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(-0.2f);
		fConst31 = tanhf(0.4f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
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
		fConst59 = 2011.1866f / fConst20;
		fConst60 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst61 = fConst17 * fConst60;
		fConst62 = 2167.699f / fConst13;
		fConst63 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst64 = fConst10 * fConst63;
		fConst65 = 17300.512f / fConst6;
		fConst66 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst67 = 2.0f * fConst66;
		fConst68 = 2.0f * fConst1;
		fConst69 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst70 = 2.0f * fConst69;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(2e+01f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(3.0f);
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
	virtual Fa_gib* clone() {
		return new Fa_gib();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(46.0f), FAUSTFLOAT(0.046f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Power", &fHslider4, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0095f));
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
		float fSlow1 = 8.1e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 3.5814e-09f * fSlow0 - 3.366516e-10f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -4.247484e-10f) + fSlow1 + 7.614e-10f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 1.0607618e-05f * fSlow2;
		float fSlow7 = fSlow2 * (0.000112847f * fSlow0 + -1.9801382e-05f - fSlow6) + 0.00032604f * fSlow0 + 3.118776e-05f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.060025f * fSlow0;
		float fSlow13 = 0.00188f * fSlow2;
		float fSlow14 = float(fHslider3);
		float fSlow15 = 2.5e-05f * fSlow14 + fSlow13 + fSlow12 + 0.00564235f;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow17 = fSlow7 * fSlow4 * fSlow5;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = 5.4e-07f * fSlow14 + fSlow2 * (1.0654618e-05f - fSlow6) + fSlow0 * (0.000112847f * fSlow2 + 2.04e-06f) + 1.9176e-07f;
		float fSlow20 = fSlow2 * (fSlow3 + 3.366516e-10f) + fSlow14 * (fSlow1 + 7.614e-10f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow16 * (fSlow19 + fConst29 * fSlow18 * fSlow15);
		float fSlow21 = fSlow13 + fSlow12 + 0.02726735f;
		float fSlow22 = Fa_gib_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow17 * fSlow22 * (fSlow21 + fConst29 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst29 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst29 * fSlow7 * Fa_gib_faustpower2_f(fSlow4) * fSlow5 * Fa_gib_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = 8.0f * float(fHslider4);
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = std::pow(1e+01f, 0.05f * (float(fHslider6) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec35[1];
			fRec35[0] = fRec35[1] + fConst34 * fTemp0;
			float fRec36 = fConst33 * fTemp0;
			float fTemp1 = tanhf(fSlow11 * fRec36 + 0.4f) - fRec33[1] - fConst31;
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
			float fRec2 = fRec1[1] + fConst1 * fTemp28;
			float fTemp29 = fSlow31 * fRec2;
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
		}
	}
};
dsp* makeFa_gib()    { return new Fa_gib(); }

/* link with : "" */
static float Fa_crunchbox_faustpower2_f(float value) {
	return value * value;
}
static float Fa_crunchbox_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_crunchbox : public dsp {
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
	Fa_crunchbox() {}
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
		fConst31 = tanhf(0.25f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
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
		fHslider2 = FAUSTFLOAT(22.0f);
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
	virtual Fa_crunchbox* clone() {
		return new Fa_crunchbox();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(22.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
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
		float fSlow1 = 2.3521431e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 3.421299e-10f * fSlow0 - 1.555136e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -9.136424e-11f) + fSlow1 + 1.069156e-10f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 2.21934e-07f * fSlow2;
		float fSlow7 = fSlow2 * (4.882548e-06f * fSlow0 + -1.964318e-06f - fSlow6) + 4.9553415e-05f * fSlow0 + 2.707388e-06f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.0103884f * fSlow0;
		float fSlow13 = 0.00047f * fSlow2;
		float fSlow14 = float(fHslider3);
		float fSlow15 = 4.84e-05f * fSlow14 + fSlow13 + fSlow12 + 0.0004722f;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow17 = fSlow7 * fSlow4 * fSlow5;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = 4.5496e-07f * fSlow14 + fSlow2 * (2.44682e-07f - fSlow6) + fSlow0 * (4.882548e-06f * fSlow2 + 9.55416e-07f) + 4.3428e-08f;
		float fSlow20 = fSlow2 * (fSlow3 + 1.555136e-11f) + fSlow14 * (fSlow1 + 1.069156e-10f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow16 * (fSlow19 + fConst29 * fSlow18 * fSlow15);
		float fSlow21 = fSlow13 + fSlow12 + 0.0099206f;
		float fSlow22 = Fa_crunchbox_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow17 * fSlow22 * (fSlow21 + fConst29 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst29 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst29 * fSlow7 * Fa_crunchbox_faustpower2_f(fSlow4) * fSlow5 * Fa_crunchbox_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = 8.0f * float(fHslider4);
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.625f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec35[1];
			fRec35[0] = fRec35[1] + fConst34 * fTemp0;
			float fRec36 = fConst33 * fTemp0;
			float fTemp1 = tanhf(fSlow11 * fRec36 + 0.25f) - fRec33[1] - fConst31;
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
dsp* makeFa_crunchbox()    { return new Fa_crunchbox(); }

/* link with : "" */
static float Fa_bogman_faustpower2_f(float value) {
	return value * value;
}
static float Fa_bogman_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_bogman : public dsp {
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
	Fa_bogman() {}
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
		fConst31 = tanhf(0.2f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(345.5752f / fConst0, 1.5676547f)));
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
		fHslider2 = FAUSTFLOAT(26.0f);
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
	virtual Fa_bogman* clone() {
		return new Fa_bogman();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(26.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(52.0f), FAUSTFLOAT(0.052f));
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
		float fSlow1 = 1.977525e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.5406083e-09f * fSlow0 - 5.0840075e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -1.4418251e-11f) + fSlow1 + 6.5258327e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 7.7900523e-07f * fSlow2;
		float fSlow7 = fSlow2 * (2.360622e-05f * fSlow0 + -3.2220473e-07f - fSlow6) + 3.747564e-05f * fSlow0 + 1.4106062e-06f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.01522f * fSlow0;
		float fSlow13 = 0.001551f * fSlow2;
		float fSlow14 = float(fHslider3);
		float fSlow15 = 5.5e-05f * fSlow14 + fSlow13 + fSlow12 + 0.00050226f;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow17 = fSlow7 * fSlow4 * fSlow5;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = 1.7391e-07f * fSlow14 + fSlow2 * (8.6431027e-07f - fSlow6) + fSlow0 * (2.360622e-05f * fSlow2 + 1.52064e-06f) + 5.018112e-08f;
		float fSlow20 = fSlow2 * (fSlow3 + 5.0840075e-11f) + fSlow14 * (fSlow1 + 6.5258327e-11f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow16 * (fSlow19 + fConst29 * fSlow18 * fSlow15);
		float fSlow21 = fSlow13 + fSlow12 + 0.00371926f;
		float fSlow22 = Fa_bogman_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow17 * fSlow22 * (fSlow21 + fConst29 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst29 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst29 * fSlow7 * Fa_bogman_faustpower2_f(fSlow4) * fSlow5 * Fa_bogman_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = 8.0f * float(fHslider4);
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.625f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec35[1];
			fRec35[0] = fRec35[1] + fConst34 * fTemp0;
			float fRec36 = fConst33 * fTemp0;
			float fTemp1 = tanhf(fSlow11 * fRec36 + 0.2f) - fRec33[1] - fConst31;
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
dsp* makeFa_bogman()    { return new Fa_bogman(); }

/* link with : "" */
static float Fa_countr_faustpower2_f(float value) {
	return value * value;
}
static float Fa_countr_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_countr : public dsp {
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
	FAUSTFLOAT fHslider6;
 public:
	Fa_countr() {}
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
		float fConst19 = std::max<float>(0.001f, std::min<float>(118.75f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 596.9026f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(223.83847f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = tanhf(0.08f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(-0.2f);
		fConst31 = tanhf(0.25f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(691.1504f / fConst0, 1.5676547f)));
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
		fConst59 = 843.14734f / fConst20;
		fConst60 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst61 = fConst17 * fConst60;
		fConst62 = 2450.4424f / fConst13;
		fConst63 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst64 = fConst10 * fConst63;
		fConst65 = 15534.757f / fConst6;
		fConst66 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst67 = 2.0f * fConst66;
		fConst68 = 2.0f * fConst1;
		fConst69 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst70 = 2.0f * fConst69;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(24.0f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(1.6f);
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
	virtual Fa_countr* clone() {
		return new Fa_countr();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Power", &fHslider4, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.5f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0095f));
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
		float fSlow1 = 1.4e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 7.65e-10f * fSlow0 - 1.9125e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -1.5875e-11f) + fSlow1 + 3.5e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 2.53125e-07f * fSlow2;
		float fSlow7 = fSlow2 * (1.0125e-05f * fSlow0 + -2.75625e-07f - fSlow6) + 2.421e-05f * fSlow0 + 7.4525e-07f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.02025f * fSlow0;
		float fSlow13 = 0.0005f * fSlow2;
		float fSlow14 = float(fHslider3);
		float fSlow15 = 6.25e-05f * fSlow14 + fSlow13 + fSlow12 + 0.00050625f;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow17 = fSlow7 * fSlow4 * fSlow5;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = 1.4e-07f * fSlow14 + fSlow2 * (2.84375e-07f - fSlow6) + fSlow0 * (1.0125e-05f * fSlow2 + 1.81e-06f) + 4.525e-08f;
		float fSlow20 = fSlow2 * (fSlow3 + 1.9125e-11f) + fSlow14 * (fSlow1 + 3.5e-11f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow16 * (fSlow19 + fConst29 * fSlow18 * fSlow15);
		float fSlow21 = fSlow13 + fSlow12 + 0.00280875f;
		float fSlow22 = Fa_countr_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow17 * fSlow22 * (fSlow21 + fConst29 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst29 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst29 * fSlow7 * Fa_countr_faustpower2_f(fSlow4) * fSlow5 * Fa_countr_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = 8.0f * float(fHslider4);
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = std::pow(1e+01f, 0.05f * (float(fHslider6) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec35[1];
			fRec35[0] = fRec35[1] + fConst34 * fTemp0;
			float fRec36 = fConst33 * fTemp0;
			float fTemp1 = tanhf(fSlow11 * fRec36 + 0.25f) - fRec33[1] - fConst31;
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
			float fRec2 = fRec1[1] + fConst1 * fTemp28;
			float fTemp29 = fSlow31 * fRec2;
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
		}
	}
};
dsp* makeFa_countr()    { return new Fa_countr(); }

/* link with : "" */
static float Fa_recto_faustpower2_f(float value) {
	return value * value;
}
static float Fa_recto_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_recto : public dsp {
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
	float fConst32;
	float fConst33;
	float fConst34;
	float fRec39[2];
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fRec40[2];
	float fConst36;
	float fConst37;
	float fRec37[2];
	FAUSTFLOAT fHslider3;
	float fRec35[2];
	float fConst39;
	float fConst40;
	float fRec33[2];
	float fConst42;
	float fConst43;
	float fRec31[2];
	float fConst45;
	float fConst46;
	float fRec29[2];
	float fConst48;
	float fConst49;
	float fRec27[2];
	float fConst51;
	float fConst52;
	float fRec25[2];
	FAUSTFLOAT fHslider4;
	float fRec21[2];
	float fRec22[2];
	float fRec23[2];
	float fConst54;
	float fConst55;
	float fConst56;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fRec41[2];
	float fConst57;
	float fConst58;
	float fRec15[2];
	float fConst59;
	float fRec16[2];
	float fConst60;
	float fConst61;
	float fRec12[2];
	float fRec13[2];
	float fConst62;
	float fConst63;
	float fConst64;
	float fRec9[2];
	float fRec10[2];
	float fConst65;
	float fConst66;
	float fConst67;
	float fRec6[2];
	float fRec7[2];
	float fConst68;
	float fConst69;
	float fConst70;
	float fRec3[2];
	float fConst71;
	float fRec4[2];
	float fConst72;
	float fConst73;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[128];
	int iConst76;
	float fConst78;
	int iConst79;
	float fConst80;
	FAUSTFLOAT fHslider6;
 public:
	Fa_recto() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(11309.733f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(2.1e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 7916.8135f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(378.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 2795.699f / fConst13;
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
		fConst28 = tanhf(0.05f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(0.25f);
		fConst31 = tanhf(-0.3f);
		fConst32 = tanhf(0.2f);
		fConst33 = std::exp(-(12.5f / fConst0));
		fConst34 = std::exp(-(1e+03f / fConst0));
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst36 = std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst35 * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst39 = fConst38 * std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = 2.0f * fConst39;
		float fConst41 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst42 = std::min<float>(3.4028235e+38f, 1.0f / (fConst41 + 1.0f));
		fConst43 = 2.0f * fConst41 * fConst42;
		float fConst44 = std::tan(std::max<float>(0.0f, std::min<float>(23561.945f / fConst0, 1.5676547f)));
		fConst45 = fConst44 * std::min<float>(3.4028235e+38f, 1.0f / (fConst44 + 1.0f));
		fConst46 = 2.0f * fConst45;
		float fConst47 = std::tan(std::max<float>(0.0f, std::min<float>(219.91148f / fConst0, 1.5676547f)));
		fConst48 = std::min<float>(3.4028235e+38f, 1.0f / (fConst47 + 1.0f));
		fConst49 = 2.0f * fConst47 * fConst48;
		float fConst50 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst51 = fConst50 * std::min<float>(3.4028235e+38f, 1.0f / (fConst50 + 1.0f));
		fConst52 = 2.0f * fConst51;
		float fConst53 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst54 = std::min<float>(3.4028235e+38f, 1.0f / (fConst53 + 1.0f));
		fConst55 = fConst53 * fConst54;
		fConst56 = 2.0f * fConst55;
		fConst57 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst58 = 2.0f * fConst57;
		fConst59 = 2.0f * fConst26;
		fConst60 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst61 = fConst24 * fConst60;
		fConst62 = 1262.6118f / fConst20;
		fConst63 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst64 = fConst17 * fConst63;
		fConst65 = 1979.2034f / fConst13;
		fConst66 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst67 = fConst10 * fConst66;
		fConst68 = 11182.796f / fConst6;
		fConst69 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst70 = 2.0f * fConst69;
		fConst71 = 2.0f * fConst1;
		fConst72 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst73 = 2.0f * fConst72;
		float fConst74 = std::max<float>(0.0f, 0.0004f * fConst0);
		int iConst75 = int(std::min<float>(257.0f, fConst74));
		iConst76 = std::min<int>(257, std::max<int>(0, iConst75 + 1));
		float fConst77 = std::floor(fConst74);
		fConst78 = fConst74 - fConst77;
		iConst79 = std::min<int>(257, std::max<int>(0, iConst75));
		fConst80 = fConst77 + (1.0f - fConst74);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(0.3f);
		fHslider2 = FAUSTFLOAT(0.004f);
		fHslider3 = FAUSTFLOAT(3e+01f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(4.0f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec39[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec40[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec37[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec35[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec33[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec31[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec29[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec27[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec25[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec21[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec22[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec23[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec19[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec41[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec16[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec12[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec13[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec6[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec7[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec3[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec4[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec0[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec1[l26] = 0.0f;
		}
		IOTA0 = 0;
		for (int l27 = 0; l27 < 128; l27 = l27 + 1) {
			fRec2[l27] = 0.0f;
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
	virtual Fa_recto* clone() {
		return new Fa_recto();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Gate", &fHslider2, FAUSTFLOAT(0.004f), FAUSTFLOAT(0.0005f), FAUSTFLOAT(0.08f), FAUSTFLOAT(7.95e-05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider3, FAUSTFLOAT(3e+01f), FAUSTFLOAT(6.0f), FAUSTFLOAT(52.0f), FAUSTFLOAT(0.046f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Presence", &fHslider5, FAUSTFLOAT(4.0f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.018f));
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
		float fSlow3 = 2.5703124e-09f * fSlow0 - 2.5703126e-10f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -4.773438e-10f) + fSlow1 + 7.34375e-10f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 2.9448438e-06f * fSlow2;
		float fSlow7 = fSlow2 * (2.9448438e-05f * fSlow0 + -8.7317185e-06f - fSlow6) + 0.00011998125f * fSlow0 + 1.2916875e-05f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = 1.0f / float(fHslider2);
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.0250625f * fSlow0;
		float fSlow14 = 0.001175f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 6.25e-05f * fSlow15 + fSlow14 + fSlow13 + 0.00250625f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 9.1875e-07f * fSlow15 + fSlow2 * (3.0182812e-06f - fSlow6) + fSlow0 * (2.9448438e-05f * fSlow2 + 2.48125e-06f) + 2.48125e-07f;
		float fSlow21 = fSlow2 * (fSlow3 + 2.5703126e-10f) + fSlow15 * (fSlow1 + 7.34375e-10f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow17 * (fSlow20 + fConst29 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.01726875f;
		float fSlow23 = Fa_recto_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow18 * fSlow23 * (fSlow22 + fConst29 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst29 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst29 * fSlow7 * Fa_recto_faustpower2_f(fSlow4) * fSlow5 * Fa_recto_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.625f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -8.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec39[1]) ? fConst34 : fConst33);
			fRec39[0] = fTemp1 * (1.0f - fTemp2) + fRec39[1] * fTemp2;
			float fTemp3 = Fa_recto_faustpower2_f(std::min<float>(1.0f, fSlow11 * fRec39[0]));
			fVec0[0] = fTemp3;
			fRec40[0] = 0.98f * (fRec40[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp3));
			float fTemp4 = 0.5f * fTemp0 * (fRec40[0] + fTemp3) - fRec37[1];
			fRec37[0] = fRec37[1] + fConst37 * fTemp4;
			float fRec38 = fConst36 * fTemp4;
			float fTemp5 = tanhf(fSlow12 * fRec38 + 0.2f) - fRec35[1] - fConst32;
			fRec35[0] = fRec35[1] + fConst37 * fTemp5;
			float fRec36 = fConst36 * fTemp5;
			float fTemp6 = fRec36 - fRec33[1];
			fRec33[0] = fRec33[1] + fConst40 * fTemp6;
			float fRec34 = fRec33[1] + fConst39 * fTemp6;
			float fTemp7 = tanhf(4.0f * fRec34 + -0.3f) - fRec31[1] - fConst31;
			fRec31[0] = fRec31[1] + fConst43 * fTemp7;
			float fRec32 = fConst42 * fTemp7;
			float fTemp8 = fRec32 - fRec29[1];
			fRec29[0] = fRec29[1] + fConst46 * fTemp8;
			float fRec30 = fRec29[1] + fConst45 * fTemp8;
			float fTemp9 = tanhf(4.0f * fRec30 + 0.25f) - fRec27[1] - fConst30;
			fRec27[0] = fRec27[1] + fConst49 * fTemp9;
			float fRec28 = fConst48 * fTemp9;
			float fTemp10 = fRec28 - fRec25[1];
			fRec25[0] = fRec25[1] + fConst52 * fTemp10;
			float fRec26 = fRec25[1] + fConst51 * fTemp10;
			float fTemp11 = fRec21[1] + fSlow5 * (fSlow21 * fRec26 + fSlow10 * (fRec22[1] + fSlow9 * fRec23[1]));
			float fTemp12 = fSlow24 * fTemp11;
			float fTemp13 = fSlow9 * (fRec23[1] + fSlow28 * (fSlow16 * fRec26 - fSlow27 * fTemp11 - fSlow26 * fTemp11));
			fRec21[0] = 2.0f * (fRec21[1] + fSlow9 * (fTemp13 + fSlow25 * fRec26 + fRec22[1] - fTemp12)) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] + fTemp13) - fRec22[1];
			fRec23[0] = 2.0f * (fRec23[1] - fSlow29 * fTemp11) - fRec23[1];
			float fRec24 = fTemp12;
			float fTemp14 = tanhf(6.0f * fRec24 + 0.05f);
			float fTemp15 = fTemp14 - fRec19[1] - fConst28;
			fRec19[0] = fRec19[1] + fConst56 * fTemp15;
			float fRec20 = fConst54 * fTemp15;
			float fTemp16 = fTemp14 - fRec41[1] - fConst28;
			fRec41[0] = fRec41[1] + fConst56 * fTemp16;
			float fRec42 = fRec41[1] + fConst55 * fTemp16;
			float fTemp17 = fRec42 + fSlow30 * fRec20;
			float fTemp18 = fTemp17 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst58 * fTemp18;
			float fTemp19 = fRec15[1] + fConst57 * fTemp18;
			fRec16[0] = fRec16[1] + fConst59 * fTemp19;
			float fRec17 = fTemp19;
			float fRec18 = fRec16[1] + fConst26 * fTemp19;
			float fTemp20 = fTemp17 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp21 = fRec12[1] + fConst61 * fTemp20;
			fRec12[0] = 2.0f * fTemp21 - fRec12[1];
			float fTemp22 = fRec13[1] + fConst24 * fTemp21;
			fRec13[0] = 2.0f * fTemp22 - fRec13[1];
			float fRec14 = fConst60 * fTemp20 + fConst25 * (fConst25 * fTemp22 + fConst62 * fTemp21);
			float fTemp23 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp24 = fRec9[1] + fConst64 * fTemp23;
			fRec9[0] = 2.0f * fTemp24 - fRec9[1];
			float fTemp25 = fRec10[1] + fConst17 * fTemp24;
			fRec10[0] = 2.0f * fTemp25 - fRec10[1];
			float fRec11 = fConst63 * fTemp23 + fConst18 * (fConst18 * fTemp25 + fConst65 * fTemp24);
			float fTemp26 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp27 = fRec6[1] + fConst67 * fTemp26;
			fRec6[0] = 2.0f * fTemp27 - fRec6[1];
			float fTemp28 = fRec7[1] + fConst10 * fTemp27;
			fRec7[0] = 2.0f * fTemp28 - fRec7[1];
			float fRec8 = fConst66 * fTemp26 + fConst11 * (fConst11 * fTemp28 + fConst68 * fTemp27);
			float fTemp29 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst70 * fTemp29;
			float fTemp30 = fRec3[1] + fConst69 * fTemp29;
			fRec4[0] = fRec4[1] + fConst71 * fTemp30;
			float fRec5 = fRec4[1] + fConst1 * fTemp30;
			float fTemp31 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst73 * fTemp31;
			float fTemp32 = fRec0[1] + fConst72 * fTemp31;
			fRec1[0] = fRec1[1] + fConst71 * fTemp32;
			fRec2[IOTA0 & 127] = fRec1[1] + fConst1 * fTemp32;
			float fTemp33 = fSlow31 * (fRec2[IOTA0 & 127] + 0.6f * (fConst80 * fRec2[(IOTA0 - iConst79) & 127] + fConst78 * fRec2[(IOTA0 - iConst76) & 127]));
			output0[i0] = FAUSTFLOAT(fTemp33);
			output1[i0] = FAUSTFLOAT(fTemp33);
			fRec39[1] = fRec39[0];
			fVec0[1] = fVec0[0];
			fRec40[1] = fRec40[0];
			fRec37[1] = fRec37[0];
			fRec35[1] = fRec35[0];
			fRec33[1] = fRec33[0];
			fRec31[1] = fRec31[0];
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec25[1] = fRec25[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec19[1] = fRec19[0];
			fRec41[1] = fRec41[0];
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
dsp* makeFa_recto()    { return new Fa_recto(); }

/* link with : "" */
static float Fa_solo_faustpower2_f(float value) {
	return value * value;
}
static float Fa_solo_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_solo : public dsp {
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
	float fConst32;
	float fConst33;
	float fConst34;
	float fRec39[2];
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fRec40[2];
	float fConst36;
	float fConst37;
	float fRec37[2];
	FAUSTFLOAT fHslider3;
	float fConst39;
	float fConst40;
	float fRec35[2];
	float fConst42;
	float fConst43;
	float fRec33[2];
	float fConst45;
	float fConst46;
	float fRec31[2];
	float fConst48;
	float fConst49;
	float fRec29[2];
	float fConst51;
	float fConst52;
	float fRec27[2];
	float fConst54;
	float fConst55;
	float fRec25[2];
	FAUSTFLOAT fHslider4;
	float fRec21[2];
	float fRec22[2];
	float fRec23[2];
	float fConst57;
	float fConst58;
	float fConst59;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fRec41[2];
	float fConst60;
	float fConst61;
	float fRec15[2];
	float fConst62;
	float fRec16[2];
	float fConst63;
	float fConst64;
	float fRec12[2];
	float fRec13[2];
	float fConst65;
	float fConst66;
	float fConst67;
	float fRec9[2];
	float fRec10[2];
	float fConst68;
	float fConst69;
	float fConst70;
	float fRec6[2];
	float fRec7[2];
	float fConst71;
	float fConst72;
	float fConst73;
	float fRec3[2];
	float fConst74;
	float fRec4[2];
	float fConst75;
	float fConst76;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[128];
	int iConst79;
	float fConst81;
	int iConst82;
	float fConst83;
	FAUSTFLOAT fHslider6;
 public:
	Fa_solo() {}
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
		fConst28 = tanhf(0.05f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(0.25f);
		fConst31 = tanhf(-0.3f);
		fConst32 = tanhf(0.2f);
		fConst33 = std::exp(-(12.5f / fConst0));
		fConst34 = std::exp(-(1e+03f / fConst0));
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst36 = std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst35 * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = 2.0f * fConst38 * fConst39;
		float fConst41 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst42 = fConst41 * std::min<float>(3.4028235e+38f, 1.0f / (fConst41 + 1.0f));
		fConst43 = 2.0f * fConst42;
		float fConst44 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst45 = std::min<float>(3.4028235e+38f, 1.0f / (fConst44 + 1.0f));
		fConst46 = 2.0f * fConst44 * fConst45;
		float fConst47 = std::tan(std::max<float>(0.0f, std::min<float>(23561.945f / fConst0, 1.5676547f)));
		fConst48 = fConst47 * std::min<float>(3.4028235e+38f, 1.0f / (fConst47 + 1.0f));
		fConst49 = 2.0f * fConst48;
		float fConst50 = std::tan(std::max<float>(0.0f, std::min<float>(219.91148f / fConst0, 1.5676547f)));
		fConst51 = std::min<float>(3.4028235e+38f, 1.0f / (fConst50 + 1.0f));
		fConst52 = 2.0f * fConst50 * fConst51;
		float fConst53 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst54 = fConst53 * std::min<float>(3.4028235e+38f, 1.0f / (fConst53 + 1.0f));
		fConst55 = 2.0f * fConst54;
		float fConst56 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst57 = std::min<float>(3.4028235e+38f, 1.0f / (fConst56 + 1.0f));
		fConst58 = fConst56 * fConst57;
		fConst59 = 2.0f * fConst58;
		fConst60 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst61 = 2.0f * fConst60;
		fConst62 = 2.0f * fConst26;
		fConst63 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst64 = fConst24 * fConst63;
		fConst65 = 1316.3433f / fConst20;
		fConst66 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst67 = fConst17 * fConst66;
		fConst68 = 2544.69f / fConst13;
		fConst69 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst70 = fConst10 * fConst69;
		fConst71 = 18100.68f / fConst6;
		fConst72 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst73 = 2.0f * fConst72;
		fConst74 = 2.0f * fConst1;
		fConst75 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst76 = 2.0f * fConst75;
		float fConst77 = std::max<float>(0.0f, 0.00034f * fConst0);
		int iConst78 = int(std::min<float>(257.0f, fConst77));
		iConst79 = std::min<int>(257, std::max<int>(0, iConst78 + 1));
		float fConst80 = std::floor(fConst77);
		fConst81 = fConst77 - fConst80;
		iConst82 = std::min<int>(257, std::max<int>(0, iConst78));
		fConst83 = fConst80 + (1.0f - fConst77);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.45f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.004f);
		fHslider3 = FAUSTFLOAT(3e+01f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(4.0f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec39[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec40[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec37[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec35[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec33[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec31[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec29[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec27[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec25[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec21[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec22[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec23[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec19[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec41[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec16[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec12[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec13[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec6[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec7[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec3[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec4[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec0[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec1[l26] = 0.0f;
		}
		IOTA0 = 0;
		for (int l27 = 0; l27 < 128; l27 = l27 + 1) {
			fRec2[l27] = 0.0f;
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
	virtual Fa_solo* clone() {
		return new Fa_solo();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Gate", &fHslider2, FAUSTFLOAT(0.004f), FAUSTFLOAT(0.0005f), FAUSTFLOAT(0.08f), FAUSTFLOAT(7.95e-05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider3, FAUSTFLOAT(3e+01f), FAUSTFLOAT(6.0f), FAUSTFLOAT(52.0f), FAUSTFLOAT(0.046f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Presence", &fHslider5, FAUSTFLOAT(4.0f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.018f));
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
		float fSlow1 = 2.209e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.3959e-09f * fSlow0 - 3.48975e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -2.03275e-11f) + fSlow1 + 5.5225e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 2.55875e-07f * fSlow2;
		float fSlow7 = fSlow2 * (1.0235e-05f * fSlow0 + -1.55375e-07f - fSlow6) + 2.20336e-05f * fSlow0 + 7.7174e-07f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = 1.0f / float(fHslider2);
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.02047f * fSlow0;
		float fSlow14 = 0.0005f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 0.0001175f * fSlow15 + fSlow14 + fSlow13 + 0.00051175f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 2.209e-07f * fSlow15 + fSlow2 * (3.14625e-07f - fSlow6) + fSlow0 * (1.0235e-05f * fSlow2 + 3.2336e-06f) + 8.084e-08f;
		float fSlow21 = fSlow2 * (fSlow3 + 3.48975e-11f) + fSlow15 * (fSlow1 + 5.5225e-11f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow17 * (fSlow20 + fConst29 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.00250925f;
		float fSlow23 = Fa_solo_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow18 * fSlow23 * (fSlow22 + fConst29 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst29 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst29 * fSlow7 * Fa_solo_faustpower2_f(fSlow4) * fSlow5 * Fa_solo_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.625f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -8.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec39[1]) ? fConst34 : fConst33);
			fRec39[0] = fTemp1 * (1.0f - fTemp2) + fRec39[1] * fTemp2;
			float fTemp3 = Fa_solo_faustpower2_f(std::min<float>(1.0f, fSlow11 * fRec39[0]));
			fVec0[0] = fTemp3;
			fRec40[0] = 0.98f * (fRec40[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp3));
			float fTemp4 = 0.5f * fTemp0 * (fRec40[0] + fTemp3) - fRec37[1];
			fRec37[0] = fRec37[1] + fConst37 * fTemp4;
			float fRec38 = fConst36 * fTemp4;
			float fTemp5 = tanhf(fSlow12 * fRec38 + 0.2f) - fRec35[1] - fConst32;
			fRec35[0] = fRec35[1] + fConst40 * fTemp5;
			float fRec36 = fConst39 * fTemp5;
			float fTemp6 = fRec36 - fRec33[1];
			fRec33[0] = fRec33[1] + fConst43 * fTemp6;
			float fRec34 = fRec33[1] + fConst42 * fTemp6;
			float fTemp7 = tanhf(4.5f * fRec34 + -0.3f) - fRec31[1] - fConst31;
			fRec31[0] = fRec31[1] + fConst46 * fTemp7;
			float fRec32 = fConst45 * fTemp7;
			float fTemp8 = fRec32 - fRec29[1];
			fRec29[0] = fRec29[1] + fConst49 * fTemp8;
			float fRec30 = fRec29[1] + fConst48 * fTemp8;
			float fTemp9 = tanhf(4.5f * fRec30 + 0.25f) - fRec27[1] - fConst30;
			fRec27[0] = fRec27[1] + fConst52 * fTemp9;
			float fRec28 = fConst51 * fTemp9;
			float fTemp10 = fRec28 - fRec25[1];
			fRec25[0] = fRec25[1] + fConst55 * fTemp10;
			float fRec26 = fRec25[1] + fConst54 * fTemp10;
			float fTemp11 = fRec21[1] + fSlow5 * (fSlow21 * fRec26 + fSlow10 * (fRec22[1] + fSlow9 * fRec23[1]));
			float fTemp12 = fSlow24 * fTemp11;
			float fTemp13 = fSlow9 * (fRec23[1] + fSlow28 * (fSlow16 * fRec26 - fSlow27 * fTemp11 - fSlow26 * fTemp11));
			fRec21[0] = 2.0f * (fRec21[1] + fSlow9 * (fTemp13 + fSlow25 * fRec26 + fRec22[1] - fTemp12)) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] + fTemp13) - fRec22[1];
			fRec23[0] = 2.0f * (fRec23[1] - fSlow29 * fTemp11) - fRec23[1];
			float fRec24 = fTemp12;
			float fTemp14 = tanhf(6.0f * fRec24 + 0.05f);
			float fTemp15 = fTemp14 - fRec19[1] - fConst28;
			fRec19[0] = fRec19[1] + fConst59 * fTemp15;
			float fRec20 = fConst57 * fTemp15;
			float fTemp16 = fTemp14 - fRec41[1] - fConst28;
			fRec41[0] = fRec41[1] + fConst59 * fTemp16;
			float fRec42 = fRec41[1] + fConst58 * fTemp16;
			float fTemp17 = fRec42 + fSlow30 * fRec20;
			float fTemp18 = fTemp17 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst61 * fTemp18;
			float fTemp19 = fRec15[1] + fConst60 * fTemp18;
			fRec16[0] = fRec16[1] + fConst62 * fTemp19;
			float fRec17 = fTemp19;
			float fRec18 = fRec16[1] + fConst26 * fTemp19;
			float fTemp20 = fTemp17 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp21 = fRec12[1] + fConst64 * fTemp20;
			fRec12[0] = 2.0f * fTemp21 - fRec12[1];
			float fTemp22 = fRec13[1] + fConst24 * fTemp21;
			fRec13[0] = 2.0f * fTemp22 - fRec13[1];
			float fRec14 = fConst63 * fTemp20 + fConst25 * (fConst25 * fTemp22 + fConst65 * fTemp21);
			float fTemp23 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp24 = fRec9[1] + fConst67 * fTemp23;
			fRec9[0] = 2.0f * fTemp24 - fRec9[1];
			float fTemp25 = fRec10[1] + fConst17 * fTemp24;
			fRec10[0] = 2.0f * fTemp25 - fRec10[1];
			float fRec11 = fConst66 * fTemp23 + fConst18 * (fConst18 * fTemp25 + fConst68 * fTemp24);
			float fTemp26 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp27 = fRec6[1] + fConst70 * fTemp26;
			fRec6[0] = 2.0f * fTemp27 - fRec6[1];
			float fTemp28 = fRec7[1] + fConst10 * fTemp27;
			fRec7[0] = 2.0f * fTemp28 - fRec7[1];
			float fRec8 = fConst69 * fTemp26 + fConst11 * (fConst11 * fTemp28 + fConst71 * fTemp27);
			float fTemp29 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst73 * fTemp29;
			float fTemp30 = fRec3[1] + fConst72 * fTemp29;
			fRec4[0] = fRec4[1] + fConst74 * fTemp30;
			float fRec5 = fRec4[1] + fConst1 * fTemp30;
			float fTemp31 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst76 * fTemp31;
			float fTemp32 = fRec0[1] + fConst75 * fTemp31;
			fRec1[0] = fRec1[1] + fConst74 * fTemp32;
			fRec2[IOTA0 & 127] = fRec1[1] + fConst1 * fTemp32;
			float fTemp33 = fSlow31 * (fRec2[IOTA0 & 127] + 0.6f * (fConst83 * fRec2[(IOTA0 - iConst82) & 127] + fConst81 * fRec2[(IOTA0 - iConst79) & 127]));
			output0[i0] = FAUSTFLOAT(fTemp33);
			output1[i0] = FAUSTFLOAT(fTemp33);
			fRec39[1] = fRec39[0];
			fVec0[1] = fVec0[0];
			fRec40[1] = fRec40[0];
			fRec37[1] = fRec37[0];
			fRec35[1] = fRec35[0];
			fRec33[1] = fRec33[0];
			fRec31[1] = fRec31[0];
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec25[1] = fRec25[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec19[1] = fRec19[0];
			fRec41[1] = fRec41[0];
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
dsp* makeFa_solo()    { return new Fa_solo(); }

/* link with : "" */
static float Fa_block_faustpower2_f(float value) {
	return value * value;
}
static float Fa_block_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_block : public dsp {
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
	float fConst32;
	float fConst33;
	float fConst34;
	float fRec39[2];
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fRec40[2];
	float fConst36;
	float fConst37;
	float fRec37[2];
	FAUSTFLOAT fHslider3;
	float fConst39;
	float fConst40;
	float fRec35[2];
	float fConst42;
	float fConst43;
	float fRec33[2];
	float fConst45;
	float fConst46;
	float fRec31[2];
	float fConst48;
	float fConst49;
	float fRec29[2];
	float fConst51;
	float fConst52;
	float fRec27[2];
	float fConst54;
	float fConst55;
	float fRec25[2];
	FAUSTFLOAT fHslider4;
	float fRec21[2];
	float fRec22[2];
	float fRec23[2];
	float fConst57;
	float fConst58;
	float fConst59;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fRec41[2];
	float fConst60;
	float fConst61;
	float fRec15[2];
	float fConst62;
	float fRec16[2];
	float fConst63;
	float fConst64;
	float fRec12[2];
	float fRec13[2];
	float fConst65;
	float fConst66;
	float fConst67;
	float fRec9[2];
	float fRec10[2];
	float fConst68;
	float fConst69;
	float fConst70;
	float fRec6[2];
	float fRec7[2];
	float fConst71;
	float fConst72;
	float fConst73;
	float fRec3[2];
	float fConst74;
	float fRec4[2];
	float fConst75;
	float fConst76;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[128];
	int iConst79;
	float fConst81;
	int iConst82;
	float fConst83;
	FAUSTFLOAT fHslider6;
 public:
	Fa_block() {}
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
		fConst28 = tanhf(0.05f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(0.25f);
		fConst31 = tanhf(-0.3f);
		fConst32 = tanhf(0.2f);
		fConst33 = std::exp(-(12.5f / fConst0));
		fConst34 = std::exp(-(1e+03f / fConst0));
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(722.5663f / fConst0, 1.5676547f)));
		fConst36 = std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst35 * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = 2.0f * fConst38 * fConst39;
		float fConst41 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst42 = fConst41 * std::min<float>(3.4028235e+38f, 1.0f / (fConst41 + 1.0f));
		fConst43 = 2.0f * fConst42;
		float fConst44 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst45 = std::min<float>(3.4028235e+38f, 1.0f / (fConst44 + 1.0f));
		fConst46 = 2.0f * fConst44 * fConst45;
		float fConst47 = std::tan(std::max<float>(0.0f, std::min<float>(23561.945f / fConst0, 1.5676547f)));
		fConst48 = fConst47 * std::min<float>(3.4028235e+38f, 1.0f / (fConst47 + 1.0f));
		fConst49 = 2.0f * fConst48;
		float fConst50 = std::tan(std::max<float>(0.0f, std::min<float>(219.91148f / fConst0, 1.5676547f)));
		fConst51 = std::min<float>(3.4028235e+38f, 1.0f / (fConst50 + 1.0f));
		fConst52 = 2.0f * fConst50 * fConst51;
		float fConst53 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst54 = fConst53 * std::min<float>(3.4028235e+38f, 1.0f / (fConst53 + 1.0f));
		fConst55 = 2.0f * fConst54;
		float fConst56 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst57 = std::min<float>(3.4028235e+38f, 1.0f / (fConst56 + 1.0f));
		fConst58 = fConst56 * fConst57;
		fConst59 = 2.0f * fConst58;
		fConst60 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst61 = 2.0f * fConst60;
		fConst62 = 2.0f * fConst26;
		fConst63 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst64 = fConst24 * fConst63;
		fConst65 = 1316.3433f / fConst20;
		fConst66 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst67 = fConst17 * fConst66;
		fConst68 = 2544.69f / fConst13;
		fConst69 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst70 = fConst10 * fConst69;
		fConst71 = 18100.68f / fConst6;
		fConst72 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst73 = 2.0f * fConst72;
		fConst74 = 2.0f * fConst1;
		fConst75 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst76 = 2.0f * fConst75;
		float fConst77 = std::max<float>(0.0f, 0.00034f * fConst0);
		int iConst78 = int(std::min<float>(257.0f, fConst77));
		iConst79 = std::min<int>(257, std::max<int>(0, iConst78 + 1));
		float fConst80 = std::floor(fConst77);
		fConst81 = fConst77 - fConst80;
		iConst82 = std::min<int>(257, std::max<int>(0, iConst78));
		fConst83 = fConst80 + (1.0f - fConst77);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.55f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(0.004f);
		fHslider3 = FAUSTFLOAT(32.0f);
		fHslider4 = FAUSTFLOAT(0.55f);
		fHslider5 = FAUSTFLOAT(4.0f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec39[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec40[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec37[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec35[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec33[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec31[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec29[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec27[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec25[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec21[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec22[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec23[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec19[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec41[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec16[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec12[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec13[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec6[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec7[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec3[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec4[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec0[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec1[l26] = 0.0f;
		}
		IOTA0 = 0;
		for (int l27 = 0; l27 < 128; l27 = l27 + 1) {
			fRec2[l27] = 0.0f;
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
	virtual Fa_block* clone() {
		return new Fa_block();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Gate", &fHslider2, FAUSTFLOAT(0.004f), FAUSTFLOAT(0.0005f), FAUSTFLOAT(0.08f), FAUSTFLOAT(7.95e-05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider3, FAUSTFLOAT(32.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(54.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Presence", &fHslider5, FAUSTFLOAT(4.0f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.018f));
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
		float fSlow1 = 5.5539e-10f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 2.077812e-10f * fSlow0 - 1.6622497e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -2.7808703e-11f) + fSlow1 + 4.44312e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 1.95976e-07f * fSlow2;
		float fSlow7 = fSlow2 * (2.4497e-06f * fSlow0 + -4.32564e-07f - fSlow6) + 8.80121e-06f * fSlow0 + 9.060568e-07f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = 1.0f / float(fHslider2);
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.0055675f * fSlow0;
		float fSlow14 = 0.00044f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 6.75e-05f * fSlow15 + fSlow14 + fSlow13 + 0.0004454f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 2.0196e-07f * fSlow15 + fSlow2 * (2.25676e-07f - fSlow6) + fSlow0 * (2.4497e-06f * fSlow2 + 5.7321e-07f) + 4.58568e-08f;
		float fSlow21 = fSlow2 * (fSlow3 + 1.6622497e-11f) + fSlow15 * (fSlow1 + 4.44312e-11f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow17 * (fSlow20 + fConst29 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.0035049f;
		float fSlow23 = Fa_block_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow18 * fSlow23 * (fSlow22 + fConst29 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst29 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst29 * fSlow7 * Fa_block_faustpower2_f(fSlow4) * fSlow5 * Fa_block_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.625f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -8.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec39[1]) ? fConst34 : fConst33);
			fRec39[0] = fTemp1 * (1.0f - fTemp2) + fRec39[1] * fTemp2;
			float fTemp3 = Fa_block_faustpower2_f(std::min<float>(1.0f, fSlow11 * fRec39[0]));
			fVec0[0] = fTemp3;
			fRec40[0] = 0.98f * (fRec40[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp3));
			float fTemp4 = 0.5f * fTemp0 * (fRec40[0] + fTemp3) - fRec37[1];
			fRec37[0] = fRec37[1] + fConst37 * fTemp4;
			float fRec38 = fConst36 * fTemp4;
			float fTemp5 = tanhf(fSlow12 * fRec38 + 0.2f) - fRec35[1] - fConst32;
			fRec35[0] = fRec35[1] + fConst40 * fTemp5;
			float fRec36 = fConst39 * fTemp5;
			float fTemp6 = fRec36 - fRec33[1];
			fRec33[0] = fRec33[1] + fConst43 * fTemp6;
			float fRec34 = fRec33[1] + fConst42 * fTemp6;
			float fTemp7 = tanhf(5.0f * fRec34 + -0.3f) - fRec31[1] - fConst31;
			fRec31[0] = fRec31[1] + fConst46 * fTemp7;
			float fRec32 = fConst45 * fTemp7;
			float fTemp8 = fRec32 - fRec29[1];
			fRec29[0] = fRec29[1] + fConst49 * fTemp8;
			float fRec30 = fRec29[1] + fConst48 * fTemp8;
			float fTemp9 = tanhf(5.0f * fRec30 + 0.25f) - fRec27[1] - fConst30;
			fRec27[0] = fRec27[1] + fConst52 * fTemp9;
			float fRec28 = fConst51 * fTemp9;
			float fTemp10 = fRec28 - fRec25[1];
			fRec25[0] = fRec25[1] + fConst55 * fTemp10;
			float fRec26 = fRec25[1] + fConst54 * fTemp10;
			float fTemp11 = fRec21[1] + fSlow5 * (fSlow21 * fRec26 + fSlow10 * (fRec22[1] + fSlow9 * fRec23[1]));
			float fTemp12 = fSlow24 * fTemp11;
			float fTemp13 = fSlow9 * (fRec23[1] + fSlow28 * (fSlow16 * fRec26 - fSlow27 * fTemp11 - fSlow26 * fTemp11));
			fRec21[0] = 2.0f * (fRec21[1] + fSlow9 * (fTemp13 + fSlow25 * fRec26 + fRec22[1] - fTemp12)) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] + fTemp13) - fRec22[1];
			fRec23[0] = 2.0f * (fRec23[1] - fSlow29 * fTemp11) - fRec23[1];
			float fRec24 = fTemp12;
			float fTemp14 = tanhf(6.0f * fRec24 + 0.05f);
			float fTemp15 = fTemp14 - fRec19[1] - fConst28;
			fRec19[0] = fRec19[1] + fConst59 * fTemp15;
			float fRec20 = fConst57 * fTemp15;
			float fTemp16 = fTemp14 - fRec41[1] - fConst28;
			fRec41[0] = fRec41[1] + fConst59 * fTemp16;
			float fRec42 = fRec41[1] + fConst58 * fTemp16;
			float fTemp17 = fRec42 + fSlow30 * fRec20;
			float fTemp18 = fTemp17 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst61 * fTemp18;
			float fTemp19 = fRec15[1] + fConst60 * fTemp18;
			fRec16[0] = fRec16[1] + fConst62 * fTemp19;
			float fRec17 = fTemp19;
			float fRec18 = fRec16[1] + fConst26 * fTemp19;
			float fTemp20 = fTemp17 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp21 = fRec12[1] + fConst64 * fTemp20;
			fRec12[0] = 2.0f * fTemp21 - fRec12[1];
			float fTemp22 = fRec13[1] + fConst24 * fTemp21;
			fRec13[0] = 2.0f * fTemp22 - fRec13[1];
			float fRec14 = fConst63 * fTemp20 + fConst25 * (fConst25 * fTemp22 + fConst65 * fTemp21);
			float fTemp23 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp24 = fRec9[1] + fConst67 * fTemp23;
			fRec9[0] = 2.0f * fTemp24 - fRec9[1];
			float fTemp25 = fRec10[1] + fConst17 * fTemp24;
			fRec10[0] = 2.0f * fTemp25 - fRec10[1];
			float fRec11 = fConst66 * fTemp23 + fConst18 * (fConst18 * fTemp25 + fConst68 * fTemp24);
			float fTemp26 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp27 = fRec6[1] + fConst70 * fTemp26;
			fRec6[0] = 2.0f * fTemp27 - fRec6[1];
			float fTemp28 = fRec7[1] + fConst10 * fTemp27;
			fRec7[0] = 2.0f * fTemp28 - fRec7[1];
			float fRec8 = fConst69 * fTemp26 + fConst11 * (fConst11 * fTemp28 + fConst71 * fTemp27);
			float fTemp29 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst73 * fTemp29;
			float fTemp30 = fRec3[1] + fConst72 * fTemp29;
			fRec4[0] = fRec4[1] + fConst74 * fTemp30;
			float fRec5 = fRec4[1] + fConst1 * fTemp30;
			float fTemp31 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst76 * fTemp31;
			float fTemp32 = fRec0[1] + fConst75 * fTemp31;
			fRec1[0] = fRec1[1] + fConst74 * fTemp32;
			fRec2[IOTA0 & 127] = fRec1[1] + fConst1 * fTemp32;
			float fTemp33 = fSlow31 * (fRec2[IOTA0 & 127] + 0.6f * (fConst83 * fRec2[(IOTA0 - iConst82) & 127] + fConst81 * fRec2[(IOTA0 - iConst79) & 127]));
			output0[i0] = FAUSTFLOAT(fTemp33);
			output1[i0] = FAUSTFLOAT(fTemp33);
			fRec39[1] = fRec39[0];
			fVec0[1] = fVec0[0];
			fRec40[1] = fRec40[0];
			fRec37[1] = fRec37[0];
			fRec35[1] = fRec35[0];
			fRec33[1] = fRec33[0];
			fRec31[1] = fRec31[0];
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec25[1] = fRec25[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec19[1] = fRec19[0];
			fRec41[1] = fRec41[0];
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
dsp* makeFa_block()    { return new Fa_block(); }

/* link with : "" */
static float Fa_thrash_faustpower2_f(float value) {
	return value * value;
}
static float Fa_thrash_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_thrash : public dsp {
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
	float fConst32;
	float fConst33;
	float fConst34;
	float fRec39[2];
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fRec40[2];
	float fConst36;
	float fConst37;
	float fRec37[2];
	FAUSTFLOAT fHslider3;
	float fConst39;
	float fConst40;
	float fRec35[2];
	float fConst42;
	float fConst43;
	float fRec33[2];
	float fConst44;
	float fConst45;
	float fRec31[2];
	float fConst47;
	float fConst48;
	float fRec29[2];
	float fConst50;
	float fConst51;
	float fRec27[2];
	float fConst53;
	float fConst54;
	float fRec25[2];
	FAUSTFLOAT fHslider4;
	float fRec21[2];
	float fRec22[2];
	float fRec23[2];
	float fConst56;
	float fConst57;
	float fConst58;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fRec41[2];
	float fConst59;
	float fConst60;
	float fRec15[2];
	float fConst61;
	float fRec16[2];
	float fConst62;
	float fConst63;
	float fRec12[2];
	float fRec13[2];
	float fConst64;
	float fConst65;
	float fConst66;
	float fRec9[2];
	float fRec10[2];
	float fConst67;
	float fConst68;
	float fConst69;
	float fRec6[2];
	float fRec7[2];
	float fConst70;
	float fConst71;
	float fConst72;
	float fRec3[2];
	float fConst73;
	float fRec4[2];
	float fConst74;
	float fConst75;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[64];
	int iConst78;
	float fConst80;
	int iConst81;
	float fConst82;
	FAUSTFLOAT fHslider6;
 public:
	Fa_thrash() {}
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
		float fConst19 = std::max<float>(0.001f, std::min<float>(1.5e+02f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 753.98224f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = tanhf(0.05f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(0.25f);
		fConst31 = tanhf(-0.3f);
		fConst32 = tanhf(0.2f);
		fConst33 = std::exp(-(12.5f / fConst0));
		fConst34 = std::exp(-(1e+03f / fConst0));
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(816.8141f / fConst0, 1.5676547f)));
		fConst36 = std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst35 * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = 2.0f * fConst38 * fConst39;
		float fConst41 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst42 = fConst41 * std::min<float>(3.4028235e+38f, 1.0f / (fConst41 + 1.0f));
		fConst43 = 2.0f * fConst42;
		fConst44 = std::min<float>(3.4028235e+38f, 1.0f / (fConst26 + 1.0f));
		fConst45 = 2.0f * fConst26 * fConst44;
		float fConst46 = std::tan(std::max<float>(0.0f, std::min<float>(23561.945f / fConst0, 1.5676547f)));
		fConst47 = fConst46 * std::min<float>(3.4028235e+38f, 1.0f / (fConst46 + 1.0f));
		fConst48 = 2.0f * fConst47;
		float fConst49 = std::tan(std::max<float>(0.0f, std::min<float>(219.91148f / fConst0, 1.5676547f)));
		fConst50 = std::min<float>(3.4028235e+38f, 1.0f / (fConst49 + 1.0f));
		fConst51 = 2.0f * fConst49 * fConst50;
		float fConst52 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst53 = fConst52 * std::min<float>(3.4028235e+38f, 1.0f / (fConst52 + 1.0f));
		fConst54 = 2.0f * fConst53;
		float fConst55 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst56 = std::min<float>(3.4028235e+38f, 1.0f / (fConst55 + 1.0f));
		fConst57 = fConst55 * fConst56;
		fConst58 = 2.0f * fConst57;
		fConst59 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst60 = 2.0f * fConst59;
		fConst61 = 2.0f * fConst26;
		fConst62 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst63 = fConst24 * fConst62;
		fConst64 = 1194.9813f / fConst20;
		fConst65 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst66 = fConst17 * fConst65;
		fConst67 = 3015.929f / fConst13;
		fConst68 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst69 = fConst10 * fConst68;
		fConst70 = 27007.295f / fConst6;
		fConst71 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst72 = 2.0f * fConst71;
		fConst73 = 2.0f * fConst1;
		fConst74 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst75 = 2.0f * fConst74;
		float fConst76 = std::max<float>(0.0f, 0.00027f * fConst0);
		int iConst77 = int(std::min<float>(257.0f, fConst76));
		iConst78 = std::min<int>(257, std::max<int>(0, iConst77 + 1));
		float fConst79 = std::floor(fConst76);
		fConst80 = fConst76 - fConst79;
		iConst81 = std::min<int>(257, std::max<int>(0, iConst77));
		fConst82 = fConst79 + (1.0f - fConst76);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(0.12f);
		fHslider2 = FAUSTFLOAT(0.004f);
		fHslider3 = FAUSTFLOAT(3e+01f);
		fHslider4 = FAUSTFLOAT(0.75f);
		fHslider5 = FAUSTFLOAT(6.0f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec39[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec40[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec37[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec35[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec33[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec31[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec29[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec27[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec25[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec21[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec22[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec23[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec19[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec41[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec16[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec12[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec13[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec6[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec7[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec3[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec4[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec0[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec1[l26] = 0.0f;
		}
		IOTA0 = 0;
		for (int l27 = 0; l27 < 64; l27 = l27 + 1) {
			fRec2[l27] = 0.0f;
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
	virtual Fa_thrash* clone() {
		return new Fa_thrash();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Gate", &fHslider2, FAUSTFLOAT(0.004f), FAUSTFLOAT(0.0005f), FAUSTFLOAT(0.08f), FAUSTFLOAT(7.95e-05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider3, FAUSTFLOAT(3e+01f), FAUSTFLOAT(6.0f), FAUSTFLOAT(52.0f), FAUSTFLOAT(0.046f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.75f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Presence", &fHslider5, FAUSTFLOAT(6.0f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.018f));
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
		float fSlow3 = 2.5703124e-09f * fSlow0 - 2.5703126e-10f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -4.773438e-10f) + fSlow1 + 7.34375e-10f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 2.9448438e-06f * fSlow2;
		float fSlow7 = fSlow2 * (2.9448438e-05f * fSlow0 + -8.7317185e-06f - fSlow6) + 0.00011998125f * fSlow0 + 1.2916875e-05f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = 1.0f / float(fHslider2);
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.0250625f * fSlow0;
		float fSlow14 = 0.001175f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 6.25e-05f * fSlow15 + fSlow14 + fSlow13 + 0.00250625f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 9.1875e-07f * fSlow15 + fSlow2 * (3.0182812e-06f - fSlow6) + fSlow0 * (2.9448438e-05f * fSlow2 + 2.48125e-06f) + 2.48125e-07f;
		float fSlow21 = fSlow2 * (fSlow3 + 2.5703126e-10f) + fSlow15 * (fSlow1 + 7.34375e-10f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow17 * (fSlow20 + fConst29 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.01726875f;
		float fSlow23 = Fa_thrash_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow18 * fSlow23 * (fSlow22 + fConst29 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst29 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst29 * fSlow7 * Fa_thrash_faustpower2_f(fSlow4) * fSlow5 * Fa_thrash_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.6896552f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -8.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec39[1]) ? fConst34 : fConst33);
			fRec39[0] = fTemp1 * (1.0f - fTemp2) + fRec39[1] * fTemp2;
			float fTemp3 = Fa_thrash_faustpower2_f(std::min<float>(1.0f, fSlow11 * fRec39[0]));
			fVec0[0] = fTemp3;
			fRec40[0] = 0.98f * (fRec40[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp3));
			float fTemp4 = 0.5f * fTemp0 * (fRec40[0] + fTemp3) - fRec37[1];
			fRec37[0] = fRec37[1] + fConst37 * fTemp4;
			float fRec38 = fConst36 * fTemp4;
			float fTemp5 = tanhf(fSlow12 * fRec38 + 0.2f) - fRec35[1] - fConst32;
			fRec35[0] = fRec35[1] + fConst40 * fTemp5;
			float fRec36 = fConst39 * fTemp5;
			float fTemp6 = fRec36 - fRec33[1];
			fRec33[0] = fRec33[1] + fConst43 * fTemp6;
			float fRec34 = fRec33[1] + fConst42 * fTemp6;
			float fTemp7 = tanhf(4.0f * fRec34 + -0.3f) - fRec31[1] - fConst31;
			fRec31[0] = fRec31[1] + fConst45 * fTemp7;
			float fRec32 = fConst44 * fTemp7;
			float fTemp8 = fRec32 - fRec29[1];
			fRec29[0] = fRec29[1] + fConst48 * fTemp8;
			float fRec30 = fRec29[1] + fConst47 * fTemp8;
			float fTemp9 = tanhf(4.0f * fRec30 + 0.25f) - fRec27[1] - fConst30;
			fRec27[0] = fRec27[1] + fConst51 * fTemp9;
			float fRec28 = fConst50 * fTemp9;
			float fTemp10 = fRec28 - fRec25[1];
			fRec25[0] = fRec25[1] + fConst54 * fTemp10;
			float fRec26 = fRec25[1] + fConst53 * fTemp10;
			float fTemp11 = fRec21[1] + fSlow5 * (fSlow21 * fRec26 + fSlow10 * (fRec22[1] + fSlow9 * fRec23[1]));
			float fTemp12 = fSlow24 * fTemp11;
			float fTemp13 = fSlow9 * (fRec23[1] + fSlow28 * (fSlow16 * fRec26 - fSlow27 * fTemp11 - fSlow26 * fTemp11));
			fRec21[0] = 2.0f * (fRec21[1] + fSlow9 * (fTemp13 + fSlow25 * fRec26 + fRec22[1] - fTemp12)) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] + fTemp13) - fRec22[1];
			fRec23[0] = 2.0f * (fRec23[1] - fSlow29 * fTemp11) - fRec23[1];
			float fRec24 = fTemp12;
			float fTemp14 = tanhf(6.0f * fRec24 + 0.05f);
			float fTemp15 = fTemp14 - fRec19[1] - fConst28;
			fRec19[0] = fRec19[1] + fConst58 * fTemp15;
			float fRec20 = fConst56 * fTemp15;
			float fTemp16 = fTemp14 - fRec41[1] - fConst28;
			fRec41[0] = fRec41[1] + fConst58 * fTemp16;
			float fRec42 = fRec41[1] + fConst57 * fTemp16;
			float fTemp17 = fRec42 + fSlow30 * fRec20;
			float fTemp18 = fTemp17 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst60 * fTemp18;
			float fTemp19 = fRec15[1] + fConst59 * fTemp18;
			fRec16[0] = fRec16[1] + fConst61 * fTemp19;
			float fRec17 = fTemp19;
			float fRec18 = fRec16[1] + fConst26 * fTemp19;
			float fTemp20 = fTemp17 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp21 = fRec12[1] + fConst63 * fTemp20;
			fRec12[0] = 2.0f * fTemp21 - fRec12[1];
			float fTemp22 = fRec13[1] + fConst24 * fTemp21;
			fRec13[0] = 2.0f * fTemp22 - fRec13[1];
			float fRec14 = fConst62 * fTemp20 + fConst25 * (fConst25 * fTemp22 + fConst64 * fTemp21);
			float fTemp23 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp24 = fRec9[1] + fConst66 * fTemp23;
			fRec9[0] = 2.0f * fTemp24 - fRec9[1];
			float fTemp25 = fRec10[1] + fConst17 * fTemp24;
			fRec10[0] = 2.0f * fTemp25 - fRec10[1];
			float fRec11 = fConst65 * fTemp23 + fConst18 * (fConst18 * fTemp25 + fConst67 * fTemp24);
			float fTemp26 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp27 = fRec6[1] + fConst69 * fTemp26;
			fRec6[0] = 2.0f * fTemp27 - fRec6[1];
			float fTemp28 = fRec7[1] + fConst10 * fTemp27;
			fRec7[0] = 2.0f * fTemp28 - fRec7[1];
			float fRec8 = fConst68 * fTemp26 + fConst11 * (fConst11 * fTemp28 + fConst70 * fTemp27);
			float fTemp29 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst72 * fTemp29;
			float fTemp30 = fRec3[1] + fConst71 * fTemp29;
			fRec4[0] = fRec4[1] + fConst73 * fTemp30;
			float fRec5 = fRec4[1] + fConst1 * fTemp30;
			float fTemp31 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst75 * fTemp31;
			float fTemp32 = fRec0[1] + fConst74 * fTemp31;
			fRec1[0] = fRec1[1] + fConst73 * fTemp32;
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp32;
			float fTemp33 = fSlow31 * (fRec2[IOTA0 & 63] + 0.45f * (fConst82 * fRec2[(IOTA0 - iConst81) & 63] + fConst80 * fRec2[(IOTA0 - iConst78) & 63]));
			output0[i0] = FAUSTFLOAT(fTemp33);
			output1[i0] = FAUSTFLOAT(fTemp33);
			fRec39[1] = fRec39[0];
			fVec0[1] = fVec0[0];
			fRec40[1] = fRec40[0];
			fRec37[1] = fRec37[0];
			fRec35[1] = fRec35[0];
			fRec33[1] = fRec33[0];
			fRec31[1] = fRec31[0];
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec25[1] = fRec25[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec19[1] = fRec19[0];
			fRec41[1] = fRec41[0];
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
dsp* makeFa_thrash()    { return new Fa_thrash(); }

/* link with : "" */
static float Fa_swed_faustpower2_f(float value) {
	return value * value;
}
static float Fa_swed_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_swed : public dsp {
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
	float fConst32;
	float fConst35;
	float fConst36;
	float fConst37;
	float fConst38;
	float fConst39;
	float fConst40;
	float fConst41;
	float fRec42[2];
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fRec43[2];
	float fConst43;
	float fConst44;
	float fRec40[2];
	FAUSTFLOAT fHslider3;
	float fConst46;
	float fConst47;
	float fRec38[2];
	float fConst49;
	float fConst50;
	float fRec36[2];
	float fConst51;
	float fConst52;
	float fRec34[2];
	float fConst54;
	float fConst55;
	float fRec32[2];
	float fConst57;
	float fConst58;
	float fRec30[2];
	float fConst60;
	float fConst61;
	float fRec28[2];
	float fConst62;
	float fConst63;
	float fRec25[2];
	float fRec26[2];
	float fConst64;
	FAUSTFLOAT fHslider4;
	float fRec21[2];
	float fRec22[2];
	float fRec23[2];
	float fConst66;
	float fConst67;
	float fConst68;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fRec44[2];
	float fConst69;
	float fConst70;
	float fRec15[2];
	float fConst71;
	float fRec16[2];
	float fConst72;
	float fConst73;
	float fRec12[2];
	float fRec13[2];
	float fConst74;
	float fConst75;
	float fConst76;
	float fRec9[2];
	float fRec10[2];
	float fConst77;
	float fConst78;
	float fConst79;
	float fRec6[2];
	float fRec7[2];
	float fConst80;
	float fConst81;
	float fConst82;
	float fRec3[2];
	float fConst83;
	float fRec4[2];
	float fConst84;
	float fConst85;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[64];
	int iConst88;
	float fConst90;
	int iConst91;
	float fConst92;
	FAUSTFLOAT fHslider6;
 public:
	Fa_swed() {}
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
		float fConst19 = std::max<float>(0.001f, std::min<float>(1.5e+02f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 753.98224f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = tanhf(0.05f);
		fConst29 = 0.5f / fConst0;
		float fConst30 = std::max<float>(0.001f, std::min<float>(1.2e+03f, fConst4)) / fConst0;
		float fConst31 = fConst0 * std::sin(6.2831855f * fConst30);
		fConst32 = 5654.8667f / fConst31;
		float fConst33 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst30, 1.5676547f)));
		float fConst34 = std::max<float>(std::fabs(fConst32), 1.0f);
		fConst35 = fConst34 * fConst33;
		fConst36 = 1.0f / fConst34;
		fConst37 = tanhf(0.25f);
		fConst38 = tanhf(-0.3f);
		fConst39 = tanhf(0.2f);
		fConst40 = std::exp(-(12.5f / fConst0));
		fConst41 = std::exp(-(1e+03f / fConst0));
		float fConst42 = std::tan(std::max<float>(0.0f, std::min<float>(471.2389f / fConst0, 1.5676547f)));
		fConst43 = std::min<float>(3.4028235e+38f, 1.0f / (fConst42 + 1.0f));
		fConst44 = 2.0f * fConst42 * fConst43;
		float fConst45 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst46 = std::min<float>(3.4028235e+38f, 1.0f / (fConst45 + 1.0f));
		fConst47 = 2.0f * fConst45 * fConst46;
		float fConst48 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst49 = fConst48 * std::min<float>(3.4028235e+38f, 1.0f / (fConst48 + 1.0f));
		fConst50 = 2.0f * fConst49;
		fConst51 = std::min<float>(3.4028235e+38f, 1.0f / (fConst26 + 1.0f));
		fConst52 = 2.0f * fConst26 * fConst51;
		float fConst53 = std::tan(std::max<float>(0.0f, std::min<float>(23561.945f / fConst0, 1.5676547f)));
		fConst54 = fConst53 * std::min<float>(3.4028235e+38f, 1.0f / (fConst53 + 1.0f));
		fConst55 = 2.0f * fConst54;
		float fConst56 = std::tan(std::max<float>(0.0f, std::min<float>(219.91148f / fConst0, 1.5676547f)));
		fConst57 = std::min<float>(3.4028235e+38f, 1.0f / (fConst56 + 1.0f));
		fConst58 = 2.0f * fConst56 * fConst57;
		float fConst59 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst60 = fConst59 * std::min<float>(3.4028235e+38f, 1.0f / (fConst59 + 1.0f));
		fConst61 = 2.0f * fConst60;
		fConst62 = std::min<float>(3.4028235e+38f, 1.0f / (fConst33 * (fConst32 + fConst33) + 1.0f));
		fConst63 = fConst35 * fConst62;
		fConst64 = 15937.58f / fConst31;
		float fConst65 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst66 = std::min<float>(3.4028235e+38f, 1.0f / (fConst65 + 1.0f));
		fConst67 = fConst65 * fConst66;
		fConst68 = 2.0f * fConst67;
		fConst69 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst70 = 2.0f * fConst69;
		fConst71 = 2.0f * fConst26;
		fConst72 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst73 = fConst24 * fConst72;
		fConst74 = 1194.9813f / fConst20;
		fConst75 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst76 = fConst17 * fConst75;
		fConst77 = 3015.929f / fConst13;
		fConst78 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst79 = fConst10 * fConst78;
		fConst80 = 27007.295f / fConst6;
		fConst81 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst82 = 2.0f * fConst81;
		fConst83 = 2.0f * fConst1;
		fConst84 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst85 = 2.0f * fConst84;
		float fConst86 = std::max<float>(0.0f, 0.00027f * fConst0);
		int iConst87 = int(std::min<float>(257.0f, fConst86));
		iConst88 = std::min<int>(257, std::max<int>(0, iConst87 + 1));
		float fConst89 = std::floor(fConst86);
		fConst90 = fConst86 - fConst89;
		iConst91 = std::min<int>(257, std::max<int>(0, iConst87));
		fConst92 = fConst89 + (1.0f - fConst86);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.45f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.004f);
		fHslider3 = FAUSTFLOAT(36.0f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(4.0f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec42[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec43[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec40[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec38[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec36[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec34[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec32[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec30[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec28[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec25[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec26[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec21[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec22[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec23[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec19[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec44[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec15[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec16[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec12[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec13[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec9[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec10[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec6[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec7[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec3[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec4[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec0[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec1[l28] = 0.0f;
		}
		IOTA0 = 0;
		for (int l29 = 0; l29 < 64; l29 = l29 + 1) {
			fRec2[l29] = 0.0f;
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
	virtual Fa_swed* clone() {
		return new Fa_swed();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Gate", &fHslider2, FAUSTFLOAT(0.004f), FAUSTFLOAT(0.0005f), FAUSTFLOAT(0.08f), FAUSTFLOAT(7.95e-05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider3, FAUSTFLOAT(36.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(58.0f), FAUSTFLOAT(0.052f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Presence", &fHslider5, FAUSTFLOAT(4.0f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.018f));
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
		float fSlow1 = 1.6515048e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.2661536e-09f * fSlow0 - 2.7855381e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -8.477725e-12f) + fSlow1 + 3.6333107e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 2.3926057e-07f * fSlow2;
		float fSlow7 = fSlow2 * (1.087548e-05f * fSlow0 + -6.207784e-08f - fSlow6) + 1.892924e-05f * fSlow0 + 5.6658007e-07f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = 1.0f / float(fHslider2);
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.02247f * fSlow0;
		float fSlow14 = 0.000484f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 0.0001034f * fSlow15 + fSlow14 + fSlow13 + 0.00049434f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 1.501368e-07f * fSlow15 + fSlow2 * (2.8930617e-07f - fSlow6) + fSlow0 * (1.087548e-05f * fSlow2 + 2.95724e-06f) + 6.505928e-08f;
		float fSlow21 = fSlow2 * (fSlow3 + 2.7855381e-11f) + fSlow15 * (fSlow1 + 3.6333107e-11f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow17 * (fSlow20 + fConst29 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.00204974f;
		float fSlow23 = Fa_swed_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow18 * fSlow23 * (fSlow22 + fConst29 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst29 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst29 * fSlow7 * Fa_swed_faustpower2_f(fSlow4) * fSlow5 * Fa_swed_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.6896552f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -8.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec42[1]) ? fConst41 : fConst40);
			fRec42[0] = fTemp1 * (1.0f - fTemp2) + fRec42[1] * fTemp2;
			float fTemp3 = Fa_swed_faustpower2_f(std::min<float>(1.0f, fSlow11 * fRec42[0]));
			fVec0[0] = fTemp3;
			fRec43[0] = 0.98f * (fRec43[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp3));
			float fTemp4 = 0.5f * fTemp0 * (fRec43[0] + fTemp3) - fRec40[1];
			fRec40[0] = fRec40[1] + fConst44 * fTemp4;
			float fRec41 = fConst43 * fTemp4;
			float fTemp5 = tanhf(fSlow12 * fRec41 + 0.2f) - fRec38[1] - fConst39;
			fRec38[0] = fRec38[1] + fConst47 * fTemp5;
			float fRec39 = fConst46 * fTemp5;
			float fTemp6 = fRec39 - fRec36[1];
			fRec36[0] = fRec36[1] + fConst50 * fTemp6;
			float fRec37 = fRec36[1] + fConst49 * fTemp6;
			float fTemp7 = tanhf(5.0f * fRec37 + -0.3f) - fRec34[1] - fConst38;
			fRec34[0] = fRec34[1] + fConst52 * fTemp7;
			float fRec35 = fConst51 * fTemp7;
			float fTemp8 = fRec35 - fRec32[1];
			fRec32[0] = fRec32[1] + fConst55 * fTemp8;
			float fRec33 = fRec32[1] + fConst54 * fTemp8;
			float fTemp9 = tanhf(5.0f * fRec33 + 0.25f) - fRec30[1] - fConst37;
			fRec30[0] = fRec30[1] + fConst58 * fTemp9;
			float fRec31 = fConst57 * fTemp9;
			float fTemp10 = fRec31 - fRec28[1];
			fRec28[0] = fRec28[1] + fConst61 * fTemp10;
			float fRec29 = fRec28[1] + fConst60 * fTemp10;
			float fTemp11 = fRec29 - fConst36 * (fConst36 * (fConst35 * fRec25[1] + fRec26[1]) + fConst32 * fRec25[1]);
			float fTemp12 = fRec25[1] + fConst63 * fTemp11;
			fRec25[0] = 2.0f * fTemp12 - fRec25[1];
			float fTemp13 = fRec26[1] + fConst35 * fTemp12;
			fRec26[0] = 2.0f * fTemp13 - fRec26[1];
			float fRec27 = fConst62 * fTemp11 + fConst36 * (fConst36 * fTemp13 + fConst64 * fTemp12);
			float fTemp14 = fRec21[1] + fSlow5 * (fSlow21 * fRec27 + fSlow10 * (fRec22[1] + fSlow9 * fRec23[1]));
			float fTemp15 = fSlow24 * fTemp14;
			float fTemp16 = fSlow9 * (fRec23[1] + fSlow28 * (fSlow16 * fRec27 - fSlow27 * fTemp14 - fSlow26 * fTemp14));
			fRec21[0] = 2.0f * (fRec21[1] + fSlow9 * (fTemp16 + fSlow25 * fRec27 + fRec22[1] - fTemp15)) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] + fTemp16) - fRec22[1];
			fRec23[0] = 2.0f * (fRec23[1] - fSlow29 * fTemp14) - fRec23[1];
			float fRec24 = fTemp15;
			float fTemp17 = tanhf(6.0f * fRec24 + 0.05f);
			float fTemp18 = fTemp17 - fRec19[1] - fConst28;
			fRec19[0] = fRec19[1] + fConst68 * fTemp18;
			float fRec20 = fConst66 * fTemp18;
			float fTemp19 = fTemp17 - fRec44[1] - fConst28;
			fRec44[0] = fRec44[1] + fConst68 * fTemp19;
			float fRec45 = fRec44[1] + fConst67 * fTemp19;
			float fTemp20 = fRec45 + fSlow30 * fRec20;
			float fTemp21 = fTemp20 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst70 * fTemp21;
			float fTemp22 = fRec15[1] + fConst69 * fTemp21;
			fRec16[0] = fRec16[1] + fConst71 * fTemp22;
			float fRec17 = fTemp22;
			float fRec18 = fRec16[1] + fConst26 * fTemp22;
			float fTemp23 = fTemp20 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp24 = fRec12[1] + fConst73 * fTemp23;
			fRec12[0] = 2.0f * fTemp24 - fRec12[1];
			float fTemp25 = fRec13[1] + fConst24 * fTemp24;
			fRec13[0] = 2.0f * fTemp25 - fRec13[1];
			float fRec14 = fConst72 * fTemp23 + fConst25 * (fConst25 * fTemp25 + fConst74 * fTemp24);
			float fTemp26 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp27 = fRec9[1] + fConst76 * fTemp26;
			fRec9[0] = 2.0f * fTemp27 - fRec9[1];
			float fTemp28 = fRec10[1] + fConst17 * fTemp27;
			fRec10[0] = 2.0f * fTemp28 - fRec10[1];
			float fRec11 = fConst75 * fTemp26 + fConst18 * (fConst18 * fTemp28 + fConst77 * fTemp27);
			float fTemp29 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp30 = fRec6[1] + fConst79 * fTemp29;
			fRec6[0] = 2.0f * fTemp30 - fRec6[1];
			float fTemp31 = fRec7[1] + fConst10 * fTemp30;
			fRec7[0] = 2.0f * fTemp31 - fRec7[1];
			float fRec8 = fConst78 * fTemp29 + fConst11 * (fConst11 * fTemp31 + fConst80 * fTemp30);
			float fTemp32 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst82 * fTemp32;
			float fTemp33 = fRec3[1] + fConst81 * fTemp32;
			fRec4[0] = fRec4[1] + fConst83 * fTemp33;
			float fRec5 = fRec4[1] + fConst1 * fTemp33;
			float fTemp34 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst85 * fTemp34;
			float fTemp35 = fRec0[1] + fConst84 * fTemp34;
			fRec1[0] = fRec1[1] + fConst83 * fTemp35;
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp35;
			float fTemp36 = fSlow31 * (fRec2[IOTA0 & 63] + 0.45f * (fConst92 * fRec2[(IOTA0 - iConst91) & 63] + fConst90 * fRec2[(IOTA0 - iConst88) & 63]));
			output0[i0] = FAUSTFLOAT(fTemp36);
			output1[i0] = FAUSTFLOAT(fTemp36);
			fRec42[1] = fRec42[0];
			fVec0[1] = fVec0[0];
			fRec43[1] = fRec43[0];
			fRec40[1] = fRec40[0];
			fRec38[1] = fRec38[0];
			fRec36[1] = fRec36[0];
			fRec34[1] = fRec34[0];
			fRec32[1] = fRec32[0];
			fRec30[1] = fRec30[0];
			fRec28[1] = fRec28[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec19[1] = fRec19[0];
			fRec44[1] = fRec44[0];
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
dsp* makeFa_swed()    { return new Fa_swed(); }

/* link with : "" */
static float Fa_modernd_faustpower2_f(float value) {
	return value * value;
}
static float Fa_modernd_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_modernd : public dsp {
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
	float fConst32;
	float fConst33;
	float fConst34;
	float fRec39[2];
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fRec40[2];
	float fConst36;
	float fConst37;
	float fRec37[2];
	FAUSTFLOAT fHslider3;
	float fConst39;
	float fConst40;
	float fRec35[2];
	float fConst42;
	float fConst43;
	float fRec33[2];
	float fConst45;
	float fConst46;
	float fRec31[2];
	float fConst48;
	float fConst49;
	float fRec29[2];
	float fConst51;
	float fConst52;
	float fRec27[2];
	float fConst54;
	float fConst55;
	float fRec25[2];
	FAUSTFLOAT fHslider4;
	float fRec21[2];
	float fRec22[2];
	float fRec23[2];
	float fConst57;
	float fConst58;
	float fConst59;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fRec41[2];
	float fConst60;
	float fConst61;
	float fRec15[2];
	float fConst62;
	float fRec16[2];
	float fConst63;
	float fConst64;
	float fRec12[2];
	float fRec13[2];
	float fConst65;
	float fConst66;
	float fConst67;
	float fRec9[2];
	float fRec10[2];
	float fConst68;
	float fConst69;
	float fConst70;
	float fRec6[2];
	float fRec7[2];
	float fConst71;
	float fConst72;
	float fConst73;
	float fRec3[2];
	float fConst74;
	float fRec4[2];
	float fConst75;
	float fConst76;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[128];
	int iConst79;
	float fConst81;
	int iConst82;
	float fConst83;
	FAUSTFLOAT fHslider6;
 public:
	Fa_modernd() {}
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
		fConst28 = tanhf(0.05f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(0.25f);
		fConst31 = tanhf(-0.3f);
		fConst32 = tanhf(0.2f);
		fConst33 = std::exp(-(12.5f / fConst0));
		fConst34 = std::exp(-(1e+03f / fConst0));
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(1005.30963f / fConst0, 1.5676547f)));
		fConst36 = std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst35 * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = 2.0f * fConst38 * fConst39;
		float fConst41 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst42 = fConst41 * std::min<float>(3.4028235e+38f, 1.0f / (fConst41 + 1.0f));
		fConst43 = 2.0f * fConst42;
		float fConst44 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst45 = std::min<float>(3.4028235e+38f, 1.0f / (fConst44 + 1.0f));
		fConst46 = 2.0f * fConst44 * fConst45;
		float fConst47 = std::tan(std::max<float>(0.0f, std::min<float>(23561.945f / fConst0, 1.5676547f)));
		fConst48 = fConst47 * std::min<float>(3.4028235e+38f, 1.0f / (fConst47 + 1.0f));
		fConst49 = 2.0f * fConst48;
		float fConst50 = std::tan(std::max<float>(0.0f, std::min<float>(219.91148f / fConst0, 1.5676547f)));
		fConst51 = std::min<float>(3.4028235e+38f, 1.0f / (fConst50 + 1.0f));
		fConst52 = 2.0f * fConst50 * fConst51;
		float fConst53 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst54 = fConst53 * std::min<float>(3.4028235e+38f, 1.0f / (fConst53 + 1.0f));
		fConst55 = 2.0f * fConst54;
		float fConst56 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst57 = std::min<float>(3.4028235e+38f, 1.0f / (fConst56 + 1.0f));
		fConst58 = fConst56 * fConst57;
		fConst59 = 2.0f * fConst58;
		fConst60 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst61 = 2.0f * fConst60;
		fConst62 = 2.0f * fConst26;
		fConst63 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst64 = fConst24 * fConst63;
		fConst65 = 1316.3433f / fConst20;
		fConst66 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst67 = fConst17 * fConst66;
		fConst68 = 2544.69f / fConst13;
		fConst69 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst70 = fConst10 * fConst69;
		fConst71 = 18100.68f / fConst6;
		fConst72 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst73 = 2.0f * fConst72;
		fConst74 = 2.0f * fConst1;
		fConst75 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst76 = 2.0f * fConst75;
		float fConst77 = std::max<float>(0.0f, 0.00034f * fConst0);
		int iConst78 = int(std::min<float>(257.0f, fConst77));
		iConst79 = std::min<int>(257, std::max<int>(0, iConst78 + 1));
		float fConst80 = std::floor(fConst77);
		fConst81 = fConst77 - fConst80;
		iConst82 = std::min<int>(257, std::max<int>(0, iConst78));
		fConst83 = fConst80 + (1.0f - fConst77);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.45f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.012f);
		fHslider3 = FAUSTFLOAT(34.0f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(4.0f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec39[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec40[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec37[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec35[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec33[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec31[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec29[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec27[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec25[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec21[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec22[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec23[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec19[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec41[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec16[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec12[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec13[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec6[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec7[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec3[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec4[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec0[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec1[l26] = 0.0f;
		}
		IOTA0 = 0;
		for (int l27 = 0; l27 < 128; l27 = l27 + 1) {
			fRec2[l27] = 0.0f;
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
	virtual Fa_modernd* clone() {
		return new Fa_modernd();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Gate", &fHslider2, FAUSTFLOAT(0.012f), FAUSTFLOAT(0.0005f), FAUSTFLOAT(0.08f), FAUSTFLOAT(7.95e-05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider3, FAUSTFLOAT(34.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(56.0f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Presence", &fHslider5, FAUSTFLOAT(4.0f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.018f));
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
		float fSlow1 = 1.977525e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.5406083e-09f * fSlow0 - 5.0840075e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -1.4418251e-11f) + fSlow1 + 6.5258327e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 7.7900523e-07f * fSlow2;
		float fSlow7 = fSlow2 * (2.360622e-05f * fSlow0 + -3.2220473e-07f - fSlow6) + 3.747564e-05f * fSlow0 + 1.4106062e-06f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = 1.0f / float(fHslider2);
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.01522f * fSlow0;
		float fSlow14 = 0.001551f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 5.5e-05f * fSlow15 + fSlow14 + fSlow13 + 0.00050226f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 1.7391e-07f * fSlow15 + fSlow2 * (8.6431027e-07f - fSlow6) + fSlow0 * (2.360622e-05f * fSlow2 + 1.52064e-06f) + 5.018112e-08f;
		float fSlow21 = fSlow2 * (fSlow3 + 5.0840075e-11f) + fSlow15 * (fSlow1 + 6.5258327e-11f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow17 * (fSlow20 + fConst29 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.00371926f;
		float fSlow23 = Fa_modernd_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow18 * fSlow23 * (fSlow22 + fConst29 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst29 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst29 * fSlow7 * Fa_modernd_faustpower2_f(fSlow4) * fSlow5 * Fa_modernd_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.625f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -8.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec39[1]) ? fConst34 : fConst33);
			fRec39[0] = fTemp1 * (1.0f - fTemp2) + fRec39[1] * fTemp2;
			float fTemp3 = Fa_modernd_faustpower2_f(std::min<float>(1.0f, fSlow11 * fRec39[0]));
			fVec0[0] = fTemp3;
			fRec40[0] = 0.98f * (fRec40[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp3));
			float fTemp4 = 0.5f * fTemp0 * (fRec40[0] + fTemp3) - fRec37[1];
			fRec37[0] = fRec37[1] + fConst37 * fTemp4;
			float fRec38 = fConst36 * fTemp4;
			float fTemp5 = tanhf(fSlow12 * fRec38 + 0.2f) - fRec35[1] - fConst32;
			fRec35[0] = fRec35[1] + fConst40 * fTemp5;
			float fRec36 = fConst39 * fTemp5;
			float fTemp6 = fRec36 - fRec33[1];
			fRec33[0] = fRec33[1] + fConst43 * fTemp6;
			float fRec34 = fRec33[1] + fConst42 * fTemp6;
			float fTemp7 = tanhf(5.0f * fRec34 + -0.3f) - fRec31[1] - fConst31;
			fRec31[0] = fRec31[1] + fConst46 * fTemp7;
			float fRec32 = fConst45 * fTemp7;
			float fTemp8 = fRec32 - fRec29[1];
			fRec29[0] = fRec29[1] + fConst49 * fTemp8;
			float fRec30 = fRec29[1] + fConst48 * fTemp8;
			float fTemp9 = tanhf(5.0f * fRec30 + 0.25f) - fRec27[1] - fConst30;
			fRec27[0] = fRec27[1] + fConst52 * fTemp9;
			float fRec28 = fConst51 * fTemp9;
			float fTemp10 = fRec28 - fRec25[1];
			fRec25[0] = fRec25[1] + fConst55 * fTemp10;
			float fRec26 = fRec25[1] + fConst54 * fTemp10;
			float fTemp11 = fRec21[1] + fSlow5 * (fSlow21 * fRec26 + fSlow10 * (fRec22[1] + fSlow9 * fRec23[1]));
			float fTemp12 = fSlow24 * fTemp11;
			float fTemp13 = fSlow9 * (fRec23[1] + fSlow28 * (fSlow16 * fRec26 - fSlow27 * fTemp11 - fSlow26 * fTemp11));
			fRec21[0] = 2.0f * (fRec21[1] + fSlow9 * (fTemp13 + fSlow25 * fRec26 + fRec22[1] - fTemp12)) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] + fTemp13) - fRec22[1];
			fRec23[0] = 2.0f * (fRec23[1] - fSlow29 * fTemp11) - fRec23[1];
			float fRec24 = fTemp12;
			float fTemp14 = tanhf(6.0f * fRec24 + 0.05f);
			float fTemp15 = fTemp14 - fRec19[1] - fConst28;
			fRec19[0] = fRec19[1] + fConst59 * fTemp15;
			float fRec20 = fConst57 * fTemp15;
			float fTemp16 = fTemp14 - fRec41[1] - fConst28;
			fRec41[0] = fRec41[1] + fConst59 * fTemp16;
			float fRec42 = fRec41[1] + fConst58 * fTemp16;
			float fTemp17 = fRec42 + fSlow30 * fRec20;
			float fTemp18 = fTemp17 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst61 * fTemp18;
			float fTemp19 = fRec15[1] + fConst60 * fTemp18;
			fRec16[0] = fRec16[1] + fConst62 * fTemp19;
			float fRec17 = fTemp19;
			float fRec18 = fRec16[1] + fConst26 * fTemp19;
			float fTemp20 = fTemp17 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp21 = fRec12[1] + fConst64 * fTemp20;
			fRec12[0] = 2.0f * fTemp21 - fRec12[1];
			float fTemp22 = fRec13[1] + fConst24 * fTemp21;
			fRec13[0] = 2.0f * fTemp22 - fRec13[1];
			float fRec14 = fConst63 * fTemp20 + fConst25 * (fConst25 * fTemp22 + fConst65 * fTemp21);
			float fTemp23 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp24 = fRec9[1] + fConst67 * fTemp23;
			fRec9[0] = 2.0f * fTemp24 - fRec9[1];
			float fTemp25 = fRec10[1] + fConst17 * fTemp24;
			fRec10[0] = 2.0f * fTemp25 - fRec10[1];
			float fRec11 = fConst66 * fTemp23 + fConst18 * (fConst18 * fTemp25 + fConst68 * fTemp24);
			float fTemp26 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp27 = fRec6[1] + fConst70 * fTemp26;
			fRec6[0] = 2.0f * fTemp27 - fRec6[1];
			float fTemp28 = fRec7[1] + fConst10 * fTemp27;
			fRec7[0] = 2.0f * fTemp28 - fRec7[1];
			float fRec8 = fConst69 * fTemp26 + fConst11 * (fConst11 * fTemp28 + fConst71 * fTemp27);
			float fTemp29 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst73 * fTemp29;
			float fTemp30 = fRec3[1] + fConst72 * fTemp29;
			fRec4[0] = fRec4[1] + fConst74 * fTemp30;
			float fRec5 = fRec4[1] + fConst1 * fTemp30;
			float fTemp31 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst76 * fTemp31;
			float fTemp32 = fRec0[1] + fConst75 * fTemp31;
			fRec1[0] = fRec1[1] + fConst74 * fTemp32;
			fRec2[IOTA0 & 127] = fRec1[1] + fConst1 * fTemp32;
			float fTemp33 = fSlow31 * (fRec2[IOTA0 & 127] + 0.6f * (fConst83 * fRec2[(IOTA0 - iConst82) & 127] + fConst81 * fRec2[(IOTA0 - iConst79) & 127]));
			output0[i0] = FAUSTFLOAT(fTemp33);
			output1[i0] = FAUSTFLOAT(fTemp33);
			fRec39[1] = fRec39[0];
			fVec0[1] = fVec0[0];
			fRec40[1] = fRec40[0];
			fRec37[1] = fRec37[0];
			fRec35[1] = fRec35[0];
			fRec33[1] = fRec33[0];
			fRec31[1] = fRec31[0];
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec25[1] = fRec25[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec19[1] = fRec19[0];
			fRec41[1] = fRec41[0];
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
dsp* makeFa_modernd()    { return new Fa_modernd(); }

/* link with : "" */
static float Fa_doomst_faustpower2_f(float value) {
	return value * value;
}
static float Fa_doomst_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_doomst : public dsp {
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
	float fConst32;
	float fConst33;
	float fConst34;
	float fRec39[2];
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fRec40[2];
	float fConst36;
	float fConst37;
	float fRec37[2];
	FAUSTFLOAT fHslider3;
	float fConst39;
	float fConst40;
	float fRec35[2];
	float fConst42;
	float fConst43;
	float fRec33[2];
	float fConst45;
	float fConst46;
	float fRec31[2];
	float fConst48;
	float fConst49;
	float fRec29[2];
	float fConst51;
	float fConst52;
	float fRec27[2];
	float fConst54;
	float fConst55;
	float fRec25[2];
	FAUSTFLOAT fHslider4;
	float fRec21[2];
	float fRec22[2];
	float fRec23[2];
	float fConst57;
	float fConst58;
	float fConst59;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fRec41[2];
	float fConst60;
	float fConst61;
	float fRec15[2];
	float fConst62;
	float fRec16[2];
	float fConst63;
	float fConst64;
	float fRec12[2];
	float fRec13[2];
	float fConst65;
	float fConst66;
	float fConst67;
	float fRec9[2];
	float fRec10[2];
	float fConst68;
	float fConst69;
	float fConst70;
	float fRec6[2];
	float fRec7[2];
	float fConst71;
	float fConst72;
	float fConst73;
	float fRec3[2];
	float fConst74;
	float fRec4[2];
	float fConst75;
	float fConst76;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[128];
	int iConst79;
	float fConst81;
	int iConst82;
	float fConst83;
	FAUSTFLOAT fHslider6;
 public:
	Fa_doomst() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(11309.733f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(2.1e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 7916.8135f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(378.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 2795.699f / fConst13;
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
		fConst28 = tanhf(0.05f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(0.4f);
		fConst31 = tanhf(-0.45f);
		fConst32 = tanhf(0.35f);
		fConst33 = std::exp(-(12.5f / fConst0));
		fConst34 = std::exp(-(1e+03f / fConst0));
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(141.37167f / fConst0, 1.5676547f)));
		fConst36 = std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst35 * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = 2.0f * fConst38 * fConst39;
		float fConst41 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst42 = fConst41 * std::min<float>(3.4028235e+38f, 1.0f / (fConst41 + 1.0f));
		fConst43 = 2.0f * fConst42;
		float fConst44 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst45 = std::min<float>(3.4028235e+38f, 1.0f / (fConst44 + 1.0f));
		fConst46 = 2.0f * fConst44 * fConst45;
		float fConst47 = std::tan(std::max<float>(0.0f, std::min<float>(23561.945f / fConst0, 1.5676547f)));
		fConst48 = fConst47 * std::min<float>(3.4028235e+38f, 1.0f / (fConst47 + 1.0f));
		fConst49 = 2.0f * fConst48;
		float fConst50 = std::tan(std::max<float>(0.0f, std::min<float>(219.91148f / fConst0, 1.5676547f)));
		fConst51 = std::min<float>(3.4028235e+38f, 1.0f / (fConst50 + 1.0f));
		fConst52 = 2.0f * fConst50 * fConst51;
		float fConst53 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst54 = fConst53 * std::min<float>(3.4028235e+38f, 1.0f / (fConst53 + 1.0f));
		fConst55 = 2.0f * fConst54;
		float fConst56 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst57 = std::min<float>(3.4028235e+38f, 1.0f / (fConst56 + 1.0f));
		fConst58 = fConst56 * fConst57;
		fConst59 = 2.0f * fConst58;
		fConst60 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst61 = 2.0f * fConst60;
		fConst62 = 2.0f * fConst26;
		fConst63 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst64 = fConst24 * fConst63;
		fConst65 = 1262.6118f / fConst20;
		fConst66 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst67 = fConst17 * fConst66;
		fConst68 = 1979.2034f / fConst13;
		fConst69 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst70 = fConst10 * fConst69;
		fConst71 = 11182.796f / fConst6;
		fConst72 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst73 = 2.0f * fConst72;
		fConst74 = 2.0f * fConst1;
		fConst75 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst76 = 2.0f * fConst75;
		float fConst77 = std::max<float>(0.0f, 0.0004f * fConst0);
		int iConst78 = int(std::min<float>(257.0f, fConst77));
		iConst79 = std::min<int>(257, std::max<int>(0, iConst78 + 1));
		float fConst80 = std::floor(fConst77);
		fConst81 = fConst77 - fConst80;
		iConst82 = std::min<int>(257, std::max<int>(0, iConst78));
		fConst83 = fConst80 + (1.0f - fConst77);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.7f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(0.004f);
		fHslider3 = FAUSTFLOAT(34.0f);
		fHslider4 = FAUSTFLOAT(0.4f);
		fHslider5 = FAUSTFLOAT(0.0f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec39[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec40[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec37[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec35[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec33[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec31[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec29[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec27[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec25[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec21[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec22[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec23[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec19[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec41[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec16[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec12[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec13[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec6[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec7[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec3[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec4[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec0[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec1[l26] = 0.0f;
		}
		IOTA0 = 0;
		for (int l27 = 0; l27 < 128; l27 = l27 + 1) {
			fRec2[l27] = 0.0f;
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
	virtual Fa_doomst* clone() {
		return new Fa_doomst();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Gate", &fHslider2, FAUSTFLOAT(0.004f), FAUSTFLOAT(0.0005f), FAUSTFLOAT(0.08f), FAUSTFLOAT(7.95e-05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider3, FAUSTFLOAT(34.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(56.0f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Presence", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.018f));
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
		float fSlow1 = 5.34578e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.2443157e-09f * fSlow0 - 1.2443156e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -4.1014643e-11f) + fSlow1 + 5.34578e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 4.9434e-08f * fSlow2;
		float fSlow7 = fSlow2 * (4.9434e-06f * fSlow0 + -1.26346e-07f - fSlow6) + 2.888996e-05f * fSlow0 + 7.748796e-07f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = 1.0f / float(fHslider2);
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.02247f * fSlow0;
		float fSlow14 = 0.00022f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 0.000235f * fSlow15 + fSlow14 + fSlow13 + 0.0002247f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 4.8598e-07f * fSlow15 + fSlow2 * (1.01134e-07f - fSlow6) + fSlow0 * (4.9434e-06f * fSlow2 + 6.14196e-06f) + 6.14196e-08f;
		float fSlow21 = fSlow2 * (fSlow3 + 1.2443156e-11f) + fSlow15 * (fSlow1 + 5.34578e-11f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow17 * (fSlow20 + fConst29 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.0025277f;
		float fSlow23 = Fa_doomst_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow18 * fSlow23 * (fSlow22 + fConst29 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst29 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst29 * fSlow7 * Fa_doomst_faustpower2_f(fSlow4) * fSlow5 * Fa_doomst_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.625f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -8.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec39[1]) ? fConst34 : fConst33);
			fRec39[0] = fTemp1 * (1.0f - fTemp2) + fRec39[1] * fTemp2;
			float fTemp3 = Fa_doomst_faustpower2_f(std::min<float>(1.0f, fSlow11 * fRec39[0]));
			fVec0[0] = fTemp3;
			fRec40[0] = 0.98f * (fRec40[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp3));
			float fTemp4 = 0.5f * fTemp0 * (fRec40[0] + fTemp3) - fRec37[1];
			fRec37[0] = fRec37[1] + fConst37 * fTemp4;
			float fRec38 = fConst36 * fTemp4;
			float fTemp5 = tanhf(fSlow12 * fRec38 + 0.35f) - fRec35[1] - fConst32;
			fRec35[0] = fRec35[1] + fConst40 * fTemp5;
			float fRec36 = fConst39 * fTemp5;
			float fTemp6 = fRec36 - fRec33[1];
			fRec33[0] = fRec33[1] + fConst43 * fTemp6;
			float fRec34 = fRec33[1] + fConst42 * fTemp6;
			float fTemp7 = tanhf(5.0f * fRec34 + -0.45f) - fRec31[1] - fConst31;
			fRec31[0] = fRec31[1] + fConst46 * fTemp7;
			float fRec32 = fConst45 * fTemp7;
			float fTemp8 = fRec32 - fRec29[1];
			fRec29[0] = fRec29[1] + fConst49 * fTemp8;
			float fRec30 = fRec29[1] + fConst48 * fTemp8;
			float fTemp9 = tanhf(5.0f * fRec30 + 0.4f) - fRec27[1] - fConst30;
			fRec27[0] = fRec27[1] + fConst52 * fTemp9;
			float fRec28 = fConst51 * fTemp9;
			float fTemp10 = fRec28 - fRec25[1];
			fRec25[0] = fRec25[1] + fConst55 * fTemp10;
			float fRec26 = fRec25[1] + fConst54 * fTemp10;
			float fTemp11 = fRec21[1] + fSlow5 * (fSlow21 * fRec26 + fSlow10 * (fRec22[1] + fSlow9 * fRec23[1]));
			float fTemp12 = fSlow24 * fTemp11;
			float fTemp13 = fSlow9 * (fRec23[1] + fSlow28 * (fSlow16 * fRec26 - fSlow27 * fTemp11 - fSlow26 * fTemp11));
			fRec21[0] = 2.0f * (fRec21[1] + fSlow9 * (fTemp13 + fSlow25 * fRec26 + fRec22[1] - fTemp12)) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] + fTemp13) - fRec22[1];
			fRec23[0] = 2.0f * (fRec23[1] - fSlow29 * fTemp11) - fRec23[1];
			float fRec24 = fTemp12;
			float fTemp14 = tanhf(6.0f * fRec24 + 0.05f);
			float fTemp15 = fTemp14 - fRec19[1] - fConst28;
			fRec19[0] = fRec19[1] + fConst59 * fTemp15;
			float fRec20 = fConst57 * fTemp15;
			float fTemp16 = fTemp14 - fRec41[1] - fConst28;
			fRec41[0] = fRec41[1] + fConst59 * fTemp16;
			float fRec42 = fRec41[1] + fConst58 * fTemp16;
			float fTemp17 = fRec42 + fSlow30 * fRec20;
			float fTemp18 = fTemp17 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst61 * fTemp18;
			float fTemp19 = fRec15[1] + fConst60 * fTemp18;
			fRec16[0] = fRec16[1] + fConst62 * fTemp19;
			float fRec17 = fTemp19;
			float fRec18 = fRec16[1] + fConst26 * fTemp19;
			float fTemp20 = fTemp17 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp21 = fRec12[1] + fConst64 * fTemp20;
			fRec12[0] = 2.0f * fTemp21 - fRec12[1];
			float fTemp22 = fRec13[1] + fConst24 * fTemp21;
			fRec13[0] = 2.0f * fTemp22 - fRec13[1];
			float fRec14 = fConst63 * fTemp20 + fConst25 * (fConst25 * fTemp22 + fConst65 * fTemp21);
			float fTemp23 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp24 = fRec9[1] + fConst67 * fTemp23;
			fRec9[0] = 2.0f * fTemp24 - fRec9[1];
			float fTemp25 = fRec10[1] + fConst17 * fTemp24;
			fRec10[0] = 2.0f * fTemp25 - fRec10[1];
			float fRec11 = fConst66 * fTemp23 + fConst18 * (fConst18 * fTemp25 + fConst68 * fTemp24);
			float fTemp26 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp27 = fRec6[1] + fConst70 * fTemp26;
			fRec6[0] = 2.0f * fTemp27 - fRec6[1];
			float fTemp28 = fRec7[1] + fConst10 * fTemp27;
			fRec7[0] = 2.0f * fTemp28 - fRec7[1];
			float fRec8 = fConst69 * fTemp26 + fConst11 * (fConst11 * fTemp28 + fConst71 * fTemp27);
			float fTemp29 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst73 * fTemp29;
			float fTemp30 = fRec3[1] + fConst72 * fTemp29;
			fRec4[0] = fRec4[1] + fConst74 * fTemp30;
			float fRec5 = fRec4[1] + fConst1 * fTemp30;
			float fTemp31 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst76 * fTemp31;
			float fTemp32 = fRec0[1] + fConst75 * fTemp31;
			fRec1[0] = fRec1[1] + fConst74 * fTemp32;
			fRec2[IOTA0 & 127] = fRec1[1] + fConst1 * fTemp32;
			float fTemp33 = fSlow31 * (fRec2[IOTA0 & 127] + 0.6f * (fConst83 * fRec2[(IOTA0 - iConst82) & 127] + fConst81 * fRec2[(IOTA0 - iConst79) & 127]));
			output0[i0] = FAUSTFLOAT(fTemp33);
			output1[i0] = FAUSTFLOAT(fTemp33);
			fRec39[1] = fRec39[0];
			fVec0[1] = fVec0[0];
			fRec40[1] = fRec40[0];
			fRec37[1] = fRec37[0];
			fRec35[1] = fRec35[0];
			fRec33[1] = fRec33[0];
			fRec31[1] = fRec31[0];
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec25[1] = fRec25[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec19[1] = fRec19[0];
			fRec41[1] = fRec41[0];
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
dsp* makeFa_doomst()    { return new Fa_doomst(); }

/* link with : "" */
static float Fa_liquid_faustpower2_f(float value) {
	return value * value;
}
static float Fa_liquid_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_liquid : public dsp {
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
	float fConst32;
	float fConst33;
	float fConst34;
	float fRec41[2];
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fRec42[2];
	float fConst36;
	float fConst37;
	float fRec39[2];
	FAUSTFLOAT fHslider3;
	float fConst39;
	float fConst40;
	float fRec37[2];
	float fConst42;
	float fConst43;
	float fRec35[2];
	float fConst45;
	float fConst46;
	float fRec33[2];
	float fConst48;
	float fConst49;
	float fRec31[2];
	float fConst51;
	float fConst52;
	float fRec29[2];
	float fConst54;
	float fConst55;
	float fRec27[2];
	float fConst57;
	float fConst58;
	float fRec25[2];
	FAUSTFLOAT fHslider4;
	float fRec21[2];
	float fRec22[2];
	float fRec23[2];
	float fConst60;
	float fConst61;
	float fConst62;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fRec43[2];
	float fConst63;
	float fConst64;
	float fRec15[2];
	float fConst65;
	float fRec16[2];
	float fConst66;
	float fConst67;
	float fRec12[2];
	float fRec13[2];
	float fConst68;
	float fConst69;
	float fConst70;
	float fRec9[2];
	float fRec10[2];
	float fConst71;
	float fConst72;
	float fConst73;
	float fRec6[2];
	float fRec7[2];
	float fConst74;
	float fConst75;
	float fConst76;
	float fRec3[2];
	float fConst77;
	float fRec4[2];
	float fConst78;
	float fConst79;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[64];
	int iConst82;
	float fConst84;
	int iConst85;
	float fConst86;
	FAUSTFLOAT fHslider6;
 public:
	Fa_liquid() {}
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
		float fConst19 = std::max<float>(0.001f, std::min<float>(112.5f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 565.4867f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(212.05751f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = tanhf(0.05f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(0.25f);
		fConst31 = tanhf(-0.3f);
		fConst32 = tanhf(0.2f);
		fConst33 = std::exp(-(12.5f / fConst0));
		fConst34 = std::exp(-(1e+03f / fConst0));
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(879.64594f / fConst0, 1.5676547f)));
		fConst36 = std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst35 * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = 2.0f * fConst38 * fConst39;
		float fConst41 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst42 = fConst41 * std::min<float>(3.4028235e+38f, 1.0f / (fConst41 + 1.0f));
		fConst43 = 2.0f * fConst42;
		float fConst44 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst45 = std::min<float>(3.4028235e+38f, 1.0f / (fConst44 + 1.0f));
		fConst46 = 2.0f * fConst44 * fConst45;
		float fConst47 = std::tan(std::max<float>(0.0f, std::min<float>(23561.945f / fConst0, 1.5676547f)));
		fConst48 = fConst47 * std::min<float>(3.4028235e+38f, 1.0f / (fConst47 + 1.0f));
		fConst49 = 2.0f * fConst48;
		float fConst50 = std::tan(std::max<float>(0.0f, std::min<float>(219.91148f / fConst0, 1.5676547f)));
		fConst51 = std::min<float>(3.4028235e+38f, 1.0f / (fConst50 + 1.0f));
		fConst52 = 2.0f * fConst50 * fConst51;
		float fConst53 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst54 = fConst53 * std::min<float>(3.4028235e+38f, 1.0f / (fConst53 + 1.0f));
		fConst55 = 2.0f * fConst54;
		float fConst56 = std::tan(std::max<float>(0.0f, std::min<float>(8168.141f / fConst0, 1.5676547f)));
		fConst57 = fConst56 * std::min<float>(3.4028235e+38f, 1.0f / (fConst56 + 1.0f));
		fConst58 = 2.0f * fConst57;
		float fConst59 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst60 = std::min<float>(3.4028235e+38f, 1.0f / (fConst59 + 1.0f));
		fConst61 = fConst59 * fConst60;
		fConst62 = 2.0f * fConst61;
		fConst63 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst64 = 2.0f * fConst63;
		fConst65 = 2.0f * fConst26;
		fConst66 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst67 = fConst24 * fConst66;
		fConst68 = 798.7712f / fConst20;
		fConst69 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst70 = fConst17 * fConst69;
		fConst71 = 2733.1855f / fConst13;
		fConst72 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst73 = fConst10 * fConst72;
		fConst74 = 19441.47f / fConst6;
		fConst75 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst76 = 2.0f * fConst75;
		fConst77 = 2.0f * fConst1;
		fConst78 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst79 = 2.0f * fConst78;
		float fConst80 = std::max<float>(0.0f, 0.00021f * fConst0);
		int iConst81 = int(std::min<float>(257.0f, fConst80));
		iConst82 = std::min<int>(257, std::max<int>(0, iConst81 + 1));
		float fConst83 = std::floor(fConst80);
		fConst84 = fConst80 - fConst83;
		iConst85 = std::min<int>(257, std::max<int>(0, iConst81));
		fConst86 = fConst83 + (1.0f - fConst80);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(0.004f);
		fHslider3 = FAUSTFLOAT(32.0f);
		fHslider4 = FAUSTFLOAT(0.45f);
		fHslider5 = FAUSTFLOAT(1.0f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec41[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec42[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec39[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec37[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec35[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec33[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec31[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec29[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec27[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec25[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec21[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec22[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec23[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec19[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec43[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec15[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec16[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec12[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec13[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec9[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec10[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec6[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec7[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec3[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec4[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec0[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec1[l27] = 0.0f;
		}
		IOTA0 = 0;
		for (int l28 = 0; l28 < 64; l28 = l28 + 1) {
			fRec2[l28] = 0.0f;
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
	virtual Fa_liquid* clone() {
		return new Fa_liquid();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Gate", &fHslider2, FAUSTFLOAT(0.004f), FAUSTFLOAT(0.0005f), FAUSTFLOAT(0.08f), FAUSTFLOAT(7.95e-05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider3, FAUSTFLOAT(32.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(54.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Presence", &fHslider5, FAUSTFLOAT(1.0f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.018f));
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
		float fSlow1 = 6.75e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 9.45e-10f * fSlow0 - 3.78e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -2.322e-10f) + fSlow1 + 2.7e-10f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 4.0108e-07f * fSlow2;
		float fSlow7 = fSlow2 * (1.0027e-05f * fSlow0 + -3.57192e-06f - fSlow6) + 0.0001026325f * fSlow0 + 5.0503e-06f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = 1.0f / float(fHslider2);
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.0250675f * fSlow0;
		float fSlow14 = 0.0004f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 6.75e-05f * fSlow15 + fSlow14 + fSlow13 + 0.0010027f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 9.45e-07f * fSlow15 + fSlow2 * (4.2808e-07f - fSlow6) + fSlow0 * (1.0027e-05f * fSlow2 + 2.6325e-06f) + 1.053e-07f;
		float fSlow21 = fSlow2 * (fSlow3 + 3.78e-11f) + fSlow15 * (fSlow1 + 2.7e-10f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow17 * (fSlow20 + fConst29 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.0150702f;
		float fSlow23 = Fa_liquid_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow18 * fSlow23 * (fSlow22 + fConst29 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst29 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst29 * fSlow7 * Fa_liquid_faustpower2_f(fSlow4) * fSlow5 * Fa_liquid_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.6666667f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -8.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec41[1]) ? fConst34 : fConst33);
			fRec41[0] = fTemp1 * (1.0f - fTemp2) + fRec41[1] * fTemp2;
			float fTemp3 = Fa_liquid_faustpower2_f(std::min<float>(1.0f, fSlow11 * fRec41[0]));
			fVec0[0] = fTemp3;
			fRec42[0] = 0.98f * (fRec42[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp3));
			float fTemp4 = 0.5f * fTemp0 * (fRec42[0] + fTemp3) - fRec39[1];
			fRec39[0] = fRec39[1] + fConst37 * fTemp4;
			float fRec40 = fConst36 * fTemp4;
			float fTemp5 = tanhf(fSlow12 * fRec40 + 0.2f) - fRec37[1] - fConst32;
			fRec37[0] = fRec37[1] + fConst40 * fTemp5;
			float fRec38 = fConst39 * fTemp5;
			float fTemp6 = fRec38 - fRec35[1];
			fRec35[0] = fRec35[1] + fConst43 * fTemp6;
			float fRec36 = fRec35[1] + fConst42 * fTemp6;
			float fTemp7 = tanhf(4.0f * fRec36 + -0.3f) - fRec33[1] - fConst31;
			fRec33[0] = fRec33[1] + fConst46 * fTemp7;
			float fRec34 = fConst45 * fTemp7;
			float fTemp8 = fRec34 - fRec31[1];
			fRec31[0] = fRec31[1] + fConst49 * fTemp8;
			float fRec32 = fRec31[1] + fConst48 * fTemp8;
			float fTemp9 = tanhf(4.0f * fRec32 + 0.25f) - fRec29[1] - fConst30;
			fRec29[0] = fRec29[1] + fConst52 * fTemp9;
			float fRec30 = fConst51 * fTemp9;
			float fTemp10 = fRec30 - fRec27[1];
			fRec27[0] = fRec27[1] + fConst55 * fTemp10;
			float fRec28 = fRec27[1] + fConst54 * fTemp10;
			float fTemp11 = fRec28 - fRec25[1];
			fRec25[0] = fRec25[1] + fConst58 * fTemp11;
			float fRec26 = fRec25[1] + fConst57 * fTemp11;
			float fTemp12 = fRec21[1] + fSlow5 * (fSlow21 * fRec26 + fSlow10 * (fRec22[1] + fSlow9 * fRec23[1]));
			float fTemp13 = fSlow24 * fTemp12;
			float fTemp14 = fSlow9 * (fRec23[1] + fSlow28 * (fSlow16 * fRec26 - fSlow27 * fTemp12 - fSlow26 * fTemp12));
			fRec21[0] = 2.0f * (fRec21[1] + fSlow9 * (fTemp14 + fSlow25 * fRec26 + fRec22[1] - fTemp13)) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] + fTemp14) - fRec22[1];
			fRec23[0] = 2.0f * (fRec23[1] - fSlow29 * fTemp12) - fRec23[1];
			float fRec24 = fTemp13;
			float fTemp15 = tanhf(6.0f * fRec24 + 0.05f);
			float fTemp16 = fTemp15 - fRec19[1] - fConst28;
			fRec19[0] = fRec19[1] + fConst62 * fTemp16;
			float fRec20 = fConst60 * fTemp16;
			float fTemp17 = fTemp15 - fRec43[1] - fConst28;
			fRec43[0] = fRec43[1] + fConst62 * fTemp17;
			float fRec44 = fRec43[1] + fConst61 * fTemp17;
			float fTemp18 = fRec44 + fSlow30 * fRec20;
			float fTemp19 = fTemp18 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst64 * fTemp19;
			float fTemp20 = fRec15[1] + fConst63 * fTemp19;
			fRec16[0] = fRec16[1] + fConst65 * fTemp20;
			float fRec17 = fTemp20;
			float fRec18 = fRec16[1] + fConst26 * fTemp20;
			float fTemp21 = fTemp18 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp22 = fRec12[1] + fConst67 * fTemp21;
			fRec12[0] = 2.0f * fTemp22 - fRec12[1];
			float fTemp23 = fRec13[1] + fConst24 * fTemp22;
			fRec13[0] = 2.0f * fTemp23 - fRec13[1];
			float fRec14 = fConst66 * fTemp21 + fConst25 * (fConst25 * fTemp23 + fConst68 * fTemp22);
			float fTemp24 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp25 = fRec9[1] + fConst70 * fTemp24;
			fRec9[0] = 2.0f * fTemp25 - fRec9[1];
			float fTemp26 = fRec10[1] + fConst17 * fTemp25;
			fRec10[0] = 2.0f * fTemp26 - fRec10[1];
			float fRec11 = fConst69 * fTemp24 + fConst18 * (fConst18 * fTemp26 + fConst71 * fTemp25);
			float fTemp27 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp28 = fRec6[1] + fConst73 * fTemp27;
			fRec6[0] = 2.0f * fTemp28 - fRec6[1];
			float fTemp29 = fRec7[1] + fConst10 * fTemp28;
			fRec7[0] = 2.0f * fTemp29 - fRec7[1];
			float fRec8 = fConst72 * fTemp27 + fConst11 * (fConst11 * fTemp29 + fConst74 * fTemp28);
			float fTemp30 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst76 * fTemp30;
			float fTemp31 = fRec3[1] + fConst75 * fTemp30;
			fRec4[0] = fRec4[1] + fConst77 * fTemp31;
			float fRec5 = fRec4[1] + fConst1 * fTemp31;
			float fTemp32 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst79 * fTemp32;
			float fTemp33 = fRec0[1] + fConst78 * fTemp32;
			fRec1[0] = fRec1[1] + fConst77 * fTemp33;
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp33;
			float fTemp34 = fSlow31 * (fRec2[IOTA0 & 63] + 0.5f * (fConst86 * fRec2[(IOTA0 - iConst85) & 63] + fConst84 * fRec2[(IOTA0 - iConst82) & 63]));
			output0[i0] = FAUSTFLOAT(fTemp34);
			output1[i0] = FAUSTFLOAT(fTemp34);
			fRec41[1] = fRec41[0];
			fVec0[1] = fVec0[0];
			fRec42[1] = fRec42[0];
			fRec39[1] = fRec39[0];
			fRec37[1] = fRec37[0];
			fRec35[1] = fRec35[0];
			fRec33[1] = fRec33[0];
			fRec31[1] = fRec31[0];
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec25[1] = fRec25[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec19[1] = fRec19[0];
			fRec43[1] = fRec43[0];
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
dsp* makeFa_liquid()    { return new Fa_liquid(); }

/* link with : "" */
static float Fa_nastyac_faustpower2_f(float value) {
	return value * value;
}
static float Fa_nastyac_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_nastyac : public dsp {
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
	float fConst32;
	float fConst33;
	float fConst34;
	float fRec39[2];
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fRec40[2];
	float fConst36;
	float fConst37;
	float fRec37[2];
	FAUSTFLOAT fHslider3;
	float fConst39;
	float fConst40;
	float fRec35[2];
	float fConst42;
	float fConst43;
	float fRec33[2];
	float fConst45;
	float fConst46;
	float fRec31[2];
	float fConst48;
	float fConst49;
	float fRec29[2];
	float fConst51;
	float fConst52;
	float fRec27[2];
	float fConst54;
	float fConst55;
	float fRec25[2];
	FAUSTFLOAT fHslider4;
	float fRec21[2];
	float fRec22[2];
	float fRec23[2];
	float fConst57;
	float fConst58;
	float fConst59;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fRec41[2];
	float fConst60;
	float fConst61;
	float fRec15[2];
	float fConst62;
	float fRec16[2];
	float fConst63;
	float fConst64;
	float fRec12[2];
	float fRec13[2];
	float fConst65;
	float fConst66;
	float fConst67;
	float fRec9[2];
	float fRec10[2];
	float fConst68;
	float fConst69;
	float fConst70;
	float fRec6[2];
	float fRec7[2];
	float fConst71;
	float fConst72;
	float fConst73;
	float fRec3[2];
	float fConst74;
	float fRec4[2];
	float fConst75;
	float fConst76;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[64];
	int iConst79;
	float fConst81;
	int iConst82;
	float fConst83;
	FAUSTFLOAT fHslider6;
 public:
	Fa_nastyac() {}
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
		float fConst19 = std::max<float>(0.001f, std::min<float>(112.5f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 565.4867f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(212.05751f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = tanhf(0.05f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(0.3f);
		fConst31 = tanhf(-0.3f);
		fConst32 = tanhf(0.4f);
		fConst33 = std::exp(-(12.5f / fConst0));
		fConst34 = std::exp(-(1e+03f / fConst0));
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(502.65482f / fConst0, 1.5676547f)));
		fConst36 = std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst35 * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = 2.0f * fConst38 * fConst39;
		float fConst41 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst42 = fConst41 * std::min<float>(3.4028235e+38f, 1.0f / (fConst41 + 1.0f));
		fConst43 = 2.0f * fConst42;
		float fConst44 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst45 = std::min<float>(3.4028235e+38f, 1.0f / (fConst44 + 1.0f));
		fConst46 = 2.0f * fConst44 * fConst45;
		float fConst47 = std::tan(std::max<float>(0.0f, std::min<float>(23561.945f / fConst0, 1.5676547f)));
		fConst48 = fConst47 * std::min<float>(3.4028235e+38f, 1.0f / (fConst47 + 1.0f));
		fConst49 = 2.0f * fConst48;
		float fConst50 = std::tan(std::max<float>(0.0f, std::min<float>(219.91148f / fConst0, 1.5676547f)));
		fConst51 = std::min<float>(3.4028235e+38f, 1.0f / (fConst50 + 1.0f));
		fConst52 = 2.0f * fConst50 * fConst51;
		float fConst53 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst54 = fConst53 * std::min<float>(3.4028235e+38f, 1.0f / (fConst53 + 1.0f));
		fConst55 = 2.0f * fConst54;
		float fConst56 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst57 = std::min<float>(3.4028235e+38f, 1.0f / (fConst56 + 1.0f));
		fConst58 = fConst56 * fConst57;
		fConst59 = 2.0f * fConst58;
		fConst60 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst61 = 2.0f * fConst60;
		fConst62 = 2.0f * fConst26;
		fConst63 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst64 = fConst24 * fConst63;
		fConst65 = 798.7712f / fConst20;
		fConst66 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst67 = fConst17 * fConst66;
		fConst68 = 2733.1855f / fConst13;
		fConst69 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst70 = fConst10 * fConst69;
		fConst71 = 19441.47f / fConst6;
		fConst72 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst73 = 2.0f * fConst72;
		fConst74 = 2.0f * fConst1;
		fConst75 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst76 = 2.0f * fConst75;
		float fConst77 = std::max<float>(0.0f, 0.00021f * fConst0);
		int iConst78 = int(std::min<float>(257.0f, fConst77));
		iConst79 = std::min<int>(257, std::max<int>(0, iConst78 + 1));
		float fConst80 = std::floor(fConst77);
		fConst81 = fConst77 - fConst80;
		iConst82 = std::min<int>(257, std::max<int>(0, iConst78));
		fConst83 = fConst80 + (1.0f - fConst77);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.45f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.004f);
		fHslider3 = FAUSTFLOAT(28.0f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(4.0f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec39[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec40[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec37[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec35[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec33[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec31[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec29[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec27[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec25[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec21[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec22[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec23[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec19[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec41[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec16[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec12[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec13[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec6[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec7[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec3[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec4[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec0[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec1[l26] = 0.0f;
		}
		IOTA0 = 0;
		for (int l27 = 0; l27 < 64; l27 = l27 + 1) {
			fRec2[l27] = 0.0f;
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
	virtual Fa_nastyac* clone() {
		return new Fa_nastyac();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Gate", &fHslider2, FAUSTFLOAT(0.004f), FAUSTFLOAT(0.0005f), FAUSTFLOAT(0.08f), FAUSTFLOAT(7.95e-05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider3, FAUSTFLOAT(28.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.044f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Presence", &fHslider5, FAUSTFLOAT(4.0f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.018f));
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
		float fSlow1 = 2.42e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 2.662e-10f * fSlow0 - 2.662e-12f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -2.1538e-11f) + fSlow1 + 2.42e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 4.851e-08f * fSlow2;
		float fSlow7 = fSlow2 * (4.851e-06f * fSlow0 + -4.2449e-07f - fSlow6) + 4.972e-05f * fSlow0 + 7.172e-07f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = 1.0f / float(fHslider2);
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.02205f * fSlow0;
		float fSlow14 = 0.00022f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 5e-05f * fSlow15 + fSlow14 + fSlow13 + 0.0002205f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 2.2e-07f * fSlow15 + fSlow2 * (5.951e-08f - fSlow6) + fSlow0 * (4.851e-06f * fSlow2 + 1.32e-06f) + 1.32e-08f;
		float fSlow21 = fSlow2 * (fSlow3 + 2.662e-12f) + fSlow15 * (fSlow1 + 2.42e-11f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow17 * (fSlow20 + fConst29 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.0046705f;
		float fSlow23 = Fa_nastyac_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow18 * fSlow23 * (fSlow22 + fConst29 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst29 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst29 * fSlow7 * Fa_nastyac_faustpower2_f(fSlow4) * fSlow5 * Fa_nastyac_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.6666667f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -8.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec39[1]) ? fConst34 : fConst33);
			fRec39[0] = fTemp1 * (1.0f - fTemp2) + fRec39[1] * fTemp2;
			float fTemp3 = Fa_nastyac_faustpower2_f(std::min<float>(1.0f, fSlow11 * fRec39[0]));
			fVec0[0] = fTemp3;
			fRec40[0] = 0.98f * (fRec40[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp3));
			float fTemp4 = 0.5f * fTemp0 * (fRec40[0] + fTemp3) - fRec37[1];
			fRec37[0] = fRec37[1] + fConst37 * fTemp4;
			float fRec38 = fConst36 * fTemp4;
			float fTemp5 = tanhf(fSlow12 * fRec38 + 0.4f) - fRec35[1] - fConst32;
			fRec35[0] = fRec35[1] + fConst40 * fTemp5;
			float fRec36 = fConst39 * fTemp5;
			float fTemp6 = fRec36 - fRec33[1];
			fRec33[0] = fRec33[1] + fConst43 * fTemp6;
			float fRec34 = fRec33[1] + fConst42 * fTemp6;
			float fTemp7 = tanhf(3.5f * fRec34 + -0.3f) - fRec31[1] - fConst31;
			fRec31[0] = fRec31[1] + fConst46 * fTemp7;
			float fRec32 = fConst45 * fTemp7;
			float fTemp8 = fRec32 - fRec29[1];
			fRec29[0] = fRec29[1] + fConst49 * fTemp8;
			float fRec30 = fRec29[1] + fConst48 * fTemp8;
			float fTemp9 = tanhf(3.5f * fRec30 + 0.3f) - fRec27[1] - fConst30;
			fRec27[0] = fRec27[1] + fConst52 * fTemp9;
			float fRec28 = fConst51 * fTemp9;
			float fTemp10 = fRec28 - fRec25[1];
			fRec25[0] = fRec25[1] + fConst55 * fTemp10;
			float fRec26 = fRec25[1] + fConst54 * fTemp10;
			float fTemp11 = fRec21[1] + fSlow5 * (fSlow21 * fRec26 + fSlow10 * (fRec22[1] + fSlow9 * fRec23[1]));
			float fTemp12 = fSlow24 * fTemp11;
			float fTemp13 = fSlow9 * (fRec23[1] + fSlow28 * (fSlow16 * fRec26 - fSlow27 * fTemp11 - fSlow26 * fTemp11));
			fRec21[0] = 2.0f * (fRec21[1] + fSlow9 * (fTemp13 + fSlow25 * fRec26 + fRec22[1] - fTemp12)) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] + fTemp13) - fRec22[1];
			fRec23[0] = 2.0f * (fRec23[1] - fSlow29 * fTemp11) - fRec23[1];
			float fRec24 = fTemp12;
			float fTemp14 = tanhf(9.0f * fRec24 + 0.05f);
			float fTemp15 = fTemp14 - fRec19[1] - fConst28;
			fRec19[0] = fRec19[1] + fConst59 * fTemp15;
			float fRec20 = fConst57 * fTemp15;
			float fTemp16 = fTemp14 - fRec41[1] - fConst28;
			fRec41[0] = fRec41[1] + fConst59 * fTemp16;
			float fRec42 = fRec41[1] + fConst58 * fTemp16;
			float fTemp17 = fRec42 + fSlow30 * fRec20;
			float fTemp18 = fTemp17 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst61 * fTemp18;
			float fTemp19 = fRec15[1] + fConst60 * fTemp18;
			fRec16[0] = fRec16[1] + fConst62 * fTemp19;
			float fRec17 = fTemp19;
			float fRec18 = fRec16[1] + fConst26 * fTemp19;
			float fTemp20 = fTemp17 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp21 = fRec12[1] + fConst64 * fTemp20;
			fRec12[0] = 2.0f * fTemp21 - fRec12[1];
			float fTemp22 = fRec13[1] + fConst24 * fTemp21;
			fRec13[0] = 2.0f * fTemp22 - fRec13[1];
			float fRec14 = fConst63 * fTemp20 + fConst25 * (fConst25 * fTemp22 + fConst65 * fTemp21);
			float fTemp23 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp24 = fRec9[1] + fConst67 * fTemp23;
			fRec9[0] = 2.0f * fTemp24 - fRec9[1];
			float fTemp25 = fRec10[1] + fConst17 * fTemp24;
			fRec10[0] = 2.0f * fTemp25 - fRec10[1];
			float fRec11 = fConst66 * fTemp23 + fConst18 * (fConst18 * fTemp25 + fConst68 * fTemp24);
			float fTemp26 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp27 = fRec6[1] + fConst70 * fTemp26;
			fRec6[0] = 2.0f * fTemp27 - fRec6[1];
			float fTemp28 = fRec7[1] + fConst10 * fTemp27;
			fRec7[0] = 2.0f * fTemp28 - fRec7[1];
			float fRec8 = fConst69 * fTemp26 + fConst11 * (fConst11 * fTemp28 + fConst71 * fTemp27);
			float fTemp29 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst73 * fTemp29;
			float fTemp30 = fRec3[1] + fConst72 * fTemp29;
			fRec4[0] = fRec4[1] + fConst74 * fTemp30;
			float fRec5 = fRec4[1] + fConst1 * fTemp30;
			float fTemp31 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst76 * fTemp31;
			float fTemp32 = fRec0[1] + fConst75 * fTemp31;
			fRec1[0] = fRec1[1] + fConst74 * fTemp32;
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp32;
			float fTemp33 = fSlow31 * (fRec2[IOTA0 & 63] + 0.5f * (fConst83 * fRec2[(IOTA0 - iConst82) & 63] + fConst81 * fRec2[(IOTA0 - iConst79) & 63]));
			output0[i0] = FAUSTFLOAT(fTemp33);
			output1[i0] = FAUSTFLOAT(fTemp33);
			fRec39[1] = fRec39[0];
			fVec0[1] = fVec0[0];
			fRec40[1] = fRec40[0];
			fRec37[1] = fRec37[0];
			fRec35[1] = fRec35[0];
			fRec33[1] = fRec33[0];
			fRec31[1] = fRec31[0];
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec25[1] = fRec25[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec19[1] = fRec19[0];
			fRec41[1] = fRec41[0];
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
dsp* makeFa_nastyac()    { return new Fa_nastyac(); }

/* link with : "" */
static float Fa_fuzzamp_faustpower2_f(float value) {
	return value * value;
}
static float Fa_fuzzamp_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_fuzzamp : public dsp {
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
	float fConst32;
	float fConst33;
	float fConst34;
	float fRec39[2];
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fRec40[2];
	float fConst36;
	float fConst37;
	float fRec37[2];
	FAUSTFLOAT fHslider3;
	float fConst39;
	float fConst40;
	float fRec35[2];
	float fConst42;
	float fConst43;
	float fRec33[2];
	float fConst45;
	float fConst46;
	float fRec31[2];
	float fConst48;
	float fConst49;
	float fRec29[2];
	float fConst51;
	float fConst52;
	float fRec27[2];
	float fConst54;
	float fConst55;
	float fRec25[2];
	FAUSTFLOAT fHslider4;
	float fRec21[2];
	float fRec22[2];
	float fRec23[2];
	float fConst57;
	float fConst58;
	float fConst59;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fRec41[2];
	float fConst60;
	float fConst61;
	float fRec15[2];
	float fConst62;
	float fRec16[2];
	float fConst63;
	float fConst64;
	float fRec12[2];
	float fRec13[2];
	float fConst65;
	float fConst66;
	float fConst67;
	float fRec9[2];
	float fRec10[2];
	float fConst68;
	float fConst69;
	float fConst70;
	float fRec6[2];
	float fRec7[2];
	float fConst71;
	float fConst72;
	float fConst73;
	float fRec3[2];
	float fConst74;
	float fRec4[2];
	float fConst75;
	float fConst76;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider6;
 public:
	Fa_fuzzamp() {}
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
		float fConst19 = std::max<float>(0.001f, std::min<float>(162.5f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 816.8141f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(306.3053f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = tanhf(0.05f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(0.5f);
		fConst31 = tanhf(-0.5f);
		fConst32 = tanhf(0.6f);
		fConst33 = std::exp(-(12.5f / fConst0));
		fConst34 = std::exp(-(1e+03f / fConst0));
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(188.49556f / fConst0, 1.5676547f)));
		fConst36 = std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst35 * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = 2.0f * fConst38 * fConst39;
		float fConst41 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst42 = fConst41 * std::min<float>(3.4028235e+38f, 1.0f / (fConst41 + 1.0f));
		fConst43 = 2.0f * fConst42;
		float fConst44 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst45 = std::min<float>(3.4028235e+38f, 1.0f / (fConst44 + 1.0f));
		fConst46 = 2.0f * fConst44 * fConst45;
		float fConst47 = std::tan(std::max<float>(0.0f, std::min<float>(23561.945f / fConst0, 1.5676547f)));
		fConst48 = fConst47 * std::min<float>(3.4028235e+38f, 1.0f / (fConst47 + 1.0f));
		fConst49 = 2.0f * fConst48;
		float fConst50 = std::tan(std::max<float>(0.0f, std::min<float>(219.91148f / fConst0, 1.5676547f)));
		fConst51 = std::min<float>(3.4028235e+38f, 1.0f / (fConst50 + 1.0f));
		fConst52 = 2.0f * fConst50 * fConst51;
		float fConst53 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst54 = fConst53 * std::min<float>(3.4028235e+38f, 1.0f / (fConst53 + 1.0f));
		fConst55 = 2.0f * fConst54;
		float fConst56 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst57 = std::min<float>(3.4028235e+38f, 1.0f / (fConst56 + 1.0f));
		fConst58 = fConst56 * fConst57;
		fConst59 = 2.0f * fConst58;
		fConst60 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst61 = 2.0f * fConst60;
		fConst62 = 2.0f * fConst26;
		fConst63 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst64 = fConst24 * fConst63;
		fConst65 = 1153.7805f / fConst20;
		fConst66 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst67 = fConst17 * fConst66;
		fConst68 = 2827.4333f / fConst13;
		fConst69 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst70 = fConst10 * fConst69;
		fConst71 = 20111.867f / fConst6;
		fConst72 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst73 = 2.0f * fConst72;
		fConst74 = 2.0f * fConst1;
		fConst75 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst76 = 2.0f * fConst75;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.45f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.001f);
		fHslider3 = FAUSTFLOAT(36.0f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(4.0f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec39[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec40[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec37[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec35[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec33[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec31[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec29[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec27[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec25[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec21[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec22[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec23[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec19[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec41[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec16[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec12[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec13[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec6[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec7[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec3[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec4[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec0[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec1[l26] = 0.0f;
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
	virtual Fa_fuzzamp* clone() {
		return new Fa_fuzzamp();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Gate", &fHslider2, FAUSTFLOAT(0.001f), FAUSTFLOAT(0.0005f), FAUSTFLOAT(0.08f), FAUSTFLOAT(7.95e-05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider3, FAUSTFLOAT(36.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(58.0f), FAUSTFLOAT(0.052f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Presence", &fHslider5, FAUSTFLOAT(4.0f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.018f));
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
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = 1.0f / float(fHslider2);
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.0250625f * fSlow0;
		float fSlow14 = 0.0002256f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 6.25e-05f * fSlow15 + fSlow14 + fSlow13 + 0.0004812f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 9.1875e-07f * fSlow15 + fSlow2 * (1.2265872e-07f - fSlow6) + fSlow0 * (5.6541e-06f * fSlow2 + 2.48125e-06f) + 4.764e-08f;
		float fSlow21 = fSlow2 * (fSlow3 + 9.4752e-12f) + fSlow15 * (fSlow1 + 1.41e-10f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow17 * (fSlow20 + fConst29 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.0152437f;
		float fSlow23 = Fa_fuzzamp_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow18 * fSlow23 * (fSlow22 + fConst29 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst29 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst29 * fSlow7 * Fa_fuzzamp_faustpower2_f(fSlow4) * fSlow5 * Fa_fuzzamp_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = std::pow(1e+01f, 0.05f * (float(fHslider6) + -8.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec39[1]) ? fConst34 : fConst33);
			fRec39[0] = fTemp1 * (1.0f - fTemp2) + fRec39[1] * fTemp2;
			float fTemp3 = Fa_fuzzamp_faustpower2_f(std::min<float>(1.0f, fSlow11 * fRec39[0]));
			fVec0[0] = fTemp3;
			fRec40[0] = 0.98f * (fRec40[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp3));
			float fTemp4 = 0.5f * fTemp0 * (fRec40[0] + fTemp3) - fRec37[1];
			fRec37[0] = fRec37[1] + fConst37 * fTemp4;
			float fRec38 = fConst36 * fTemp4;
			float fTemp5 = tanhf(fSlow12 * fRec38 + 0.6f) - fRec35[1] - fConst32;
			fRec35[0] = fRec35[1] + fConst40 * fTemp5;
			float fRec36 = fConst39 * fTemp5;
			float fTemp6 = fRec36 - fRec33[1];
			fRec33[0] = fRec33[1] + fConst43 * fTemp6;
			float fRec34 = fRec33[1] + fConst42 * fTemp6;
			float fTemp7 = tanhf(6.0f * fRec34 + -0.5f) - fRec31[1] - fConst31;
			fRec31[0] = fRec31[1] + fConst46 * fTemp7;
			float fRec32 = fConst45 * fTemp7;
			float fTemp8 = fRec32 - fRec29[1];
			fRec29[0] = fRec29[1] + fConst49 * fTemp8;
			float fRec30 = fRec29[1] + fConst48 * fTemp8;
			float fTemp9 = tanhf(6.0f * fRec30 + 0.5f) - fRec27[1] - fConst30;
			fRec27[0] = fRec27[1] + fConst52 * fTemp9;
			float fRec28 = fConst51 * fTemp9;
			float fTemp10 = fRec28 - fRec25[1];
			fRec25[0] = fRec25[1] + fConst55 * fTemp10;
			float fRec26 = fRec25[1] + fConst54 * fTemp10;
			float fTemp11 = fRec21[1] + fSlow5 * (fSlow21 * fRec26 + fSlow10 * (fRec22[1] + fSlow9 * fRec23[1]));
			float fTemp12 = fSlow24 * fTemp11;
			float fTemp13 = fSlow9 * (fRec23[1] + fSlow28 * (fSlow16 * fRec26 - fSlow27 * fTemp11 - fSlow26 * fTemp11));
			fRec21[0] = 2.0f * (fRec21[1] + fSlow9 * (fTemp13 + fSlow25 * fRec26 + fRec22[1] - fTemp12)) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] + fTemp13) - fRec22[1];
			fRec23[0] = 2.0f * (fRec23[1] - fSlow29 * fTemp11) - fRec23[1];
			float fRec24 = fTemp12;
			float fTemp14 = tanhf(6.0f * fRec24 + 0.05f);
			float fTemp15 = fTemp14 - fRec19[1] - fConst28;
			fRec19[0] = fRec19[1] + fConst59 * fTemp15;
			float fRec20 = fConst57 * fTemp15;
			float fTemp16 = fTemp14 - fRec41[1] - fConst28;
			fRec41[0] = fRec41[1] + fConst59 * fTemp16;
			float fRec42 = fRec41[1] + fConst58 * fTemp16;
			float fTemp17 = fRec42 + fSlow30 * fRec20;
			float fTemp18 = fTemp17 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst61 * fTemp18;
			float fTemp19 = fRec15[1] + fConst60 * fTemp18;
			fRec16[0] = fRec16[1] + fConst62 * fTemp19;
			float fRec17 = fTemp19;
			float fRec18 = fRec16[1] + fConst26 * fTemp19;
			float fTemp20 = fTemp17 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp21 = fRec12[1] + fConst64 * fTemp20;
			fRec12[0] = 2.0f * fTemp21 - fRec12[1];
			float fTemp22 = fRec13[1] + fConst24 * fTemp21;
			fRec13[0] = 2.0f * fTemp22 - fRec13[1];
			float fRec14 = fConst63 * fTemp20 + fConst25 * (fConst25 * fTemp22 + fConst65 * fTemp21);
			float fTemp23 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp24 = fRec9[1] + fConst67 * fTemp23;
			fRec9[0] = 2.0f * fTemp24 - fRec9[1];
			float fTemp25 = fRec10[1] + fConst17 * fTemp24;
			fRec10[0] = 2.0f * fTemp25 - fRec10[1];
			float fRec11 = fConst66 * fTemp23 + fConst18 * (fConst18 * fTemp25 + fConst68 * fTemp24);
			float fTemp26 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp27 = fRec6[1] + fConst70 * fTemp26;
			fRec6[0] = 2.0f * fTemp27 - fRec6[1];
			float fTemp28 = fRec7[1] + fConst10 * fTemp27;
			fRec7[0] = 2.0f * fTemp28 - fRec7[1];
			float fRec8 = fConst69 * fTemp26 + fConst11 * (fConst11 * fTemp28 + fConst71 * fTemp27);
			float fTemp29 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst73 * fTemp29;
			float fTemp30 = fRec3[1] + fConst72 * fTemp29;
			fRec4[0] = fRec4[1] + fConst74 * fTemp30;
			float fRec5 = fRec4[1] + fConst1 * fTemp30;
			float fTemp31 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst76 * fTemp31;
			float fTemp32 = fRec0[1] + fConst75 * fTemp31;
			fRec1[0] = fRec1[1] + fConst74 * fTemp32;
			float fRec2 = fRec1[1] + fConst1 * fTemp32;
			float fTemp33 = fSlow31 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp33);
			output1[i0] = FAUSTFLOAT(fTemp33);
			fRec39[1] = fRec39[0];
			fVec0[1] = fVec0[0];
			fRec40[1] = fRec40[0];
			fRec37[1] = fRec37[0];
			fRec35[1] = fRec35[0];
			fRec33[1] = fRec33[0];
			fRec31[1] = fRec31[0];
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec25[1] = fRec25[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec19[1] = fRec19[0];
			fRec41[1] = fRec41[0];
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
dsp* makeFa_fuzzamp()    { return new Fa_fuzzamp(); }

/* link with : "" */
static float Fa_ac3_faustpower2_f(float value) {
	return value * value;
}
static float Fa_ac3_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_ac3 : public dsp {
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
	FAUSTFLOAT fHslider2;
	float fConst32;
	float fConst33;
	float fRec29[2];
	float fConst35;
	float fConst36;
	float fRec27[2];
	FAUSTFLOAT fHslider3;
	float fRec23[2];
	float fRec24[2];
	float fRec25[2];
	float fConst37;
	float fConst38;
	float fRec22[2];
	FAUSTFLOAT fHslider4;
	float fVec0[2];
	float fConst39;
	float fRec21[2];
	FAUSTFLOAT fHslider5;
	float fConst40;
	float fRec19[2];
	float fConst41;
	float fConst42;
	float fRec15[2];
	float fConst43;
	float fRec16[2];
	float fConst44;
	float fConst45;
	float fRec12[2];
	float fRec13[2];
	float fConst46;
	float fConst47;
	float fConst48;
	float fRec9[2];
	float fRec10[2];
	float fConst49;
	float fConst50;
	float fConst51;
	float fRec6[2];
	float fRec7[2];
	float fConst52;
	float fConst53;
	float fConst54;
	float fRec3[2];
	float fConst55;
	float fRec4[2];
	float fConst56;
	float fConst57;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[64];
	int iConst60;
	float fConst62;
	int iConst63;
	float fConst64;
	FAUSTFLOAT fHslider6;
 public:
	Fa_ac3() {}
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
		float fConst19 = std::max<float>(0.001f, std::min<float>(112.5f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 565.4867f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(212.05751f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = tanhf(0.12f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(0.3f);
		float fConst31 = std::tan(std::max<float>(0.0f, std::min<float>(188.49556f / fConst0, 1.5676547f)));
		fConst32 = std::min<float>(3.4028235e+38f, 1.0f / (fConst31 + 1.0f));
		fConst33 = 2.0f * fConst31 * fConst32;
		float fConst34 = std::tan(std::max<float>(0.0f, std::min<float>(37699.113f / fConst0, 1.5676547f)));
		fConst35 = fConst34 * std::min<float>(3.4028235e+38f, 1.0f / (fConst34 + 1.0f));
		fConst36 = 2.0f * fConst35;
		fConst37 = std::exp(-(7.142857f / fConst0));
		fConst38 = std::exp(-(2.5e+02f / fConst0));
		fConst39 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst40 = 3.1415927f / fConst0;
		fConst41 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst42 = 2.0f * fConst41;
		fConst43 = 2.0f * fConst26;
		fConst44 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst45 = fConst24 * fConst44;
		fConst46 = 798.7712f / fConst20;
		fConst47 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst48 = fConst17 * fConst47;
		fConst49 = 2733.1855f / fConst13;
		fConst50 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst51 = fConst10 * fConst50;
		fConst52 = 19441.47f / fConst6;
		fConst53 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst54 = 2.0f * fConst53;
		fConst55 = 2.0f * fConst1;
		fConst56 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst57 = 2.0f * fConst56;
		float fConst58 = std::max<float>(0.0f, 0.00021f * fConst0);
		int iConst59 = int(std::min<float>(257.0f, fConst58));
		iConst60 = std::min<int>(257, std::max<int>(0, iConst59 + 1));
		float fConst61 = std::floor(fConst58);
		fConst62 = fConst58 - fConst61;
		iConst63 = std::min<int>(257, std::max<int>(0, iConst59));
		fConst64 = fConst61 + (1.0f - fConst58);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(14.0f);
		fHslider3 = FAUSTFLOAT(0.65f);
		fHslider4 = FAUSTFLOAT(2.5f);
		fHslider5 = FAUSTFLOAT(4.5e+03f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec29[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec27[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec23[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec24[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec25[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec22[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec21[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec19[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec15[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec16[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec13[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec9[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec10[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec6[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec7[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec3[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec4[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec0[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec1[l20] = 0.0f;
		}
		IOTA0 = 0;
		for (int l21 = 0; l21 < 64; l21 = l21 + 1) {
			fRec2[l21] = 0.0f;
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
	virtual Fa_ac3* clone() {
		return new Fa_ac3();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(42.0f), FAUSTFLOAT(0.042f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider3, FAUSTFLOAT(0.65f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Sag", &fHslider4, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.009f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "scale", "log");
		ui_interface->declare(&fHslider5, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cut", &fHslider5, FAUSTFLOAT(4.5e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(10.8f));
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
		float fSlow1 = 2.42e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 2.662e-10f * fSlow0 - 2.662e-12f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -2.1538e-11f) + fSlow1 + 2.42e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 4.851e-08f * fSlow2;
		float fSlow7 = fSlow2 * (4.851e-06f * fSlow0 + -4.2449e-07f - fSlow6) + 4.972e-05f * fSlow0 + 7.172e-07f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.02205f * fSlow0;
		float fSlow13 = 0.00022f * fSlow2;
		float fSlow14 = float(fHslider3);
		float fSlow15 = 5e-05f * fSlow14 + fSlow13 + fSlow12 + 0.0002205f;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow17 = fSlow7 * fSlow4 * fSlow5;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = 2.2e-07f * fSlow14 + fSlow2 * (5.951e-08f - fSlow6) + fSlow0 * (4.851e-06f * fSlow2 + 1.32e-06f) + 1.32e-08f;
		float fSlow20 = fSlow2 * (fSlow3 + 2.662e-12f) + fSlow14 * (fSlow1 + 2.42e-11f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow16 * (fSlow19 + fConst29 * fSlow18 * fSlow15);
		float fSlow21 = fSlow13 + fSlow12 + 0.0046705f;
		float fSlow22 = Fa_ac3_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow17 * fSlow22 * (fSlow21 + fConst29 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst29 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst29 * fSlow7 * Fa_ac3_faustpower2_f(fSlow4) * fSlow5 * Fa_ac3_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = float(fHslider4);
		float fSlow30 = std::tan(std::max<float>(0.0f, std::min<float>(fConst40 * float(fHslider5), 1.5676547f)));
		float fSlow31 = fSlow30 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow30 + 1.0f));
		float fSlow32 = 2.0f * fSlow31;
		float fSlow33 = 0.6666667f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -5.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow11 * (float(input0[i0]) + float(input1[i0])) + 0.3f) - fRec29[1] - fConst30;
			fRec29[0] = fRec29[1] + fConst33 * fTemp0;
			float fRec30 = fConst32 * fTemp0;
			float fTemp1 = fRec30 - fRec27[1];
			fRec27[0] = fRec27[1] + fConst36 * fTemp1;
			float fRec28 = fRec27[1] + fConst35 * fTemp1;
			float fTemp2 = fRec23[1] + fSlow5 * (fSlow20 * fRec28 + fSlow10 * (fRec24[1] + fSlow9 * fRec25[1]));
			float fTemp3 = fSlow23 * fTemp2;
			float fTemp4 = fSlow9 * (fRec25[1] + fSlow27 * (fSlow15 * fRec28 - fSlow26 * fTemp2 - fSlow25 * fTemp2));
			fRec23[0] = 2.0f * (fRec23[1] + fSlow9 * (fTemp4 + fSlow24 * fRec28 + fRec24[1] - fTemp3)) - fRec23[1];
			fRec24[0] = 2.0f * (fRec24[1] + fTemp4) - fRec24[1];
			fRec25[0] = 2.0f * (fRec25[1] - fSlow28 * fTemp2) - fRec25[1];
			float fRec26 = fTemp3;
			float fTemp5 = std::fabs(1e+01f * fRec26);
			float fTemp6 = ((fTemp5 > fRec22[1]) ? fConst38 : fConst37);
			fRec22[0] = fTemp5 * (1.0f - fTemp6) + fRec22[1] * fTemp6;
			float fTemp7 = tanhf(22.0f * (fRec26 / (fSlow29 * fRec22[0] + 1.0f)) + 0.12f);
			float fTemp8 = 0.08f * Fa_ac3_faustpower2_f(fTemp7 - fConst28);
			fVec0[0] = fTemp7 - fTemp8 - fConst28;
			fRec21[0] = fConst39 * fRec21[1] + fTemp7 - (fTemp8 + fVec0[1]) - fConst28;
			float fTemp9 = fRec21[0] - fRec19[1];
			fRec19[0] = fRec19[1] + fSlow32 * fTemp9;
			float fRec20 = fRec19[1] + fSlow31 * fTemp9;
			float fTemp10 = fRec20 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst42 * fTemp10;
			float fTemp11 = fRec15[1] + fConst41 * fTemp10;
			fRec16[0] = fRec16[1] + fConst43 * fTemp11;
			float fRec17 = fTemp11;
			float fRec18 = fRec16[1] + fConst26 * fTemp11;
			float fTemp12 = fRec20 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp13 = fRec12[1] + fConst45 * fTemp12;
			fRec12[0] = 2.0f * fTemp13 - fRec12[1];
			float fTemp14 = fRec13[1] + fConst24 * fTemp13;
			fRec13[0] = 2.0f * fTemp14 - fRec13[1];
			float fRec14 = fConst44 * fTemp12 + fConst25 * (fConst25 * fTemp14 + fConst46 * fTemp13);
			float fTemp15 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp16 = fRec9[1] + fConst48 * fTemp15;
			fRec9[0] = 2.0f * fTemp16 - fRec9[1];
			float fTemp17 = fRec10[1] + fConst17 * fTemp16;
			fRec10[0] = 2.0f * fTemp17 - fRec10[1];
			float fRec11 = fConst47 * fTemp15 + fConst18 * (fConst18 * fTemp17 + fConst49 * fTemp16);
			float fTemp18 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp19 = fRec6[1] + fConst51 * fTemp18;
			fRec6[0] = 2.0f * fTemp19 - fRec6[1];
			float fTemp20 = fRec7[1] + fConst10 * fTemp19;
			fRec7[0] = 2.0f * fTemp20 - fRec7[1];
			float fRec8 = fConst50 * fTemp18 + fConst11 * (fConst11 * fTemp20 + fConst52 * fTemp19);
			float fTemp21 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst54 * fTemp21;
			float fTemp22 = fRec3[1] + fConst53 * fTemp21;
			fRec4[0] = fRec4[1] + fConst55 * fTemp22;
			float fRec5 = fRec4[1] + fConst1 * fTemp22;
			float fTemp23 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst57 * fTemp23;
			float fTemp24 = fRec0[1] + fConst56 * fTemp23;
			fRec1[0] = fRec1[1] + fConst55 * fTemp24;
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp24;
			float fTemp25 = fSlow33 * (fRec2[IOTA0 & 63] + 0.5f * (fConst64 * fRec2[(IOTA0 - iConst63) & 63] + fConst62 * fRec2[(IOTA0 - iConst60) & 63]));
			output0[i0] = FAUSTFLOAT(fTemp25);
			output1[i0] = FAUSTFLOAT(fTemp25);
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec22[1] = fRec22[0];
			fVec0[1] = fVec0[0];
			fRec21[1] = fRec21[0];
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
dsp* makeFa_ac3()    { return new Fa_ac3(); }

/* link with : "" */
static float Fa_ac1_faustpower2_f(float value) {
	return value * value;
}
static float Fa_ac1_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_ac1 : public dsp {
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
	FAUSTFLOAT fHslider2;
	float fConst32;
	float fConst33;
	float fRec29[2];
	float fConst35;
	float fConst36;
	float fRec27[2];
	FAUSTFLOAT fHslider3;
	float fRec23[2];
	float fRec24[2];
	float fRec25[2];
	float fConst37;
	float fConst38;
	float fRec22[2];
	FAUSTFLOAT fHslider4;
	float fVec0[2];
	float fConst39;
	float fRec21[2];
	FAUSTFLOAT fHslider5;
	float fConst40;
	float fRec19[2];
	float fConst41;
	float fConst42;
	float fRec15[2];
	float fConst43;
	float fRec16[2];
	float fConst44;
	float fConst45;
	float fRec12[2];
	float fRec13[2];
	float fConst46;
	float fConst47;
	float fConst48;
	float fRec9[2];
	float fRec10[2];
	float fConst49;
	float fConst50;
	float fConst51;
	float fRec6[2];
	float fRec7[2];
	float fConst52;
	float fConst53;
	float fConst54;
	float fRec3[2];
	float fConst55;
	float fRec4[2];
	float fConst56;
	float fConst57;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider6;
 public:
	Fa_ac1() {}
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
		float fConst19 = std::max<float>(0.001f, std::min<float>(118.75f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 596.9026f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(223.83847f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = tanhf(0.12f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(0.3f);
		float fConst31 = std::tan(std::max<float>(0.0f, std::min<float>(188.49556f / fConst0, 1.5676547f)));
		fConst32 = std::min<float>(3.4028235e+38f, 1.0f / (fConst31 + 1.0f));
		fConst33 = 2.0f * fConst31 * fConst32;
		float fConst34 = std::tan(std::max<float>(0.0f, std::min<float>(37699.113f / fConst0, 1.5676547f)));
		fConst35 = fConst34 * std::min<float>(3.4028235e+38f, 1.0f / (fConst34 + 1.0f));
		fConst36 = 2.0f * fConst35;
		fConst37 = std::exp(-(7.142857f / fConst0));
		fConst38 = std::exp(-(2.5e+02f / fConst0));
		fConst39 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst40 = 3.1415927f / fConst0;
		fConst41 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst42 = 2.0f * fConst41;
		fConst43 = 2.0f * fConst26;
		fConst44 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst45 = fConst24 * fConst44;
		fConst46 = 843.14734f / fConst20;
		fConst47 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst48 = fConst17 * fConst47;
		fConst49 = 2450.4424f / fConst13;
		fConst50 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst51 = fConst10 * fConst50;
		fConst52 = 15534.757f / fConst6;
		fConst53 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst54 = 2.0f * fConst53;
		fConst55 = 2.0f * fConst1;
		fConst56 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst57 = 2.0f * fConst56;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(18.0f);
		fHslider3 = FAUSTFLOAT(0.65f);
		fHslider4 = FAUSTFLOAT(4.0f);
		fHslider5 = FAUSTFLOAT(4.5e+03f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec29[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec27[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec23[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec24[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec25[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec22[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec21[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec19[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec15[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec16[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec13[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec9[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec10[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec6[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec7[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec3[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec4[l18] = 0.0f;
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
	virtual Fa_ac1* clone() {
		return new Fa_ac1();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(18.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(46.0f), FAUSTFLOAT(0.046f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider3, FAUSTFLOAT(0.65f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Sag", &fHslider4, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.009f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "scale", "log");
		ui_interface->declare(&fHslider5, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cut", &fHslider5, FAUSTFLOAT(4.5e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(10.8f));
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
		float fSlow1 = fSlow0 + 1.0f;
		float fSlow2 = float(fHslider1);
		float fSlow3 = fSlow0 - fSlow2;
		float fSlow4 = fSlow2 * (3.421299e-08f * fSlow3 + 2.3521432e-08f) + 1.069156e-08f * fSlow1;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 0.00022854915f * fSlow2;
		float fSlow7 = fSlow2 * (0.00022854915f * fSlow0 + 0.0001262183f - fSlow6) + 0.00010719478f * fSlow0 + 0.00010871476f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.01034f * fSlow2;
		float fSlow13 = float(fHslider3);
		float fSlow14 = 0.0001034f * fSlow13 + fSlow12 + 0.0221034f * fSlow1;
		float fSlow15 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow16 = fSlow7 * fSlow4 * fSlow5;
		float fSlow17 = fSlow16 * fSlow15;
		float fSlow18 = 1.51998e-06f * fSlow13 + fSlow2 * (0.00022961831f - fSlow6) + fSlow0 * (fSlow6 + 3.79478e-06f) + 3.79478e-06f;
		float fSlow19 = 3.421299e-08f * fSlow2 * (fSlow3 + 1.0f) + 1.069156e-08f * fSlow13 * (fSlow0 + (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow15 * (fSlow18 + fConst29 * fSlow17 * fSlow14);
		float fSlow20 = fSlow12 + 0.0221034f * fSlow0 + 0.0369068f;
		float fSlow21 = Fa_ac1_faustpower2_f(fSlow15);
		float fSlow22 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow16 * fSlow21 * (fSlow20 + fConst29 * fSlow17) + 1.0f) + 1.0f));
		float fSlow23 = fSlow18 * fSlow15;
		float fSlow24 = fConst29 * fSlow17 * fSlow22;
		float fSlow25 = fSlow20 * fSlow22;
		float fSlow26 = fSlow4 * fSlow21;
		float fSlow27 = fConst29 * fSlow7 * Fa_ac1_faustpower2_f(fSlow4) * fSlow5 * Fa_ac1_faustpower3_f(fSlow15) * fSlow22;
		float fSlow28 = float(fHslider4);
		float fSlow29 = std::tan(std::max<float>(0.0f, std::min<float>(fConst40 * float(fHslider5), 1.5676547f)));
		float fSlow30 = fSlow29 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow29 + 1.0f));
		float fSlow31 = 2.0f * fSlow30;
		float fSlow32 = std::pow(1e+01f, 0.05f * (float(fHslider6) + -5.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow11 * (float(input0[i0]) + float(input1[i0])) + 0.3f) - fRec29[1] - fConst30;
			fRec29[0] = fRec29[1] + fConst33 * fTemp0;
			float fRec30 = fConst32 * fTemp0;
			float fTemp1 = fRec30 - fRec27[1];
			fRec27[0] = fRec27[1] + fConst36 * fTemp1;
			float fRec28 = fRec27[1] + fConst35 * fTemp1;
			float fTemp2 = fRec23[1] + fSlow5 * (fSlow19 * fRec28 + fSlow10 * (fRec24[1] + fSlow9 * fRec25[1]));
			float fTemp3 = fSlow22 * fTemp2;
			float fTemp4 = fSlow9 * (fRec25[1] + fSlow26 * (fSlow14 * fRec28 - fSlow25 * fTemp2 - fSlow24 * fTemp2));
			fRec23[0] = 2.0f * (fRec23[1] + fSlow9 * (fTemp4 + fSlow23 * fRec28 + fRec24[1] - fTemp3)) - fRec23[1];
			fRec24[0] = 2.0f * (fRec24[1] + fTemp4) - fRec24[1];
			fRec25[0] = 2.0f * (fRec25[1] - fSlow27 * fTemp2) - fRec25[1];
			float fRec26 = fTemp3;
			float fTemp5 = std::fabs(1e+01f * fRec26);
			float fTemp6 = ((fTemp5 > fRec22[1]) ? fConst38 : fConst37);
			fRec22[0] = fTemp5 * (1.0f - fTemp6) + fRec22[1] * fTemp6;
			float fTemp7 = tanhf(22.0f * (fRec26 / (fSlow28 * fRec22[0] + 1.0f)) + 0.12f);
			float fTemp8 = 0.08f * Fa_ac1_faustpower2_f(fTemp7 - fConst28);
			fVec0[0] = fTemp7 - fTemp8 - fConst28;
			fRec21[0] = fConst39 * fRec21[1] + fTemp7 - (fTemp8 + fVec0[1]) - fConst28;
			float fTemp9 = fRec21[0] - fRec19[1];
			fRec19[0] = fRec19[1] + fSlow31 * fTemp9;
			float fRec20 = fRec19[1] + fSlow30 * fTemp9;
			float fTemp10 = fRec20 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst42 * fTemp10;
			float fTemp11 = fRec15[1] + fConst41 * fTemp10;
			fRec16[0] = fRec16[1] + fConst43 * fTemp11;
			float fRec17 = fTemp11;
			float fRec18 = fRec16[1] + fConst26 * fTemp11;
			float fTemp12 = fRec20 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp13 = fRec12[1] + fConst45 * fTemp12;
			fRec12[0] = 2.0f * fTemp13 - fRec12[1];
			float fTemp14 = fRec13[1] + fConst24 * fTemp13;
			fRec13[0] = 2.0f * fTemp14 - fRec13[1];
			float fRec14 = fConst44 * fTemp12 + fConst25 * (fConst25 * fTemp14 + fConst46 * fTemp13);
			float fTemp15 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp16 = fRec9[1] + fConst48 * fTemp15;
			fRec9[0] = 2.0f * fTemp16 - fRec9[1];
			float fTemp17 = fRec10[1] + fConst17 * fTemp16;
			fRec10[0] = 2.0f * fTemp17 - fRec10[1];
			float fRec11 = fConst47 * fTemp15 + fConst18 * (fConst18 * fTemp17 + fConst49 * fTemp16);
			float fTemp18 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp19 = fRec6[1] + fConst51 * fTemp18;
			fRec6[0] = 2.0f * fTemp19 - fRec6[1];
			float fTemp20 = fRec7[1] + fConst10 * fTemp19;
			fRec7[0] = 2.0f * fTemp20 - fRec7[1];
			float fRec8 = fConst50 * fTemp18 + fConst11 * (fConst11 * fTemp20 + fConst52 * fTemp19);
			float fTemp21 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst54 * fTemp21;
			float fTemp22 = fRec3[1] + fConst53 * fTemp21;
			fRec4[0] = fRec4[1] + fConst55 * fTemp22;
			float fRec5 = fRec4[1] + fConst1 * fTemp22;
			float fTemp23 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst57 * fTemp23;
			float fTemp24 = fRec0[1] + fConst56 * fTemp23;
			fRec1[0] = fRec1[1] + fConst55 * fTemp24;
			float fRec2 = fRec1[1] + fConst1 * fTemp24;
			float fTemp25 = fSlow32 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp25);
			output1[i0] = FAUSTFLOAT(fTemp25);
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec22[1] = fRec22[0];
			fVec0[1] = fVec0[0];
			fRec21[1] = fRec21[0];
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
dsp* makeFa_ac1()    { return new Fa_ac1(); }

/* link with : "" */
static float Fa_matchl_faustpower2_f(float value) {
	return value * value;
}
static float Fa_matchl_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_matchl : public dsp {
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
	FAUSTFLOAT fHslider2;
	float fConst32;
	float fConst33;
	float fRec29[2];
	float fConst35;
	float fConst36;
	float fRec27[2];
	FAUSTFLOAT fHslider3;
	float fRec23[2];
	float fRec24[2];
	float fRec25[2];
	float fConst37;
	float fConst38;
	float fRec22[2];
	FAUSTFLOAT fHslider4;
	float fVec0[2];
	float fConst39;
	float fRec21[2];
	FAUSTFLOAT fHslider5;
	float fConst40;
	float fRec19[2];
	float fConst41;
	float fConst42;
	float fRec15[2];
	float fConst43;
	float fRec16[2];
	float fConst44;
	float fConst45;
	float fRec12[2];
	float fRec13[2];
	float fConst46;
	float fConst47;
	float fConst48;
	float fRec9[2];
	float fRec10[2];
	float fConst49;
	float fConst50;
	float fConst51;
	float fRec6[2];
	float fRec7[2];
	float fConst52;
	float fConst53;
	float fConst54;
	float fRec3[2];
	float fConst55;
	float fRec4[2];
	float fConst56;
	float fConst57;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider6;
 public:
	Fa_matchl() {}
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
		float fConst19 = std::max<float>(0.001f, std::min<float>(118.75f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 596.9026f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(223.83847f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = tanhf(0.12f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(0.18f);
		float fConst31 = std::tan(std::max<float>(0.0f, std::min<float>(188.49556f / fConst0, 1.5676547f)));
		fConst32 = std::min<float>(3.4028235e+38f, 1.0f / (fConst31 + 1.0f));
		fConst33 = 2.0f * fConst31 * fConst32;
		float fConst34 = std::tan(std::max<float>(0.0f, std::min<float>(37699.113f / fConst0, 1.5676547f)));
		fConst35 = fConst34 * std::min<float>(3.4028235e+38f, 1.0f / (fConst34 + 1.0f));
		fConst36 = 2.0f * fConst35;
		fConst37 = std::exp(-(7.142857f / fConst0));
		fConst38 = std::exp(-(2.5e+02f / fConst0));
		fConst39 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst40 = 3.1415927f / fConst0;
		fConst41 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst42 = 2.0f * fConst41;
		fConst43 = 2.0f * fConst26;
		fConst44 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst45 = fConst24 * fConst44;
		fConst46 = 843.14734f / fConst20;
		fConst47 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst48 = fConst17 * fConst47;
		fConst49 = 2450.4424f / fConst13;
		fConst50 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst51 = fConst10 * fConst50;
		fConst52 = 15534.757f / fConst6;
		fConst53 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst54 = 2.0f * fConst53;
		fConst55 = 2.0f * fConst1;
		fConst56 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst57 = 2.0f * fConst56;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(12.0f);
		fHslider3 = FAUSTFLOAT(0.65f);
		fHslider4 = FAUSTFLOAT(1.4f);
		fHslider5 = FAUSTFLOAT(6.5e+03f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec29[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec27[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec23[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec24[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec25[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec22[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec21[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec19[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec15[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec16[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec13[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec9[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec10[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec6[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec7[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec3[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec4[l18] = 0.0f;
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
	virtual Fa_matchl* clone() {
		return new Fa_matchl();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.04f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider3, FAUSTFLOAT(0.65f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Sag", &fHslider4, FAUSTFLOAT(1.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.009f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "scale", "log");
		ui_interface->declare(&fHslider5, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cut", &fHslider5, FAUSTFLOAT(6.5e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(10.8f));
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
		float fSlow1 = 2.42e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 2.662e-10f * fSlow0 - 2.662e-12f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -2.1538e-11f) + fSlow1 + 2.42e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 4.851e-08f * fSlow2;
		float fSlow7 = fSlow2 * (4.851e-06f * fSlow0 + -4.2449e-07f - fSlow6) + 4.972e-05f * fSlow0 + 7.172e-07f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.02205f * fSlow0;
		float fSlow13 = 0.00022f * fSlow2;
		float fSlow14 = float(fHslider3);
		float fSlow15 = 5e-05f * fSlow14 + fSlow13 + fSlow12 + 0.0002205f;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow17 = fSlow7 * fSlow4 * fSlow5;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = 2.2e-07f * fSlow14 + fSlow2 * (5.951e-08f - fSlow6) + fSlow0 * (4.851e-06f * fSlow2 + 1.32e-06f) + 1.32e-08f;
		float fSlow20 = fSlow2 * (fSlow3 + 2.662e-12f) + fSlow14 * (fSlow1 + 2.42e-11f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow16 * (fSlow19 + fConst29 * fSlow18 * fSlow15);
		float fSlow21 = fSlow13 + fSlow12 + 0.0046705f;
		float fSlow22 = Fa_matchl_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow17 * fSlow22 * (fSlow21 + fConst29 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst29 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst29 * fSlow7 * Fa_matchl_faustpower2_f(fSlow4) * fSlow5 * Fa_matchl_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = float(fHslider4);
		float fSlow30 = std::tan(std::max<float>(0.0f, std::min<float>(fConst40 * float(fHslider5), 1.5676547f)));
		float fSlow31 = fSlow30 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow30 + 1.0f));
		float fSlow32 = 2.0f * fSlow31;
		float fSlow33 = std::pow(1e+01f, 0.05f * (float(fHslider6) + -5.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow11 * (float(input0[i0]) + float(input1[i0])) + 0.18f) - fRec29[1] - fConst30;
			fRec29[0] = fRec29[1] + fConst33 * fTemp0;
			float fRec30 = fConst32 * fTemp0;
			float fTemp1 = fRec30 - fRec27[1];
			fRec27[0] = fRec27[1] + fConst36 * fTemp1;
			float fRec28 = fRec27[1] + fConst35 * fTemp1;
			float fTemp2 = fRec23[1] + fSlow5 * (fSlow20 * fRec28 + fSlow10 * (fRec24[1] + fSlow9 * fRec25[1]));
			float fTemp3 = fSlow23 * fTemp2;
			float fTemp4 = fSlow9 * (fRec25[1] + fSlow27 * (fSlow15 * fRec28 - fSlow26 * fTemp2 - fSlow25 * fTemp2));
			fRec23[0] = 2.0f * (fRec23[1] + fSlow9 * (fTemp4 + fSlow24 * fRec28 + fRec24[1] - fTemp3)) - fRec23[1];
			fRec24[0] = 2.0f * (fRec24[1] + fTemp4) - fRec24[1];
			fRec25[0] = 2.0f * (fRec25[1] - fSlow28 * fTemp2) - fRec25[1];
			float fRec26 = fTemp3;
			float fTemp5 = std::fabs(1e+01f * fRec26);
			float fTemp6 = ((fTemp5 > fRec22[1]) ? fConst38 : fConst37);
			fRec22[0] = fTemp5 * (1.0f - fTemp6) + fRec22[1] * fTemp6;
			float fTemp7 = tanhf(22.0f * (fRec26 / (fSlow29 * fRec22[0] + 1.0f)) + 0.12f);
			float fTemp8 = 0.08f * Fa_matchl_faustpower2_f(fTemp7 - fConst28);
			fVec0[0] = fTemp7 - fTemp8 - fConst28;
			fRec21[0] = fConst39 * fRec21[1] + fTemp7 - (fTemp8 + fVec0[1]) - fConst28;
			float fTemp9 = fRec21[0] - fRec19[1];
			fRec19[0] = fRec19[1] + fSlow32 * fTemp9;
			float fRec20 = fRec19[1] + fSlow31 * fTemp9;
			float fTemp10 = fRec20 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst42 * fTemp10;
			float fTemp11 = fRec15[1] + fConst41 * fTemp10;
			fRec16[0] = fRec16[1] + fConst43 * fTemp11;
			float fRec17 = fTemp11;
			float fRec18 = fRec16[1] + fConst26 * fTemp11;
			float fTemp12 = fRec20 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp13 = fRec12[1] + fConst45 * fTemp12;
			fRec12[0] = 2.0f * fTemp13 - fRec12[1];
			float fTemp14 = fRec13[1] + fConst24 * fTemp13;
			fRec13[0] = 2.0f * fTemp14 - fRec13[1];
			float fRec14 = fConst44 * fTemp12 + fConst25 * (fConst25 * fTemp14 + fConst46 * fTemp13);
			float fTemp15 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp16 = fRec9[1] + fConst48 * fTemp15;
			fRec9[0] = 2.0f * fTemp16 - fRec9[1];
			float fTemp17 = fRec10[1] + fConst17 * fTemp16;
			fRec10[0] = 2.0f * fTemp17 - fRec10[1];
			float fRec11 = fConst47 * fTemp15 + fConst18 * (fConst18 * fTemp17 + fConst49 * fTemp16);
			float fTemp18 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp19 = fRec6[1] + fConst51 * fTemp18;
			fRec6[0] = 2.0f * fTemp19 - fRec6[1];
			float fTemp20 = fRec7[1] + fConst10 * fTemp19;
			fRec7[0] = 2.0f * fTemp20 - fRec7[1];
			float fRec8 = fConst50 * fTemp18 + fConst11 * (fConst11 * fTemp20 + fConst52 * fTemp19);
			float fTemp21 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst54 * fTemp21;
			float fTemp22 = fRec3[1] + fConst53 * fTemp21;
			fRec4[0] = fRec4[1] + fConst55 * fTemp22;
			float fRec5 = fRec4[1] + fConst1 * fTemp22;
			float fTemp23 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst57 * fTemp23;
			float fTemp24 = fRec0[1] + fConst56 * fTemp23;
			fRec1[0] = fRec1[1] + fConst55 * fTemp24;
			float fRec2 = fRec1[1] + fConst1 * fTemp24;
			float fTemp25 = fSlow33 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp25);
			output1[i0] = FAUSTFLOAT(fTemp25);
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec22[1] = fRec22[0];
			fVec0[1] = fVec0[0];
			fRec21[1] = fRec21[0];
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
dsp* makeFa_matchl()    { return new Fa_matchl(); }

/* link with : "" */
static float Fa_garage_faustpower2_f(float value) {
	return value * value;
}
static float Fa_garage_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_garage : public dsp {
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
	FAUSTFLOAT fHslider2;
	float fConst32;
	float fConst33;
	float fRec29[2];
	float fConst35;
	float fConst36;
	float fRec27[2];
	FAUSTFLOAT fHslider3;
	float fRec23[2];
	float fRec24[2];
	float fRec25[2];
	float fConst37;
	float fConst38;
	float fRec22[2];
	FAUSTFLOAT fHslider4;
	float fVec0[2];
	float fConst39;
	float fRec21[2];
	FAUSTFLOAT fHslider5;
	float fConst40;
	float fRec19[2];
	float fConst41;
	float fConst42;
	float fRec15[2];
	float fConst43;
	float fRec16[2];
	float fConst44;
	float fConst45;
	float fRec12[2];
	float fRec13[2];
	float fConst46;
	float fConst47;
	float fConst48;
	float fRec9[2];
	float fRec10[2];
	float fConst49;
	float fConst50;
	float fConst51;
	float fRec6[2];
	float fRec7[2];
	float fConst52;
	float fConst53;
	float fConst54;
	float fRec3[2];
	float fConst55;
	float fRec4[2];
	float fConst56;
	float fConst57;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider6;
 public:
	Fa_garage() {}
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
		float fConst5 = std::max<float>(0.001f, std::min<float>(2.3e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 8670.796f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(414.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 3061.956f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		float fConst19 = std::max<float>(0.001f, std::min<float>(225.0f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 1130.9734f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(424.11502f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = tanhf(0.12f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(0.5f);
		float fConst31 = std::tan(std::max<float>(0.0f, std::min<float>(188.49556f / fConst0, 1.5676547f)));
		fConst32 = std::min<float>(3.4028235e+38f, 1.0f / (fConst31 + 1.0f));
		fConst33 = 2.0f * fConst31 * fConst32;
		float fConst34 = std::tan(std::max<float>(0.0f, std::min<float>(37699.113f / fConst0, 1.5676547f)));
		fConst35 = fConst34 * std::min<float>(3.4028235e+38f, 1.0f / (fConst34 + 1.0f));
		fConst36 = 2.0f * fConst35;
		fConst37 = std::exp(-(7.142857f / fConst0));
		fConst38 = std::exp(-(2.5e+02f / fConst0));
		fConst39 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst40 = 3.1415927f / fConst0;
		fConst41 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst42 = 2.0f * fConst41;
		fConst43 = 2.0f * fConst26;
		fConst44 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst45 = fConst24 * fConst44;
		fConst46 = 2011.1866f / fConst20;
		fConst47 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst48 = fConst17 * fConst47;
		fConst49 = 2167.699f / fConst13;
		fConst50 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst51 = fConst10 * fConst50;
		fConst52 = 17300.512f / fConst6;
		fConst53 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst54 = 2.0f * fConst53;
		fConst55 = 2.0f * fConst1;
		fConst56 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst57 = 2.0f * fConst56;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(2e+01f);
		fHslider3 = FAUSTFLOAT(0.65f);
		fHslider4 = FAUSTFLOAT(5.0f);
		fHslider5 = FAUSTFLOAT(3.2e+03f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec29[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec27[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec23[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec24[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec25[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec22[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec21[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec19[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec15[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec16[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec13[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec9[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec10[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec6[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec7[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec3[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec4[l18] = 0.0f;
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
	virtual Fa_garage* clone() {
		return new Fa_garage();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider3, FAUSTFLOAT(0.65f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Sag", &fHslider4, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.009f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "scale", "log");
		ui_interface->declare(&fHslider5, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cut", &fHslider5, FAUSTFLOAT(3.2e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(10.8f));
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
		float fSlow22 = Fa_garage_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow17 * fSlow22 * (fSlow21 + fConst29 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst29 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst29 * fSlow7 * Fa_garage_faustpower2_f(fSlow4) * fSlow5 * Fa_garage_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = float(fHslider4);
		float fSlow30 = std::tan(std::max<float>(0.0f, std::min<float>(fConst40 * float(fHslider5), 1.5676547f)));
		float fSlow31 = fSlow30 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow30 + 1.0f));
		float fSlow32 = 2.0f * fSlow31;
		float fSlow33 = std::pow(1e+01f, 0.05f * (float(fHslider6) + -5.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(0.5f * (fSlow11 * (float(input0[i0]) + float(input1[i0])) + 1.0f)) - fRec29[1] - fConst30;
			fRec29[0] = fRec29[1] + fConst33 * fTemp0;
			float fRec30 = fConst32 * fTemp0;
			float fTemp1 = fRec30 - fRec27[1];
			fRec27[0] = fRec27[1] + fConst36 * fTemp1;
			float fRec28 = fRec27[1] + fConst35 * fTemp1;
			float fTemp2 = fRec23[1] + fSlow5 * (fSlow20 * fRec28 + fSlow10 * (fRec24[1] + fSlow9 * fRec25[1]));
			float fTemp3 = fSlow23 * fTemp2;
			float fTemp4 = fSlow9 * (fRec25[1] + fSlow27 * (fSlow15 * fRec28 - fSlow26 * fTemp2 - fSlow25 * fTemp2));
			fRec23[0] = 2.0f * (fRec23[1] + fSlow9 * (fTemp4 + fSlow24 * fRec28 + fRec24[1] - fTemp3)) - fRec23[1];
			fRec24[0] = 2.0f * (fRec24[1] + fTemp4) - fRec24[1];
			fRec25[0] = 2.0f * (fRec25[1] - fSlow28 * fTemp2) - fRec25[1];
			float fRec26 = fTemp3;
			float fTemp5 = std::fabs(1e+01f * fRec26);
			float fTemp6 = ((fTemp5 > fRec22[1]) ? fConst38 : fConst37);
			fRec22[0] = fTemp5 * (1.0f - fTemp6) + fRec22[1] * fTemp6;
			float fTemp7 = tanhf(22.0f * (fRec26 / (fSlow29 * fRec22[0] + 1.0f)) + 0.12f);
			float fTemp8 = 0.08f * Fa_garage_faustpower2_f(fTemp7 - fConst28);
			fVec0[0] = fTemp7 - fTemp8 - fConst28;
			fRec21[0] = fConst39 * fRec21[1] + fTemp7 - (fTemp8 + fVec0[1]) - fConst28;
			float fTemp9 = fRec21[0] - fRec19[1];
			fRec19[0] = fRec19[1] + fSlow32 * fTemp9;
			float fRec20 = fRec19[1] + fSlow31 * fTemp9;
			float fTemp10 = fRec20 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst42 * fTemp10;
			float fTemp11 = fRec15[1] + fConst41 * fTemp10;
			fRec16[0] = fRec16[1] + fConst43 * fTemp11;
			float fRec17 = fTemp11;
			float fRec18 = fRec16[1] + fConst26 * fTemp11;
			float fTemp12 = fRec20 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp13 = fRec12[1] + fConst45 * fTemp12;
			fRec12[0] = 2.0f * fTemp13 - fRec12[1];
			float fTemp14 = fRec13[1] + fConst24 * fTemp13;
			fRec13[0] = 2.0f * fTemp14 - fRec13[1];
			float fRec14 = fConst44 * fTemp12 + fConst25 * (fConst25 * fTemp14 + fConst46 * fTemp13);
			float fTemp15 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp16 = fRec9[1] + fConst48 * fTemp15;
			fRec9[0] = 2.0f * fTemp16 - fRec9[1];
			float fTemp17 = fRec10[1] + fConst17 * fTemp16;
			fRec10[0] = 2.0f * fTemp17 - fRec10[1];
			float fRec11 = fConst47 * fTemp15 + fConst18 * (fConst18 * fTemp17 + fConst49 * fTemp16);
			float fTemp18 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp19 = fRec6[1] + fConst51 * fTemp18;
			fRec6[0] = 2.0f * fTemp19 - fRec6[1];
			float fTemp20 = fRec7[1] + fConst10 * fTemp19;
			fRec7[0] = 2.0f * fTemp20 - fRec7[1];
			float fRec8 = fConst50 * fTemp18 + fConst11 * (fConst11 * fTemp20 + fConst52 * fTemp19);
			float fTemp21 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst54 * fTemp21;
			float fTemp22 = fRec3[1] + fConst53 * fTemp21;
			fRec4[0] = fRec4[1] + fConst55 * fTemp22;
			float fRec5 = fRec4[1] + fConst1 * fTemp22;
			float fTemp23 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst57 * fTemp23;
			float fTemp24 = fRec0[1] + fConst56 * fTemp23;
			fRec1[0] = fRec1[1] + fConst55 * fTemp24;
			float fRec2 = fRec1[1] + fConst1 * fTemp24;
			float fTemp25 = fSlow33 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp25);
			output1[i0] = FAUSTFLOAT(fTemp25);
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec22[1] = fRec22[0];
			fVec0[1] = fVec0[0];
			fRec21[1] = fRec21[0];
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
dsp* makeFa_garage()    { return new Fa_garage(); }
