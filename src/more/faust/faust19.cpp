// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

/* link with : "" */
static float Fa_velv_faustpower2_f(float value) {
	return value * value;
}
static float Fa_velv_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_velv : public dsp {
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
	Fa_velv() {}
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
		float fConst19 = std::max<float>(0.001f, std::min<float>(131.25f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 659.73444f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(247.40042f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = tanhf(0.12f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(0.25f);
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
		fConst46 = 879.77f / fConst20;
		fConst47 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst48 = fConst17 * fConst47;
		fConst49 = 3015.929f / fConst13;
		fConst50 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst51 = fConst10 * fConst50;
		fConst52 = 24070.277f / fConst6;
		fConst53 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst54 = 2.0f * fConst53;
		fConst55 = 2.0f * fConst1;
		fConst56 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst57 = 2.0f * fConst56;
		float fConst58 = std::max<float>(0.0f, 0.00024f * fConst0);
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
		fHslider2 = FAUSTFLOAT(15.0f);
		fHslider3 = FAUSTFLOAT(0.65f);
		fHslider4 = FAUSTFLOAT(2.5f);
		fHslider5 = FAUSTFLOAT(7.5e+03f);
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
	virtual Fa_velv* clone() {
		return new Fa_velv();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(15.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(43.0f), FAUSTFLOAT(0.043f));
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
		ui_interface->addHorizontalSlider("Cut", &fHslider5, FAUSTFLOAT(7.5e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(10.8f));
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
		float fSlow11 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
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
		float fSlow22 = Fa_velv_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow17 * fSlow22 * (fSlow21 + fConst29 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst29 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst29 * fSlow7 * Fa_velv_faustpower2_f(fSlow4) * fSlow5 * Fa_velv_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = float(fHslider4);
		float fSlow30 = std::tan(std::max<float>(0.0f, std::min<float>(fConst40 * float(fHslider5), 1.5676547f)));
		float fSlow31 = fSlow30 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow30 + 1.0f));
		float fSlow32 = 2.0f * fSlow31;
		float fSlow33 = 0.625f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -5.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow11 * (float(input0[i0]) + float(input1[i0])) + 0.25f) - fRec29[1] - fConst30;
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
			float fTemp8 = 0.08f * Fa_velv_faustpower2_f(fTemp7 - fConst28);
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
			float fTemp25 = fSlow33 * (fRec2[IOTA0 & 63] + 0.6f * (fConst64 * fRec2[(IOTA0 - iConst63) & 63] + fConst62 * fRec2[(IOTA0 - iConst60) & 63]));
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
dsp* makeFa_velv()    { return new Fa_velv(); }

static float Fa_jc_faustpower5_f(float value) {
	return value * value * value * value * value;
}
class Fa_jc : public dsp {
 private:
	int iVec0[2];
	int fSampleRate;
	float fConst0;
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
	int iRec19[2];
	int iRec20[2];
	FAUSTFLOAT fHslider1;
	float fConst30;
	FAUSTFLOAT fHslider2;
	float fConst32;
	float fConst33;
	FAUSTFLOAT fHslider3;
	float fConst35;
	float fConst36;
	float fConst37;
	float fRec26[2];
	FAUSTFLOAT fHslider4;
	float fRec28[2];
	float fRec23[2];
	float fRec24[2];
	float fConst39;
	float fConst40;
	float fConst41;
	float fRec21[2];
	FAUSTFLOAT fHslider5;
	float fRec30[2];
	int IOTA0;
	float fVec1[2048];
	int iConst42;
	float fConst43;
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
	float fRec2[64];
	int iConst63;
	float fConst65;
	int iConst66;
	float fConst67;
	FAUSTFLOAT fHslider6;
 public:
	Fa_jc() {}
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
		fConst28 = 1.0f / fConst0;
		float fConst29 = 0.5f * fConst0;
		fConst30 = fConst29 + -2.0f;
		float fConst31 = std::max<float>(0.001f, std::min<float>(6e+02f, fConst4)) / fConst0;
		fConst32 = 3769.9111f / (fConst0 * std::sin(6.2831855f * fConst31));
		fConst33 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst31, 1.5676547f)));
		float fConst34 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst35 = std::min<float>(3.4028235e+38f, 1.0f / (fConst34 + 1.0f));
		fConst36 = fConst34 * fConst35;
		fConst37 = 2.0f * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = fConst38 * fConst39;
		fConst41 = 2.0f * fConst40;
		iConst42 = int(fConst29) + 1;
		fConst43 = float(iConst42);
		fConst44 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst45 = 2.0f * fConst44;
		fConst46 = 2.0f * fConst26;
		fConst47 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst48 = fConst24 * fConst47;
		fConst49 = 798.7712f / fConst20;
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
		fHslider0 = FAUSTFLOAT(0.7f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(-3.0f);
		fHslider3 = FAUSTFLOAT(6.0f);
		fHslider4 = FAUSTFLOAT(2.0f);
		fHslider5 = FAUSTFLOAT(3.0f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec19[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec20[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec26[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec28[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec23[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec24[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec21[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec30[l8] = 0.0f;
		}
		IOTA0 = 0;
		for (int l9 = 0; l9 < 2048; l9 = l9 + 1) {
			fVec1[l9] = 0.0f;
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
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec9[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec10[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec6[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec7[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec3[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec4[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec0[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec1[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 64; l22 = l22 + 1) {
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
	virtual Fa_jc* clone() {
		return new Fa_jc();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider3, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(36.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Bass", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Middle", &fHslider2, FAUSTFLOAT(-3.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider5, "4", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Treble", &fHslider5, FAUSTFLOAT(3.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider1, "5", "");
		ui_interface->addHorizontalSlider("Chorus", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "6", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider0, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.1f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0059f));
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
		float fSlow0 = fConst28 * float(fHslider0);
		float fSlow1 = 1.0737418e+09f * (fSlow0 - std::rint(fSlow0));
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(16777216.0f * (fSlow1 - fSlow2));
		int iSlow4 = int(fSlow2);
		float fSlow5 = 0.0016f * float(fHslider1);
		float fSlow6 = float(fHslider2);
		int iSlow7 = fSlow6 > 0.0f;
		float fSlow8 = fConst32 * std::pow(1e+01f, 0.05f * std::fabs(fSlow6));
		float fSlow9 = ((iSlow7) ? fConst32 : fSlow8);
		float fSlow10 = std::min<float>(3.4028235e+38f, 1.0f / (fConst33 * (fConst33 + fSlow9) + 1.0f));
		float fSlow11 = std::max<float>(std::fabs(fSlow9), 1.0f);
		float fSlow12 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = std::pow(1e+01f, 0.05f * float(fHslider4));
		float fSlow14 = ((iSlow7) ? fSlow8 : fConst32);
		float fSlow15 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow16 = 0.6666667f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec20[1];
			iRec19[0] = ((iTemp0) ? 0 : (iSlow4 + iRec19[1] + (iTemp1 >> 24)) & 1073741823);
			iRec20[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * (2.0f * (1.0f - std::fabs(1.1920929e-07f * float(iRec19[0] >> 6) + -1.0f)) + -1.0f) + 0.006f), fConst30));
			float fTemp3 = std::floor(fTemp2);
			float fTemp4 = float(input0[i0]) + float(input1[i0]);
			float fTemp5 = fSlow12 * (fTemp4 / std::pow(Fa_jc_faustpower5_f(std::fabs(fSlow12 * fTemp4)) + 1.0f, 0.2f));
			float fTemp6 = fTemp5 - fRec26[1];
			fRec26[0] = fRec26[1] + fConst37 * fTemp6;
			float fRec27 = fRec26[1] + fConst36 * fTemp6;
			float fTemp7 = fTemp5 - fRec28[1];
			fRec28[0] = fRec28[1] + fConst37 * fTemp7;
			float fRec29 = fConst35 * fTemp7;
			float fTemp8 = fRec29 + fSlow13 * fRec27 - (fSlow9 * fRec23[1] + (fConst33 * fSlow11 * fRec23[1] + fRec24[1]) / fSlow11) / fSlow11;
			float fTemp9 = fRec23[1] + fConst33 * fSlow11 * fTemp8 * fSlow10;
			fRec23[0] = 2.0f * fTemp9 - fRec23[1];
			float fTemp10 = fRec24[1] + fConst33 * fSlow11 * fTemp9;
			fRec24[0] = 2.0f * fTemp10 - fRec24[1];
			float fRec25 = fTemp8 * fSlow10 + (fTemp9 * fSlow14 + fTemp10 / fSlow11) / fSlow11;
			float fTemp11 = fRec25 - fRec21[1];
			fRec21[0] = fRec21[1] + fConst41 * fTemp11;
			float fRec22 = fConst39 * fTemp11;
			float fTemp12 = fRec25 - fRec30[1];
			fRec30[0] = fRec30[1] + fConst41 * fTemp12;
			float fRec31 = fRec30[1] + fConst40 * fTemp12;
			float fTemp13 = fRec31 + fSlow15 * fRec22;
			fVec1[IOTA0 & 2047] = fTemp13;
			int iTemp14 = int(std::min<float>(fConst43, fTemp2));
			float fTemp15 = 0.7f * ((fTemp2 - fTemp3) * fVec1[(IOTA0 - std::min<int>(iConst42, std::max<int>(0, iTemp14 + 1))) & 2047] + fTemp13 + fVec1[(IOTA0 - std::min<int>(iConst42, std::max<int>(0, iTemp14))) & 2047] * (fTemp3 + (1.0f - fTemp2)));
			float fTemp16 = fTemp15 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst45 * fTemp16;
			float fTemp17 = fRec15[1] + fConst44 * fTemp16;
			fRec16[0] = fRec16[1] + fConst46 * fTemp17;
			float fRec17 = fTemp17;
			float fRec18 = fRec16[1] + fConst26 * fTemp17;
			float fTemp18 = fTemp15 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp19 = fRec12[1] + fConst48 * fTemp18;
			fRec12[0] = 2.0f * fTemp19 - fRec12[1];
			float fTemp20 = fRec13[1] + fConst24 * fTemp19;
			fRec13[0] = 2.0f * fTemp20 - fRec13[1];
			float fRec14 = fConst47 * fTemp18 + fConst25 * (fConst25 * fTemp20 + fConst49 * fTemp19);
			float fTemp21 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp22 = fRec9[1] + fConst51 * fTemp21;
			fRec9[0] = 2.0f * fTemp22 - fRec9[1];
			float fTemp23 = fRec10[1] + fConst17 * fTemp22;
			fRec10[0] = 2.0f * fTemp23 - fRec10[1];
			float fRec11 = fConst50 * fTemp21 + fConst18 * (fConst18 * fTemp23 + fConst52 * fTemp22);
			float fTemp24 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp25 = fRec6[1] + fConst54 * fTemp24;
			fRec6[0] = 2.0f * fTemp25 - fRec6[1];
			float fTemp26 = fRec7[1] + fConst10 * fTemp25;
			fRec7[0] = 2.0f * fTemp26 - fRec7[1];
			float fRec8 = fConst53 * fTemp24 + fConst11 * (fConst11 * fTemp26 + fConst55 * fTemp25);
			float fTemp27 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst57 * fTemp27;
			float fTemp28 = fRec3[1] + fConst56 * fTemp27;
			fRec4[0] = fRec4[1] + fConst58 * fTemp28;
			float fRec5 = fRec4[1] + fConst1 * fTemp28;
			float fTemp29 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst60 * fTemp29;
			float fTemp30 = fRec0[1] + fConst59 * fTemp29;
			fRec1[0] = fRec1[1] + fConst58 * fTemp30;
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp30;
			float fTemp31 = fSlow16 * (fRec2[IOTA0 & 63] + 0.5f * (fConst67 * fRec2[(IOTA0 - iConst66) & 63] + fConst65 * fRec2[(IOTA0 - iConst63) & 63]));
			output0[i0] = FAUSTFLOAT(fTemp31);
			output1[i0] = FAUSTFLOAT(fTemp31);
			iVec0[1] = iVec0[0];
			iRec19[1] = iRec19[0];
			iRec20[1] = iRec20[0];
			fRec26[1] = fRec26[0];
			fRec28[1] = fRec28[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec21[1] = fRec21[0];
			fRec30[1] = fRec30[0];
			IOTA0 = IOTA0 + 1;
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
dsp* makeFa_jc()    { return new Fa_jc(); }

static float Fa_ssmetal_faustpower8_f(float value) {
	return value * value * value * value * value * value * value * value;
}
class Fa_ssmetal : public dsp {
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
	FAUSTFLOAT fHslider0;
	float fConst29;
	float fConst30;
	FAUSTFLOAT fHslider1;
	float fConst32;
	float fConst33;
	float fConst34;
	float fRec24[2];
	FAUSTFLOAT fHslider2;
	float fRec26[2];
	float fRec21[2];
	float fRec22[2];
	float fConst36;
	float fConst37;
	float fConst38;
	float fRec19[2];
	FAUSTFLOAT fHslider3;
	float fRec28[2];
	float fConst39;
	float fConst40;
	float fRec15[2];
	float fConst41;
	float fRec16[2];
	float fConst42;
	float fConst43;
	float fRec12[2];
	float fRec13[2];
	float fConst44;
	float fConst45;
	float fConst46;
	float fRec9[2];
	float fRec10[2];
	float fConst47;
	float fConst48;
	float fConst49;
	float fRec6[2];
	float fRec7[2];
	float fConst50;
	float fConst51;
	float fConst52;
	float fRec3[2];
	float fConst53;
	float fRec4[2];
	float fConst54;
	float fConst55;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[64];
	int iConst58;
	float fConst60;
	int iConst61;
	float fConst62;
	FAUSTFLOAT fHslider4;
 public:
	Fa_ssmetal() {}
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
		float fConst28 = std::max<float>(0.001f, std::min<float>(7.5e+02f, fConst4)) / fConst0;
		fConst29 = 4712.389f / (fConst0 * std::sin(6.2831855f * fConst28));
		fConst30 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst28, 1.5676547f)));
		float fConst31 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst32 = std::min<float>(3.4028235e+38f, 1.0f / (fConst31 + 1.0f));
		fConst33 = fConst31 * fConst32;
		fConst34 = 2.0f * fConst33;
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst36 = std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = fConst35 * fConst36;
		fConst38 = 2.0f * fConst37;
		fConst39 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst40 = 2.0f * fConst39;
		fConst41 = 2.0f * fConst26;
		fConst42 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst43 = fConst24 * fConst42;
		fConst44 = 1194.9813f / fConst20;
		fConst45 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst46 = fConst17 * fConst45;
		fConst47 = 3015.929f / fConst13;
		fConst48 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst49 = fConst10 * fConst48;
		fConst50 = 27007.295f / fConst6;
		fConst51 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst52 = 2.0f * fConst51;
		fConst53 = 2.0f * fConst1;
		fConst54 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst55 = 2.0f * fConst54;
		float fConst56 = std::max<float>(0.0f, 0.00027f * fConst0);
		int iConst57 = int(std::min<float>(257.0f, fConst56));
		iConst58 = std::min<int>(257, std::max<int>(0, iConst57 + 1));
		float fConst59 = std::floor(fConst56);
		fConst60 = fConst56 - fConst59;
		iConst61 = std::min<int>(257, std::max<int>(0, iConst57));
		fConst62 = fConst59 + (1.0f - fConst56);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(-6.0f);
		fHslider1 = FAUSTFLOAT(36.0f);
		fHslider2 = FAUSTFLOAT(2.0f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec24[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec26[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec21[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec22[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec19[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec28[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec15[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec16[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec12[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec13[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec9[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec7[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec3[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec4[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec0[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec1[l17] = 0.0f;
		}
		IOTA0 = 0;
		for (int l18 = 0; l18 < 64; l18 = l18 + 1) {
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
	virtual Fa_ssmetal* clone() {
		return new Fa_ssmetal();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider1, FAUSTFLOAT(36.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(66.0f), FAUSTFLOAT(0.066f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Bass", &fHslider2, FAUSTFLOAT(2.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Middle", &fHslider0, FAUSTFLOAT(-6.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Treble", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = fConst29 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0));
		float fSlow3 = ((iSlow1) ? fConst29 : fSlow2);
		float fSlow4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst30 * (fConst30 + fSlow3) + 1.0f));
		float fSlow5 = std::max<float>(std::fabs(fSlow3), 1.0f);
		float fSlow6 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow7 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow8 = ((iSlow1) ? fSlow2 : fConst29);
		float fSlow9 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow10 = 0.6896552f * std::pow(1e+01f, 0.05f * (float(fHslider4) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = fSlow6 * (fTemp0 / std::pow(Fa_ssmetal_faustpower8_f(std::fabs(fSlow6 * fTemp0)) + 1.0f, 0.125f));
			float fTemp2 = fTemp1 - fRec24[1];
			fRec24[0] = fRec24[1] + fConst34 * fTemp2;
			float fRec25 = fRec24[1] + fConst33 * fTemp2;
			float fTemp3 = fTemp1 - fRec26[1];
			fRec26[0] = fRec26[1] + fConst34 * fTemp3;
			float fRec27 = fConst32 * fTemp3;
			float fTemp4 = fRec27 + fSlow7 * fRec25 - (fSlow3 * fRec21[1] + (fConst30 * fSlow5 * fRec21[1] + fRec22[1]) / fSlow5) / fSlow5;
			float fTemp5 = fRec21[1] + fConst30 * fSlow5 * fTemp4 * fSlow4;
			fRec21[0] = 2.0f * fTemp5 - fRec21[1];
			float fTemp6 = fRec22[1] + fConst30 * fSlow5 * fTemp5;
			fRec22[0] = 2.0f * fTemp6 - fRec22[1];
			float fRec23 = fTemp4 * fSlow4 + (fTemp5 * fSlow8 + fTemp6 / fSlow5) / fSlow5;
			float fTemp7 = fRec23 - fRec19[1];
			fRec19[0] = fRec19[1] + fConst38 * fTemp7;
			float fRec20 = fConst36 * fTemp7;
			float fTemp8 = fRec23 - fRec28[1];
			fRec28[0] = fRec28[1] + fConst38 * fTemp8;
			float fRec29 = fRec28[1] + fConst37 * fTemp8;
			float fTemp9 = fRec29 + fSlow9 * fRec20;
			float fTemp10 = fTemp9 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst40 * fTemp10;
			float fTemp11 = fRec15[1] + fConst39 * fTemp10;
			fRec16[0] = fRec16[1] + fConst41 * fTemp11;
			float fRec17 = fTemp11;
			float fRec18 = fRec16[1] + fConst26 * fTemp11;
			float fTemp12 = fTemp9 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp13 = fRec12[1] + fConst43 * fTemp12;
			fRec12[0] = 2.0f * fTemp13 - fRec12[1];
			float fTemp14 = fRec13[1] + fConst24 * fTemp13;
			fRec13[0] = 2.0f * fTemp14 - fRec13[1];
			float fRec14 = fConst42 * fTemp12 + fConst25 * (fConst25 * fTemp14 + fConst44 * fTemp13);
			float fTemp15 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp16 = fRec9[1] + fConst46 * fTemp15;
			fRec9[0] = 2.0f * fTemp16 - fRec9[1];
			float fTemp17 = fRec10[1] + fConst17 * fTemp16;
			fRec10[0] = 2.0f * fTemp17 - fRec10[1];
			float fRec11 = fConst45 * fTemp15 + fConst18 * (fConst18 * fTemp17 + fConst47 * fTemp16);
			float fTemp18 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp19 = fRec6[1] + fConst49 * fTemp18;
			fRec6[0] = 2.0f * fTemp19 - fRec6[1];
			float fTemp20 = fRec7[1] + fConst10 * fTemp19;
			fRec7[0] = 2.0f * fTemp20 - fRec7[1];
			float fRec8 = fConst48 * fTemp18 + fConst11 * (fConst11 * fTemp20 + fConst50 * fTemp19);
			float fTemp21 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst52 * fTemp21;
			float fTemp22 = fRec3[1] + fConst51 * fTemp21;
			fRec4[0] = fRec4[1] + fConst53 * fTemp22;
			float fRec5 = fRec4[1] + fConst1 * fTemp22;
			float fTemp23 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst55 * fTemp23;
			float fTemp24 = fRec0[1] + fConst54 * fTemp23;
			fRec1[0] = fRec1[1] + fConst53 * fTemp24;
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp24;
			float fTemp25 = fSlow10 * (fRec2[IOTA0 & 63] + 0.45f * (fConst62 * fRec2[(IOTA0 - iConst61) & 63] + fConst60 * fRec2[(IOTA0 - iConst58) & 63]));
			output0[i0] = FAUSTFLOAT(fTemp25);
			output1[i0] = FAUSTFLOAT(fTemp25);
			fRec24[1] = fRec24[0];
			fRec26[1] = fRec26[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec19[1] = fRec19[0];
			fRec28[1] = fRec28[0];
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
dsp* makeFa_ssmetal()    { return new Fa_ssmetal(); }

static float Fa_practice_faustpower6_f(float value) {
	return value * value * value * value * value * value;
}
class Fa_practice : public dsp {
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
	FAUSTFLOAT fHslider0;
	float fConst29;
	float fConst30;
	FAUSTFLOAT fHslider1;
	float fConst32;
	float fConst33;
	float fConst34;
	float fRec24[2];
	FAUSTFLOAT fHslider2;
	float fRec26[2];
	float fRec21[2];
	float fRec22[2];
	float fConst36;
	float fConst37;
	float fConst38;
	float fRec19[2];
	FAUSTFLOAT fHslider3;
	float fRec28[2];
	float fConst39;
	float fConst40;
	float fRec15[2];
	float fConst41;
	float fRec16[2];
	float fConst42;
	float fConst43;
	float fRec12[2];
	float fRec13[2];
	float fConst44;
	float fConst45;
	float fConst46;
	float fRec9[2];
	float fRec10[2];
	float fConst47;
	float fConst48;
	float fConst49;
	float fRec6[2];
	float fRec7[2];
	float fConst50;
	float fConst51;
	float fConst52;
	float fRec3[2];
	float fConst53;
	float fRec4[2];
	float fConst54;
	float fConst55;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider4;
 public:
	Fa_practice() {}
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
		float fConst28 = std::max<float>(0.001f, std::min<float>(9e+02f, fConst4)) / fConst0;
		fConst29 = 5654.8667f / (fConst0 * std::sin(6.2831855f * fConst28));
		fConst30 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst28, 1.5676547f)));
		float fConst31 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst32 = std::min<float>(3.4028235e+38f, 1.0f / (fConst31 + 1.0f));
		fConst33 = fConst31 * fConst32;
		fConst34 = 2.0f * fConst33;
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst36 = std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = fConst35 * fConst36;
		fConst38 = 2.0f * fConst37;
		fConst39 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst40 = 2.0f * fConst39;
		fConst41 = 2.0f * fConst26;
		fConst42 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst43 = fConst24 * fConst42;
		fConst44 = 2011.1866f / fConst20;
		fConst45 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst46 = fConst17 * fConst45;
		fConst47 = 2167.699f / fConst13;
		fConst48 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst49 = fConst10 * fConst48;
		fConst50 = 17300.512f / fConst6;
		fConst51 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst52 = 2.0f * fConst51;
		fConst53 = 2.0f * fConst1;
		fConst54 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst55 = 2.0f * fConst54;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.0f);
		fHslider1 = FAUSTFLOAT(2e+01f);
		fHslider2 = FAUSTFLOAT(2.0f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec24[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec26[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec21[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec22[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec19[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec28[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec15[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec16[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec12[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec13[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec9[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec7[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec3[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec4[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec0[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec1[l17] = 0.0f;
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
	virtual Fa_practice* clone() {
		return new Fa_practice();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider1, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Bass", &fHslider2, FAUSTFLOAT(2.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Middle", &fHslider0, FAUSTFLOAT(2.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Treble", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = fConst29 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0));
		float fSlow3 = ((iSlow1) ? fConst29 : fSlow2);
		float fSlow4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst30 * (fConst30 + fSlow3) + 1.0f));
		float fSlow5 = std::max<float>(std::fabs(fSlow3), 1.0f);
		float fSlow6 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow7 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow8 = ((iSlow1) ? fSlow2 : fConst29);
		float fSlow9 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow10 = std::pow(1e+01f, 0.05f * (float(fHslider4) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = fSlow6 * (fTemp0 / std::pow(Fa_practice_faustpower6_f(std::fabs(fSlow6 * fTemp0)) + 1.0f, 0.16666667f));
			float fTemp2 = fTemp1 - fRec24[1];
			fRec24[0] = fRec24[1] + fConst34 * fTemp2;
			float fRec25 = fRec24[1] + fConst33 * fTemp2;
			float fTemp3 = fTemp1 - fRec26[1];
			fRec26[0] = fRec26[1] + fConst34 * fTemp3;
			float fRec27 = fConst32 * fTemp3;
			float fTemp4 = fRec27 + fSlow7 * fRec25 - (fSlow3 * fRec21[1] + (fConst30 * fSlow5 * fRec21[1] + fRec22[1]) / fSlow5) / fSlow5;
			float fTemp5 = fRec21[1] + fConst30 * fSlow5 * fTemp4 * fSlow4;
			fRec21[0] = 2.0f * fTemp5 - fRec21[1];
			float fTemp6 = fRec22[1] + fConst30 * fSlow5 * fTemp5;
			fRec22[0] = 2.0f * fTemp6 - fRec22[1];
			float fRec23 = fTemp4 * fSlow4 + (fTemp5 * fSlow8 + fTemp6 / fSlow5) / fSlow5;
			float fTemp7 = fRec23 - fRec19[1];
			fRec19[0] = fRec19[1] + fConst38 * fTemp7;
			float fRec20 = fConst36 * fTemp7;
			float fTemp8 = fRec23 - fRec28[1];
			fRec28[0] = fRec28[1] + fConst38 * fTemp8;
			float fRec29 = fRec28[1] + fConst37 * fTemp8;
			float fTemp9 = fRec29 + fSlow9 * fRec20;
			float fTemp10 = fTemp9 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst40 * fTemp10;
			float fTemp11 = fRec15[1] + fConst39 * fTemp10;
			fRec16[0] = fRec16[1] + fConst41 * fTemp11;
			float fRec17 = fTemp11;
			float fRec18 = fRec16[1] + fConst26 * fTemp11;
			float fTemp12 = fTemp9 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp13 = fRec12[1] + fConst43 * fTemp12;
			fRec12[0] = 2.0f * fTemp13 - fRec12[1];
			float fTemp14 = fRec13[1] + fConst24 * fTemp13;
			fRec13[0] = 2.0f * fTemp14 - fRec13[1];
			float fRec14 = fConst42 * fTemp12 + fConst25 * (fConst25 * fTemp14 + fConst44 * fTemp13);
			float fTemp15 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp16 = fRec9[1] + fConst46 * fTemp15;
			fRec9[0] = 2.0f * fTemp16 - fRec9[1];
			float fTemp17 = fRec10[1] + fConst17 * fTemp16;
			fRec10[0] = 2.0f * fTemp17 - fRec10[1];
			float fRec11 = fConst45 * fTemp15 + fConst18 * (fConst18 * fTemp17 + fConst47 * fTemp16);
			float fTemp18 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp19 = fRec6[1] + fConst49 * fTemp18;
			fRec6[0] = 2.0f * fTemp19 - fRec6[1];
			float fTemp20 = fRec7[1] + fConst10 * fTemp19;
			fRec7[0] = 2.0f * fTemp20 - fRec7[1];
			float fRec8 = fConst48 * fTemp18 + fConst11 * (fConst11 * fTemp20 + fConst50 * fTemp19);
			float fTemp21 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst52 * fTemp21;
			float fTemp22 = fRec3[1] + fConst51 * fTemp21;
			fRec4[0] = fRec4[1] + fConst53 * fTemp22;
			float fRec5 = fRec4[1] + fConst1 * fTemp22;
			float fTemp23 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst55 * fTemp23;
			float fTemp24 = fRec0[1] + fConst54 * fTemp23;
			fRec1[0] = fRec1[1] + fConst53 * fTemp24;
			float fRec2 = fRec1[1] + fConst1 * fTemp24;
			float fTemp25 = fSlow10 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp25);
			output1[i0] = FAUSTFLOAT(fTemp25);
			fRec24[1] = fRec24[0];
			fRec26[1] = fRec26[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec19[1] = fRec19[0];
			fRec28[1] = fRec28[0];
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
dsp* makeFa_practice()    { return new Fa_practice(); }

static float Fa_battery_faustpower4_f(float value) {
	return value * value * value * value;
}
class Fa_battery : public dsp {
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
	FAUSTFLOAT fHslider0;
	float fConst29;
	float fConst30;
	FAUSTFLOAT fHslider1;
	float fConst32;
	float fConst33;
	float fConst34;
	float fRec24[2];
	FAUSTFLOAT fHslider2;
	float fRec26[2];
	float fRec21[2];
	float fRec22[2];
	float fConst36;
	float fConst37;
	float fConst38;
	float fRec19[2];
	FAUSTFLOAT fHslider3;
	float fRec28[2];
	float fConst39;
	float fConst40;
	float fRec15[2];
	float fConst41;
	float fRec16[2];
	float fConst42;
	float fConst43;
	float fRec12[2];
	float fRec13[2];
	float fConst44;
	float fConst45;
	float fConst46;
	float fRec9[2];
	float fRec10[2];
	float fConst47;
	float fConst48;
	float fConst49;
	float fRec6[2];
	float fRec7[2];
	float fConst50;
	float fConst51;
	float fConst52;
	float fRec3[2];
	float fConst53;
	float fRec4[2];
	float fConst54;
	float fConst55;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider4;
 public:
	Fa_battery() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(13194.689f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(1.9e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 7162.831f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(342.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 2529.4421f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		float fConst19 = std::max<float>(0.001f, std::min<float>(412.5f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 2073.4512f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(777.5442f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		float fConst28 = std::max<float>(0.001f, std::min<float>(1.1e+03f, fConst4)) / fConst0;
		fConst29 = 6911.504f / (fConst0 * std::sin(6.2831855f * fConst28));
		fConst30 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst28, 1.5676547f)));
		float fConst31 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst32 = std::min<float>(3.4028235e+38f, 1.0f / (fConst31 + 1.0f));
		fConst33 = fConst31 * fConst32;
		fConst34 = 2.0f * fConst33;
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst36 = std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = fConst35 * fConst36;
		fConst38 = 2.0f * fConst37;
		fConst39 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst40 = 2.0f * fConst39;
		fConst41 = 2.0f * fConst26;
		fConst42 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst43 = fConst24 * fConst42;
		fConst44 = 4641.879f / fConst20;
		fConst45 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst46 = fConst17 * fConst45;
		fConst47 = 1790.7078f / fConst13;
		fConst48 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst49 = fConst10 * fConst48;
		fConst50 = 17992.219f / fConst6;
		fConst51 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst52 = 2.0f * fConst51;
		fConst53 = 2.0f * fConst1;
		fConst54 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst55 = 2.0f * fConst54;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.0f);
		fHslider1 = FAUSTFLOAT(22.0f);
		fHslider2 = FAUSTFLOAT(2.0f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec24[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec26[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec21[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec22[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec19[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec28[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec15[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec16[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec12[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec13[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec9[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec7[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec3[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec4[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec0[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec1[l17] = 0.0f;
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
	virtual Fa_battery* clone() {
		return new Fa_battery();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider1, FAUSTFLOAT(22.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(52.0f), FAUSTFLOAT(0.052f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Bass", &fHslider2, FAUSTFLOAT(2.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Middle", &fHslider0, FAUSTFLOAT(3.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Treble", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = fConst29 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0));
		float fSlow3 = ((iSlow1) ? fConst29 : fSlow2);
		float fSlow4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst30 * (fConst30 + fSlow3) + 1.0f));
		float fSlow5 = std::max<float>(std::fabs(fSlow3), 1.0f);
		float fSlow6 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow7 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow8 = ((iSlow1) ? fSlow2 : fConst29);
		float fSlow9 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow10 = std::pow(1e+01f, 0.05f * (float(fHslider4) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = fSlow6 * (fTemp0 / std::sqrt(std::sqrt(Fa_battery_faustpower4_f(std::fabs(fSlow6 * fTemp0)) + 1.0f)));
			float fTemp2 = fTemp1 - fRec24[1];
			fRec24[0] = fRec24[1] + fConst34 * fTemp2;
			float fRec25 = fRec24[1] + fConst33 * fTemp2;
			float fTemp3 = fTemp1 - fRec26[1];
			fRec26[0] = fRec26[1] + fConst34 * fTemp3;
			float fRec27 = fConst32 * fTemp3;
			float fTemp4 = fRec27 + fSlow7 * fRec25 - (fSlow3 * fRec21[1] + (fConst30 * fSlow5 * fRec21[1] + fRec22[1]) / fSlow5) / fSlow5;
			float fTemp5 = fRec21[1] + fConst30 * fSlow5 * fTemp4 * fSlow4;
			fRec21[0] = 2.0f * fTemp5 - fRec21[1];
			float fTemp6 = fRec22[1] + fConst30 * fSlow5 * fTemp5;
			fRec22[0] = 2.0f * fTemp6 - fRec22[1];
			float fRec23 = fTemp4 * fSlow4 + (fTemp5 * fSlow8 + fTemp6 / fSlow5) / fSlow5;
			float fTemp7 = fRec23 - fRec19[1];
			fRec19[0] = fRec19[1] + fConst38 * fTemp7;
			float fRec20 = fConst36 * fTemp7;
			float fTemp8 = fRec23 - fRec28[1];
			fRec28[0] = fRec28[1] + fConst38 * fTemp8;
			float fRec29 = fRec28[1] + fConst37 * fTemp8;
			float fTemp9 = fRec29 + fSlow9 * fRec20;
			float fTemp10 = fTemp9 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst40 * fTemp10;
			float fTemp11 = fRec15[1] + fConst39 * fTemp10;
			fRec16[0] = fRec16[1] + fConst41 * fTemp11;
			float fRec17 = fTemp11;
			float fRec18 = fRec16[1] + fConst26 * fTemp11;
			float fTemp12 = fTemp9 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp13 = fRec12[1] + fConst43 * fTemp12;
			fRec12[0] = 2.0f * fTemp13 - fRec12[1];
			float fTemp14 = fRec13[1] + fConst24 * fTemp13;
			fRec13[0] = 2.0f * fTemp14 - fRec13[1];
			float fRec14 = fConst42 * fTemp12 + fConst25 * (fConst25 * fTemp14 + fConst44 * fTemp13);
			float fTemp15 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp16 = fRec9[1] + fConst46 * fTemp15;
			fRec9[0] = 2.0f * fTemp16 - fRec9[1];
			float fTemp17 = fRec10[1] + fConst17 * fTemp16;
			fRec10[0] = 2.0f * fTemp17 - fRec10[1];
			float fRec11 = fConst45 * fTemp15 + fConst18 * (fConst18 * fTemp17 + fConst47 * fTemp16);
			float fTemp18 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp19 = fRec6[1] + fConst49 * fTemp18;
			fRec6[0] = 2.0f * fTemp19 - fRec6[1];
			float fTemp20 = fRec7[1] + fConst10 * fTemp19;
			fRec7[0] = 2.0f * fTemp20 - fRec7[1];
			float fRec8 = fConst48 * fTemp18 + fConst11 * (fConst11 * fTemp20 + fConst50 * fTemp19);
			float fTemp21 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst52 * fTemp21;
			float fTemp22 = fRec3[1] + fConst51 * fTemp21;
			fRec4[0] = fRec4[1] + fConst53 * fTemp22;
			float fRec5 = fRec4[1] + fConst1 * fTemp22;
			float fTemp23 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst55 * fTemp23;
			float fTemp24 = fRec0[1] + fConst54 * fTemp23;
			fRec1[0] = fRec1[1] + fConst53 * fTemp24;
			float fRec2 = fRec1[1] + fConst1 * fTemp24;
			float fTemp25 = fSlow10 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp25);
			output1[i0] = FAUSTFLOAT(fTemp25);
			fRec24[1] = fRec24[0];
			fRec26[1] = fRec26[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec19[1] = fRec19[0];
			fRec28[1] = fRec28[0];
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
dsp* makeFa_battery()    { return new Fa_battery(); }

static float Fa_radioamp_faustpower2_f(float value) {
	return value * value;
}
class Fa_radioamp : public dsp {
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
	FAUSTFLOAT fHslider0;
	float fConst29;
	float fConst30;
	FAUSTFLOAT fHslider1;
	float fConst32;
	float fConst33;
	float fConst34;
	float fRec24[2];
	FAUSTFLOAT fHslider2;
	float fRec26[2];
	float fRec21[2];
	float fRec22[2];
	float fConst35;
	float fConst36;
	float fConst37;
	float fRec19[2];
	FAUSTFLOAT fHslider3;
	float fRec28[2];
	float fConst38;
	float fConst39;
	float fRec15[2];
	float fConst40;
	float fRec16[2];
	float fConst41;
	float fConst42;
	float fRec12[2];
	float fRec13[2];
	float fConst43;
	float fConst44;
	float fConst45;
	float fRec9[2];
	float fRec10[2];
	float fConst46;
	float fConst47;
	float fConst48;
	float fRec6[2];
	float fRec7[2];
	float fConst49;
	float fConst50;
	float fConst51;
	float fRec3[2];
	float fConst52;
	float fRec4[2];
	float fConst53;
	float fConst54;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider4;
 public:
	Fa_radioamp() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(1.5e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 5654.8667f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(2.7e+02f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 1996.9279f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		float fConst19 = std::max<float>(0.001f, std::min<float>(525.0f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 2638.9377f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(989.6017f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		float fConst28 = std::max<float>(0.001f, std::min<float>(1e+03f, fConst4)) / fConst0;
		fConst29 = 6283.1855f / (fConst0 * std::sin(6.2831855f * fConst28));
		fConst30 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst28, 1.5676547f)));
		float fConst31 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst32 = std::min<float>(3.4028235e+38f, 1.0f / (fConst31 + 1.0f));
		fConst33 = fConst31 * fConst32;
		fConst34 = 2.0f * fConst33;
		fConst35 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst36 = fConst1 * fConst35;
		fConst37 = 2.0f * fConst36;
		fConst38 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst39 = 2.0f * fConst38;
		fConst40 = 2.0f * fConst26;
		fConst41 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst42 = fConst24 * fConst41;
		fConst43 = 4692.769f / fConst20;
		fConst44 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst45 = fConst17 * fConst44;
		fConst46 = 1413.7167f / fConst13;
		fConst47 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst48 = fConst10 * fConst47;
		fConst49 = 15937.58f / fConst6;
		fConst50 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst51 = 2.0f * fConst50;
		fConst52 = 2.0f * fConst1;
		fConst53 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst54 = 2.0f * fConst53;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4.0f);
		fHslider1 = FAUSTFLOAT(2e+01f);
		fHslider2 = FAUSTFLOAT(2.0f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec24[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec26[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec21[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec22[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec19[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec28[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec15[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec16[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec12[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec13[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec9[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec7[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec3[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec4[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec0[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec1[l17] = 0.0f;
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
	virtual Fa_radioamp* clone() {
		return new Fa_radioamp();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider1, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Bass", &fHslider2, FAUSTFLOAT(2.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Middle", &fHslider0, FAUSTFLOAT(4.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Treble", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = fConst29 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0));
		float fSlow3 = ((iSlow1) ? fConst29 : fSlow2);
		float fSlow4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst30 * (fConst30 + fSlow3) + 1.0f));
		float fSlow5 = std::max<float>(std::fabs(fSlow3), 1.0f);
		float fSlow6 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow7 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow8 = ((iSlow1) ? fSlow2 : fConst29);
		float fSlow9 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow10 = std::pow(1e+01f, 0.05f * (float(fHslider4) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = fSlow6 * (fTemp0 / std::sqrt(Fa_radioamp_faustpower2_f(std::fabs(fSlow6 * fTemp0)) + 1.0f));
			float fTemp2 = fTemp1 - fRec24[1];
			fRec24[0] = fRec24[1] + fConst34 * fTemp2;
			float fRec25 = fRec24[1] + fConst33 * fTemp2;
			float fTemp3 = fTemp1 - fRec26[1];
			fRec26[0] = fRec26[1] + fConst34 * fTemp3;
			float fRec27 = fConst32 * fTemp3;
			float fTemp4 = fRec27 + fSlow7 * fRec25 - (fSlow3 * fRec21[1] + (fConst30 * fSlow5 * fRec21[1] + fRec22[1]) / fSlow5) / fSlow5;
			float fTemp5 = fRec21[1] + fConst30 * fSlow5 * fTemp4 * fSlow4;
			fRec21[0] = 2.0f * fTemp5 - fRec21[1];
			float fTemp6 = fRec22[1] + fConst30 * fSlow5 * fTemp5;
			fRec22[0] = 2.0f * fTemp6 - fRec22[1];
			float fRec23 = fTemp4 * fSlow4 + (fTemp5 * fSlow8 + fTemp6 / fSlow5) / fSlow5;
			float fTemp7 = fRec23 - fRec19[1];
			fRec19[0] = fRec19[1] + fConst37 * fTemp7;
			float fRec20 = fConst35 * fTemp7;
			float fTemp8 = fRec23 - fRec28[1];
			fRec28[0] = fRec28[1] + fConst37 * fTemp8;
			float fRec29 = fRec28[1] + fConst36 * fTemp8;
			float fTemp9 = fRec29 + fSlow9 * fRec20;
			float fTemp10 = fTemp9 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst39 * fTemp10;
			float fTemp11 = fRec15[1] + fConst38 * fTemp10;
			fRec16[0] = fRec16[1] + fConst40 * fTemp11;
			float fRec17 = fTemp11;
			float fRec18 = fRec16[1] + fConst26 * fTemp11;
			float fTemp12 = fTemp9 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp13 = fRec12[1] + fConst42 * fTemp12;
			fRec12[0] = 2.0f * fTemp13 - fRec12[1];
			float fTemp14 = fRec13[1] + fConst24 * fTemp13;
			fRec13[0] = 2.0f * fTemp14 - fRec13[1];
			float fRec14 = fConst41 * fTemp12 + fConst25 * (fConst25 * fTemp14 + fConst43 * fTemp13);
			float fTemp15 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp16 = fRec9[1] + fConst45 * fTemp15;
			fRec9[0] = 2.0f * fTemp16 - fRec9[1];
			float fTemp17 = fRec10[1] + fConst17 * fTemp16;
			fRec10[0] = 2.0f * fTemp17 - fRec10[1];
			float fRec11 = fConst44 * fTemp15 + fConst18 * (fConst18 * fTemp17 + fConst46 * fTemp16);
			float fTemp18 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp19 = fRec6[1] + fConst48 * fTemp18;
			fRec6[0] = 2.0f * fTemp19 - fRec6[1];
			float fTemp20 = fRec7[1] + fConst10 * fTemp19;
			fRec7[0] = 2.0f * fTemp20 - fRec7[1];
			float fRec8 = fConst47 * fTemp18 + fConst11 * (fConst11 * fTemp20 + fConst49 * fTemp19);
			float fTemp21 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst51 * fTemp21;
			float fTemp22 = fRec3[1] + fConst50 * fTemp21;
			fRec4[0] = fRec4[1] + fConst52 * fTemp22;
			float fRec5 = fRec4[1] + fConst1 * fTemp22;
			float fTemp23 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst54 * fTemp23;
			float fTemp24 = fRec0[1] + fConst53 * fTemp23;
			fRec1[0] = fRec1[1] + fConst52 * fTemp24;
			float fRec2 = fRec1[1] + fConst1 * fTemp24;
			float fTemp25 = fSlow10 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp25);
			output1[i0] = FAUSTFLOAT(fTemp25);
			fRec24[1] = fRec24[0];
			fRec26[1] = fRec26[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec19[1] = fRec19[0];
			fRec28[1] = fRec28[0];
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
dsp* makeFa_radioamp()    { return new Fa_radioamp(); }

/* link with : "" */
static float Fa_fridge_faustpower2_f(float value) {
	return value * value;
}
static float Fa_fridge_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_fridge : public dsp {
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
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst28;
	float fConst29;
	FAUSTFLOAT fHslider2;
	float fConst31;
	float fConst32;
	float fRec26[2];
	float fConst34;
	float fConst35;
	float fRec24[2];
	FAUSTFLOAT fHslider3;
	float fRec20[2];
	float fRec21[2];
	float fRec22[2];
	float fConst36;
	float fConst37;
	float fRec19[2];
	FAUSTFLOAT fHslider4;
	float fConst38;
	float fConst39;
	float fRec15[2];
	float fConst40;
	float fRec16[2];
	float fConst41;
	float fConst42;
	float fRec12[2];
	float fRec13[2];
	float fConst43;
	float fConst44;
	float fConst45;
	float fRec9[2];
	float fRec10[2];
	float fConst46;
	float fConst47;
	float fConst48;
	float fRec6[2];
	float fRec7[2];
	float fConst49;
	float fConst50;
	float fConst51;
	float fRec3[2];
	float fConst52;
	float fRec4[2];
	float fConst53;
	float fConst54;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[64];
	int iConst57;
	float fConst59;
	int iConst60;
	float fConst61;
	FAUSTFLOAT fHslider5;
 public:
	Fa_fridge() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(12252.211f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(1.9e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 7162.831f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(342.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 2529.4421f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		float fConst19 = std::max<float>(0.001f, std::min<float>(72.5f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 364.42474f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(136.65929f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = 0.5f / fConst0;
		fConst29 = tanhf(0.15f);
		float fConst30 = std::tan(std::max<float>(0.0f, std::min<float>(56.548668f / fConst0, 1.5676547f)));
		fConst31 = std::min<float>(3.4028235e+38f, 1.0f / (fConst30 + 1.0f));
		fConst32 = 2.0f * fConst30 * fConst31;
		float fConst33 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst34 = fConst33 * std::min<float>(3.4028235e+38f, 1.0f / (fConst33 + 1.0f));
		fConst35 = 2.0f * fConst34;
		fConst36 = std::exp(-(8.333333f / fConst0));
		fConst37 = std::exp(-(166.66667f / fConst0));
		fConst38 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst39 = 2.0f * fConst38;
		fConst40 = 2.0f * fConst26;
		fConst41 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst42 = fConst24 * fConst41;
		fConst43 = 577.5743f / fConst20;
		fConst44 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst45 = fConst17 * fConst44;
		fConst46 = 1790.7078f / fConst13;
		fConst47 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst48 = fConst10 * fConst47;
		fConst49 = 11352.322f / fConst6;
		fConst50 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst51 = 2.0f * fConst50;
		fConst52 = 2.0f * fConst1;
		fConst53 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst54 = 2.0f * fConst53;
		float fConst55 = std::max<float>(0.0f, 0.0003f * fConst0);
		int iConst56 = int(std::min<float>(257.0f, fConst55));
		iConst57 = std::min<int>(257, std::max<int>(0, iConst56 + 1));
		float fConst58 = std::floor(fConst55);
		fConst59 = fConst55 - fConst58;
		iConst60 = std::min<int>(257, std::max<int>(0, iConst56));
		fConst61 = fConst58 + (1.0f - fConst55);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.55f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(14.0f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(1.0f);
		fHslider5 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec26[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec24[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec20[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec21[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec22[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec19[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec15[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec16[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec12[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec13[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec9[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec7[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec3[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec4[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec0[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec1[l17] = 0.0f;
		}
		IOTA0 = 0;
		for (int l18 = 0; l18 < 64; l18 = l18 + 1) {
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
	virtual Fa_fridge* clone() {
		return new Fa_fridge();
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
		ui_interface->addHorizontalSlider("Treble", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Squeeze", &fHslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::exp(3.4f * (float(fHslider0) + -1.0f));
		float fSlow1 = 1.81984e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.603734e-09f * fSlow0 - 4.009335e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -5.40265e-12f) + fSlow1 + 4.5496e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 3.089625e-07f * fSlow2;
		float fSlow7 = fSlow2 * (1.23585e-05f * fSlow0 + -1.36125e-08f - fSlow6) + 1.873476e-05f * fSlow0 + 6.33809e-07f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst28 * fSlow8;
		float fSlow10 = fConst28 * fSlow7;
		float fSlow11 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.02247f * fSlow0;
		float fSlow13 = 0.00055f * fSlow2;
		float fSlow14 = float(fHslider3);
		float fSlow15 = 0.0001175f * fSlow14 + fSlow13 + fSlow12 + 0.00056175f;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow17 = fSlow7 * fSlow4 * fSlow5;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = 1.6544e-07f * fSlow14 + fSlow2 * (3.735875e-07f - fSlow6) + fSlow0 * (1.23585e-05f * fSlow2 + 3.24676e-06f) + 8.1169e-08f;
		float fSlow20 = fSlow2 * (fSlow3 + 4.009335e-11f) + fSlow14 * (fSlow1 + 4.5496e-11f * (1.0f - fSlow2)) + fConst28 * fSlow7 * fSlow16 * (fSlow19 + fConst28 * fSlow18 * fSlow15);
		float fSlow21 = fSlow13 + fSlow12 + 0.00208725f;
		float fSlow22 = Fa_fridge_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst28 * fSlow8 * (fConst28 * fSlow17 * fSlow22 * (fSlow21 + fConst28 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst28 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst28 * fSlow7 * Fa_fridge_faustpower2_f(fSlow4) * fSlow5 * Fa_fridge_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = float(fHslider4);
		float fSlow30 = 0.6666667f * std::pow(1e+01f, 0.05f * (float(fHslider5) + -2.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow11 * (float(input0[i0]) + float(input1[i0])) + 0.15f) - fRec26[1] - fConst29;
			fRec26[0] = fRec26[1] + fConst32 * fTemp0;
			float fRec27 = fConst31 * fTemp0;
			float fTemp1 = fRec27 - fRec24[1];
			fRec24[0] = fRec24[1] + fConst35 * fTemp1;
			float fRec25 = fRec24[1] + fConst34 * fTemp1;
			float fTemp2 = fRec20[1] + fSlow5 * (fSlow20 * fRec25 + fSlow10 * (fRec21[1] + fSlow9 * fRec22[1]));
			float fTemp3 = fSlow23 * fTemp2;
			float fTemp4 = fSlow9 * (fRec22[1] + fSlow27 * (fSlow15 * fRec25 - fSlow26 * fTemp2 - fSlow25 * fTemp2));
			fRec20[0] = 2.0f * (fRec20[1] + fSlow9 * (fTemp4 + fSlow24 * fRec25 + fRec21[1] - fTemp3)) - fRec20[1];
			fRec21[0] = 2.0f * (fRec21[1] + fTemp4) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] - fSlow28 * fTemp2) - fRec22[1];
			float fRec23 = fTemp3;
			float fTemp5 = std::fabs(8.0f * fRec23);
			float fTemp6 = ((fTemp5 > fRec19[1]) ? fConst37 : fConst36);
			fRec19[0] = fTemp5 * (1.0f - fTemp6) + fRec19[1] * fTemp6;
			float fTemp7 = fSlow29 * fRec19[0] + 1.0f;
			float fTemp8 = 8.0f * (fRec23 / (fTemp7 * std::sqrt(Fa_fridge_faustpower2_f(std::fabs(8.0f * (fRec23 / fTemp7))) + 1.0f)));
			float fTemp9 = fTemp8 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst39 * fTemp9;
			float fTemp10 = fRec15[1] + fConst38 * fTemp9;
			fRec16[0] = fRec16[1] + fConst40 * fTemp10;
			float fRec17 = fTemp10;
			float fRec18 = fRec16[1] + fConst26 * fTemp10;
			float fTemp11 = fTemp8 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp12 = fRec12[1] + fConst42 * fTemp11;
			fRec12[0] = 2.0f * fTemp12 - fRec12[1];
			float fTemp13 = fRec13[1] + fConst24 * fTemp12;
			fRec13[0] = 2.0f * fTemp13 - fRec13[1];
			float fRec14 = fConst41 * fTemp11 + fConst25 * (fConst25 * fTemp13 + fConst43 * fTemp12);
			float fTemp14 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp15 = fRec9[1] + fConst45 * fTemp14;
			fRec9[0] = 2.0f * fTemp15 - fRec9[1];
			float fTemp16 = fRec10[1] + fConst17 * fTemp15;
			fRec10[0] = 2.0f * fTemp16 - fRec10[1];
			float fRec11 = fConst44 * fTemp14 + fConst18 * (fConst18 * fTemp16 + fConst46 * fTemp15);
			float fTemp17 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp18 = fRec6[1] + fConst48 * fTemp17;
			fRec6[0] = 2.0f * fTemp18 - fRec6[1];
			float fTemp19 = fRec7[1] + fConst10 * fTemp18;
			fRec7[0] = 2.0f * fTemp19 - fRec7[1];
			float fRec8 = fConst47 * fTemp17 + fConst11 * (fConst11 * fTemp19 + fConst49 * fTemp18);
			float fTemp20 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst51 * fTemp20;
			float fTemp21 = fRec3[1] + fConst50 * fTemp20;
			fRec4[0] = fRec4[1] + fConst52 * fTemp21;
			float fRec5 = fRec4[1] + fConst1 * fTemp21;
			float fTemp22 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst54 * fTemp22;
			float fTemp23 = fRec0[1] + fConst53 * fTemp22;
			fRec1[0] = fRec1[1] + fConst52 * fTemp23;
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp23;
			float fTemp24 = fSlow30 * (fRec2[IOTA0 & 63] + 0.5f * (fConst61 * fRec2[(IOTA0 - iConst60) & 63] + fConst59 * fRec2[(IOTA0 - iConst57) & 63]));
			output0[i0] = FAUSTFLOAT(fTemp24);
			output1[i0] = FAUSTFLOAT(fTemp24);
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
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
dsp* makeFa_fridge()    { return new Fa_fridge(); }

/* link with : "" */
static float Fa_flip_faustpower2_f(float value) {
	return value * value;
}
static float Fa_flip_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_flip : public dsp {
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
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst28;
	float fConst29;
	FAUSTFLOAT fHslider2;
	float fConst31;
	float fConst32;
	float fRec26[2];
	float fConst34;
	float fConst35;
	float fRec24[2];
	FAUSTFLOAT fHslider3;
	float fRec20[2];
	float fRec21[2];
	float fRec22[2];
	float fConst36;
	float fConst37;
	float fRec19[2];
	FAUSTFLOAT fHslider4;
	float fConst38;
	float fConst39;
	float fRec15[2];
	float fConst40;
	float fRec16[2];
	float fConst41;
	float fConst42;
	float fRec12[2];
	float fRec13[2];
	float fConst43;
	float fConst44;
	float fConst45;
	float fRec9[2];
	float fRec10[2];
	float fConst46;
	float fConst47;
	float fConst48;
	float fRec6[2];
	float fRec7[2];
	float fConst49;
	float fConst50;
	float fConst51;
	float fRec3[2];
	float fConst52;
	float fRec4[2];
	float fConst53;
	float fConst54;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider5;
 public:
	Fa_flip() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(9424.778f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(1.2e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 4523.8936f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(216.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 1597.5424f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		float fConst19 = std::max<float>(0.001f, std::min<float>(6e+01f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 301.5929f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(113.097336f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = 0.5f / fConst0;
		fConst29 = tanhf(0.25f);
		float fConst30 = std::tan(std::max<float>(0.0f, std::min<float>(56.548668f / fConst0, 1.5676547f)));
		fConst31 = std::min<float>(3.4028235e+38f, 1.0f / (fConst30 + 1.0f));
		fConst32 = 2.0f * fConst30 * fConst31;
		float fConst33 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst34 = fConst33 * std::min<float>(3.4028235e+38f, 1.0f / (fConst33 + 1.0f));
		fConst35 = 2.0f * fConst34;
		fConst36 = std::exp(-(8.333333f / fConst0));
		fConst37 = std::exp(-(166.66667f / fConst0));
		fConst38 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst39 = 2.0f * fConst38;
		fConst40 = 2.0f * fConst26;
		fConst41 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst42 = fConst24 * fConst41;
		fConst43 = 601.75696f / fConst20;
		fConst44 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst45 = fConst17 * fConst44;
		fConst46 = 1130.9734f / fConst13;
		fConst47 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst48 = fConst10 * fConst47;
		fConst49 = 5695.2446f / fConst6;
		fConst50 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst51 = 2.0f * fConst50;
		fConst52 = 2.0f * fConst1;
		fConst53 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst54 = 2.0f * fConst53;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.55f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(1e+01f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(1.0f);
		fHslider5 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec26[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec24[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec20[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec21[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec22[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec19[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec15[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec16[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec12[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec13[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec9[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec7[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec3[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec4[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec0[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec1[l17] = 0.0f;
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
	virtual Fa_flip* clone() {
		return new Fa_flip();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(38.0f), FAUSTFLOAT(0.038f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Squeeze", &fHslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::exp(3.4f * (float(fHslider0) + -1.0f));
		float fSlow1 = 2.9375e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 4.1125e-10f * fSlow0 - 1.645e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -1.0105e-10f) + fSlow1 + 1.175e-10f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 4.7047e-07f * fSlow2;
		float fSlow7 = fSlow2 * (1.176175e-05f * fSlow0 + -4.21778e-06f - fSlow6) + 0.0001184925f * fSlow0 + 5.1072e-06f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst28 * fSlow8;
		float fSlow10 = fConst28 * fSlow7;
		float fSlow11 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.025025f * fSlow0;
		float fSlow13 = 0.00047f * fSlow2;
		float fSlow14 = float(fHslider3);
		float fSlow15 = 2.5e-05f * fSlow14 + fSlow13 + fSlow12 + 0.001001f;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow17 = fSlow7 * fSlow4 * fSlow5;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = 3.675e-07f * fSlow14 + fSlow2 * (4.8222e-07f - fSlow6) + fSlow0 * (1.176175e-05f * fSlow2 + 9.925e-07f) + 3.97e-08f;
		float fSlow20 = fSlow2 * (fSlow3 + 1.645e-11f) + fSlow14 * (fSlow1 + 1.175e-10f * (1.0f - fSlow2)) + fConst28 * fSlow7 * fSlow16 * (fSlow19 + fConst28 * fSlow18 * fSlow15);
		float fSlow21 = fSlow13 + fSlow12 + 0.015726f;
		float fSlow22 = Fa_flip_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst28 * fSlow8 * (fConst28 * fSlow17 * fSlow22 * (fSlow21 + fConst28 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst28 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst28 * fSlow7 * Fa_flip_faustpower2_f(fSlow4) * fSlow5 * Fa_flip_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = float(fHslider4);
		float fSlow30 = std::pow(1e+01f, 0.05f * (float(fHslider5) + -2.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow11 * (float(input0[i0]) + float(input1[i0])) + 0.25f) - fRec26[1] - fConst29;
			fRec26[0] = fRec26[1] + fConst32 * fTemp0;
			float fRec27 = fConst31 * fTemp0;
			float fTemp1 = fRec27 - fRec24[1];
			fRec24[0] = fRec24[1] + fConst35 * fTemp1;
			float fRec25 = fRec24[1] + fConst34 * fTemp1;
			float fTemp2 = fRec20[1] + fSlow5 * (fSlow20 * fRec25 + fSlow10 * (fRec21[1] + fSlow9 * fRec22[1]));
			float fTemp3 = fSlow23 * fTemp2;
			float fTemp4 = fSlow9 * (fRec22[1] + fSlow27 * (fSlow15 * fRec25 - fSlow26 * fTemp2 - fSlow25 * fTemp2));
			fRec20[0] = 2.0f * (fRec20[1] + fSlow9 * (fTemp4 + fSlow24 * fRec25 + fRec21[1] - fTemp3)) - fRec20[1];
			fRec21[0] = 2.0f * (fRec21[1] + fTemp4) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] - fSlow28 * fTemp2) - fRec22[1];
			float fRec23 = fTemp3;
			float fTemp5 = std::fabs(8.0f * fRec23);
			float fTemp6 = ((fTemp5 > fRec19[1]) ? fConst37 : fConst36);
			fRec19[0] = fTemp5 * (1.0f - fTemp6) + fRec19[1] * fTemp6;
			float fTemp7 = fSlow29 * fRec19[0] + 1.0f;
			float fTemp8 = 8.0f * (fRec23 / (fTemp7 * std::sqrt(Fa_flip_faustpower2_f(std::fabs(8.0f * (fRec23 / fTemp7))) + 1.0f)));
			float fTemp9 = fTemp8 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst39 * fTemp9;
			float fTemp10 = fRec15[1] + fConst38 * fTemp9;
			fRec16[0] = fRec16[1] + fConst40 * fTemp10;
			float fRec17 = fTemp10;
			float fRec18 = fRec16[1] + fConst26 * fTemp10;
			float fTemp11 = fTemp8 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp12 = fRec12[1] + fConst42 * fTemp11;
			fRec12[0] = 2.0f * fTemp12 - fRec12[1];
			float fTemp13 = fRec13[1] + fConst24 * fTemp12;
			fRec13[0] = 2.0f * fTemp13 - fRec13[1];
			float fRec14 = fConst41 * fTemp11 + fConst25 * (fConst25 * fTemp13 + fConst43 * fTemp12);
			float fTemp14 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp15 = fRec9[1] + fConst45 * fTemp14;
			fRec9[0] = 2.0f * fTemp15 - fRec9[1];
			float fTemp16 = fRec10[1] + fConst17 * fTemp15;
			fRec10[0] = 2.0f * fTemp16 - fRec10[1];
			float fRec11 = fConst44 * fTemp14 + fConst18 * (fConst18 * fTemp16 + fConst46 * fTemp15);
			float fTemp17 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp18 = fRec6[1] + fConst48 * fTemp17;
			fRec6[0] = 2.0f * fTemp18 - fRec6[1];
			float fTemp19 = fRec7[1] + fConst10 * fTemp18;
			fRec7[0] = 2.0f * fTemp19 - fRec7[1];
			float fRec8 = fConst47 * fTemp17 + fConst11 * (fConst11 * fTemp19 + fConst49 * fTemp18);
			float fTemp20 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst51 * fTemp20;
			float fTemp21 = fRec3[1] + fConst50 * fTemp20;
			fRec4[0] = fRec4[1] + fConst52 * fTemp21;
			float fRec5 = fRec4[1] + fConst1 * fTemp21;
			float fTemp22 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst54 * fTemp22;
			float fTemp23 = fRec0[1] + fConst53 * fTemp22;
			fRec1[0] = fRec1[1] + fConst52 * fTemp23;
			float fRec2 = fRec1[1] + fConst1 * fTemp23;
			float fTemp24 = fSlow30 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp24);
			output1[i0] = FAUSTFLOAT(fTemp24);
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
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
dsp* makeFa_flip()    { return new Fa_flip(); }

/* link with : "" */
static float Fa_bassmod_faustpower6_f(float value) {
	return value * value * value * value * value * value;
}
class Fa_bassmod : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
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
	FAUSTFLOAT fHslider1;
	float fConst28;
	float fConst29;
	float fConst30;
	float fConst31;
	FAUSTFLOAT fHslider2;
	float fConst33;
	float fConst34;
	float fRec29[2];
	float fConst36;
	float fConst37;
	float fRec27[2];
	float fConst39;
	float fConst40;
	float fConst41;
	float fRec25[2];
	FAUSTFLOAT fHslider3;
	float fRec31[2];
	float fRec22[2];
	float fRec23[2];
	float fConst43;
	float fConst44;
	float fConst45;
	float fRec20[2];
	FAUSTFLOAT fHslider4;
	float fRec33[2];
	float fConst46;
	float fConst47;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fConst48;
	float fConst49;
	float fRec15[2];
	float fConst50;
	float fRec16[2];
	float fConst51;
	float fConst52;
	float fRec12[2];
	float fRec13[2];
	float fConst53;
	float fConst54;
	float fConst55;
	float fRec9[2];
	float fRec10[2];
	float fConst56;
	float fConst57;
	float fConst58;
	float fRec6[2];
	float fRec7[2];
	float fConst59;
	float fConst60;
	float fConst61;
	float fRec3[2];
	float fConst62;
	float fRec4[2];
	float fConst63;
	float fConst64;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[64];
	int iConst67;
	float fConst69;
	int iConst70;
	float fConst71;
	FAUSTFLOAT fHslider6;
 public:
	Fa_bassmod() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(12252.211f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(1.9e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 7162.831f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(342.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 2529.4421f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		float fConst19 = std::max<float>(0.001f, std::min<float>(72.5f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 364.42474f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(136.65929f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = 6.2831855f / fConst0;
		fConst29 = 2513.2742f / fConst0;
		fConst30 = 3.1415927f / fConst0;
		fConst31 = tanhf(0.15f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(56.548668f / fConst0, 1.5676547f)));
		fConst33 = std::min<float>(3.4028235e+38f, 1.0f / (fConst32 + 1.0f));
		fConst34 = 2.0f * fConst32 * fConst33;
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst36 = fConst35 * std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = fConst38 * fConst39;
		fConst41 = 2.0f * fConst40;
		float fConst42 = std::tan(std::max<float>(0.0f, std::min<float>(7853.9814f / fConst0, 1.5676547f)));
		fConst43 = std::min<float>(3.4028235e+38f, 1.0f / (fConst42 + 1.0f));
		fConst44 = fConst42 * fConst43;
		fConst45 = 2.0f * fConst44;
		fConst46 = std::exp(-(8.333333f / fConst0));
		fConst47 = std::exp(-(166.66667f / fConst0));
		fConst48 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst49 = 2.0f * fConst48;
		fConst50 = 2.0f * fConst26;
		fConst51 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst52 = fConst24 * fConst51;
		fConst53 = 577.5743f / fConst20;
		fConst54 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst55 = fConst17 * fConst54;
		fConst56 = 1790.7078f / fConst13;
		fConst57 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst58 = fConst10 * fConst57;
		fConst59 = 11352.322f / fConst6;
		fConst60 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst61 = 2.0f * fConst60;
		fConst62 = 2.0f * fConst1;
		fConst63 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst64 = 2.0f * fConst63;
		float fConst65 = std::max<float>(0.0f, 0.0003f * fConst0);
		int iConst66 = int(std::min<float>(257.0f, fConst65));
		iConst67 = std::min<int>(257, std::max<int>(0, iConst66 + 1));
		float fConst68 = std::floor(fConst65);
		fConst69 = fConst65 - fConst68;
		iConst70 = std::min<int>(257, std::max<int>(0, iConst66));
		fConst71 = fConst68 + (1.0f - fConst65);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(-2.0f);
		fHslider1 = FAUSTFLOAT(5e+02f);
		fHslider2 = FAUSTFLOAT(6.0f);
		fHslider3 = FAUSTFLOAT(4.0f);
		fHslider4 = FAUSTFLOAT(2.0f);
		fHslider5 = FAUSTFLOAT(1.0f);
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
			fRec25[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec31[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec22[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec23[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec20[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec33[l7] = 0.0f;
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
	virtual Fa_bassmod* clone() {
		return new Fa_bassmod();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(34.0f), FAUSTFLOAT(0.034f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Bass", &fHslider3, FAUSTFLOAT(4.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Middle", &fHslider0, FAUSTFLOAT(-2.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Mid at", &fHslider1, FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(2.5e+03f), FAUSTFLOAT(2.32f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->addHorizontalSlider("Squeeze", &fHslider5, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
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
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = std::max<float>(0.001f, std::min<float>(float(fHslider1), fConst4));
		float fSlow3 = std::sin(fConst28 * fSlow2);
		float fSlow4 = fConst29 * (std::pow(1e+01f, 0.05f * std::fabs(fSlow0)) / fSlow3);
		float fSlow5 = fConst29 / fSlow3;
		float fSlow6 = ((iSlow1) ? fSlow5 : fSlow4);
		float fSlow7 = std::tan(std::max<float>(0.0f, std::min<float>(fConst30 * fSlow2, 1.5676547f)));
		float fSlow8 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow7 * (fSlow7 + fSlow6) + 1.0f));
		float fSlow9 = std::max<float>(std::fabs(fSlow6), 1.0f);
		float fSlow10 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow12 = ((iSlow1) ? fSlow4 : fSlow5);
		float fSlow13 = std::pow(1e+01f, 0.05f * float(fHslider4));
		float fSlow14 = float(fHslider5);
		float fSlow15 = 0.6666667f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -2.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow10 * (float(input0[i0]) + float(input1[i0])) + 0.15f) - fRec29[1] - fConst31;
			fRec29[0] = fRec29[1] + fConst34 * fTemp0;
			float fRec30 = fConst33 * fTemp0;
			float fTemp1 = fRec30 - fRec27[1];
			fRec27[0] = fRec27[1] + fConst37 * fTemp1;
			float fRec28 = fRec27[1] + fConst36 * fTemp1;
			float fTemp2 = fRec28 - fRec25[1];
			fRec25[0] = fRec25[1] + fConst41 * fTemp2;
			float fRec26 = fRec25[1] + fConst40 * fTemp2;
			float fTemp3 = fRec28 - fRec31[1];
			fRec31[0] = fRec31[1] + fConst41 * fTemp3;
			float fRec32 = fConst39 * fTemp3;
			float fTemp4 = fRec32 + fSlow11 * fRec26 - (fSlow6 * fRec22[1] + (fSlow7 * fSlow9 * fRec22[1] + fRec23[1]) / fSlow9) / fSlow9;
			float fTemp5 = fRec22[1] + fSlow7 * fSlow9 * fTemp4 * fSlow8;
			fRec22[0] = 2.0f * fTemp5 - fRec22[1];
			float fTemp6 = fRec23[1] + fSlow7 * fSlow9 * fTemp5;
			fRec23[0] = 2.0f * fTemp6 - fRec23[1];
			float fRec24 = fTemp4 * fSlow8 + (fTemp5 * fSlow12 + fTemp6 / fSlow9) / fSlow9;
			float fTemp7 = fRec24 - fRec20[1];
			fRec20[0] = fRec20[1] + fConst45 * fTemp7;
			float fRec21 = fConst43 * fTemp7;
			float fTemp8 = fRec24 - fRec33[1];
			fRec33[0] = fRec33[1] + fConst45 * fTemp8;
			float fRec34 = fRec33[1] + fConst44 * fTemp8;
			float fTemp9 = fRec34 + fSlow13 * fRec21;
			float fTemp10 = std::fabs(fTemp9);
			float fTemp11 = ((fTemp10 > fRec19[1]) ? fConst47 : fConst46);
			fRec19[0] = fTemp10 * (1.0f - fTemp11) + fRec19[1] * fTemp11;
			float fTemp12 = fSlow14 * fRec19[0] + 1.0f;
			float fTemp13 = fTemp9 / (fTemp12 * std::pow(Fa_bassmod_faustpower6_f(std::fabs(fTemp9 / fTemp12)) + 1.0f, 0.16666667f));
			float fTemp14 = fTemp13 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst49 * fTemp14;
			float fTemp15 = fRec15[1] + fConst48 * fTemp14;
			fRec16[0] = fRec16[1] + fConst50 * fTemp15;
			float fRec17 = fTemp15;
			float fRec18 = fRec16[1] + fConst26 * fTemp15;
			float fTemp16 = fTemp13 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp17 = fRec12[1] + fConst52 * fTemp16;
			fRec12[0] = 2.0f * fTemp17 - fRec12[1];
			float fTemp18 = fRec13[1] + fConst24 * fTemp17;
			fRec13[0] = 2.0f * fTemp18 - fRec13[1];
			float fRec14 = fConst51 * fTemp16 + fConst25 * (fConst25 * fTemp18 + fConst53 * fTemp17);
			float fTemp19 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp20 = fRec9[1] + fConst55 * fTemp19;
			fRec9[0] = 2.0f * fTemp20 - fRec9[1];
			float fTemp21 = fRec10[1] + fConst17 * fTemp20;
			fRec10[0] = 2.0f * fTemp21 - fRec10[1];
			float fRec11 = fConst54 * fTemp19 + fConst18 * (fConst18 * fTemp21 + fConst56 * fTemp20);
			float fTemp22 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp23 = fRec6[1] + fConst58 * fTemp22;
			fRec6[0] = 2.0f * fTemp23 - fRec6[1];
			float fTemp24 = fRec7[1] + fConst10 * fTemp23;
			fRec7[0] = 2.0f * fTemp24 - fRec7[1];
			float fRec8 = fConst57 * fTemp22 + fConst11 * (fConst11 * fTemp24 + fConst59 * fTemp23);
			float fTemp25 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst61 * fTemp25;
			float fTemp26 = fRec3[1] + fConst60 * fTemp25;
			fRec4[0] = fRec4[1] + fConst62 * fTemp26;
			float fRec5 = fRec4[1] + fConst1 * fTemp26;
			float fTemp27 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst64 * fTemp27;
			float fTemp28 = fRec0[1] + fConst63 * fTemp27;
			fRec1[0] = fRec1[1] + fConst62 * fTemp28;
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp28;
			float fTemp29 = fSlow15 * (fRec2[IOTA0 & 63] + 0.5f * (fConst71 * fRec2[(IOTA0 - iConst70) & 63] + fConst69 * fRec2[(IOTA0 - iConst67) & 63]));
			output0[i0] = FAUSTFLOAT(fTemp29);
			output1[i0] = FAUSTFLOAT(fTemp29);
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec25[1] = fRec25[0];
			fRec31[1] = fRec31[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec20[1] = fRec20[0];
			fRec33[1] = fRec33[0];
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
dsp* makeFa_bassmod()    { return new Fa_bassmod(); }

/* link with : "" */
static float Fa_bassgrind_faustpower2_f(float value) {
	return value * value;
}
static float Fa_bassgrind_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_bassgrind : public dsp {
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
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst28;
	float fConst29;
	float fConst30;
	float fConst31;
	float fConst32;
	float fRec28[2];
	FAUSTFLOAT fHslider2;
	float fConst34;
	float fConst35;
	float fRec26[2];
	float fConst37;
	float fConst38;
	float fRec24[2];
	float fConst39;
	float fConst40;
	float fConst41;
	float fRec30[2];
	float fConst42;
	float fRec31[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fRec20[2];
	float fRec21[2];
	float fRec22[2];
	float fConst43;
	float fConst44;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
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
	int IOTA0;
	float fRec2[64];
	int iConst64;
	float fConst66;
	int iConst67;
	float fConst68;
	FAUSTFLOAT fHslider6;
 public:
	Fa_bassgrind() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(12252.211f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(1.9e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 7162.831f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(342.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 2529.4421f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		float fConst19 = std::max<float>(0.001f, std::min<float>(72.5f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 364.42474f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(136.65929f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = 0.5f / fConst0;
		fConst29 = tanhf(0.3f);
		fConst30 = std::tan(std::max<float>(0.0f, std::min<float>(691.1504f / fConst0, 1.5676547f)));
		fConst31 = std::min<float>(3.4028235e+38f, 1.0f / (fConst30 + 1.0f));
		fConst32 = 2.0f * fConst30 * fConst31;
		float fConst33 = std::tan(std::max<float>(0.0f, std::min<float>(188.49556f / fConst0, 1.5676547f)));
		fConst34 = std::min<float>(3.4028235e+38f, 1.0f / (fConst33 + 1.0f));
		fConst35 = 2.0f * fConst33 * fConst34;
		float fConst36 = std::tan(std::max<float>(0.0f, std::min<float>(18849.557f / fConst0, 1.5676547f)));
		fConst37 = fConst36 * std::min<float>(3.4028235e+38f, 1.0f / (fConst36 + 1.0f));
		fConst38 = 2.0f * fConst37;
		fConst39 = fConst30 + 1.4142135f;
		fConst40 = fConst30 * std::min<float>(3.4028235e+38f, 1.0f / (fConst30 * fConst39 + 1.0f));
		fConst41 = 2.0f * fConst40;
		fConst42 = 2.0f * fConst30;
		fConst43 = std::exp(-(8.333333f / fConst0));
		fConst44 = std::exp(-(166.66667f / fConst0));
		fConst45 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst46 = 2.0f * fConst45;
		fConst47 = 2.0f * fConst26;
		fConst48 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst49 = fConst24 * fConst48;
		fConst50 = 577.5743f / fConst20;
		fConst51 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst52 = fConst17 * fConst51;
		fConst53 = 1790.7078f / fConst13;
		fConst54 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst55 = fConst10 * fConst54;
		fConst56 = 11352.322f / fConst6;
		fConst57 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst58 = 2.0f * fConst57;
		fConst59 = 2.0f * fConst1;
		fConst60 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst61 = 2.0f * fConst60;
		float fConst62 = std::max<float>(0.0f, 0.0003f * fConst0);
		int iConst63 = int(std::min<float>(257.0f, fConst62));
		iConst64 = std::min<int>(257, std::max<int>(0, iConst63 + 1));
		float fConst65 = std::floor(fConst62);
		fConst66 = fConst62 - fConst65;
		iConst67 = std::min<int>(257, std::max<int>(0, iConst63));
		fConst68 = fConst65 + (1.0f - fConst62);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.55f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(28.0f);
		fHslider3 = FAUSTFLOAT(0.8f);
		fHslider4 = FAUSTFLOAT(0.5f);
		fHslider5 = FAUSTFLOAT(1.0f);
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
			fRec31[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec20[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec21[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec22[l7] = 0.0f;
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
	virtual Fa_bassgrind* clone() {
		return new Fa_bassgrind();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Clean low", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(28.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(58.0f), FAUSTFLOAT(0.058f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->addHorizontalSlider("Squeeze", &fHslider5, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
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
		float fSlow1 = 1.81984e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.603734e-09f * fSlow0 - 4.009335e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -5.40265e-12f) + fSlow1 + 4.5496e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 3.089625e-07f * fSlow2;
		float fSlow7 = fSlow2 * (1.23585e-05f * fSlow0 + -1.36125e-08f - fSlow6) + 1.873476e-05f * fSlow0 + 6.33809e-07f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst28 * fSlow8;
		float fSlow10 = fConst28 * fSlow7;
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = float(fHslider3);
		float fSlow13 = 0.02247f * fSlow0;
		float fSlow14 = 0.00055f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 0.0001175f * fSlow15 + fSlow14 + fSlow13 + 0.00056175f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 1.6544e-07f * fSlow15 + fSlow2 * (3.735875e-07f - fSlow6) + fSlow0 * (1.23585e-05f * fSlow2 + 3.24676e-06f) + 8.1169e-08f;
		float fSlow21 = fSlow2 * (fSlow3 + 4.009335e-11f) + fSlow15 * (fSlow1 + 4.5496e-11f * (1.0f - fSlow2)) + fConst28 * fSlow7 * fSlow17 * (fSlow20 + fConst28 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.00208725f;
		float fSlow23 = Fa_bassgrind_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst28 * fSlow8 * (fConst28 * fSlow18 * fSlow23 * (fSlow22 + fConst28 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst28 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst28 * fSlow7 * Fa_bassgrind_faustpower2_f(fSlow4) * fSlow5 * Fa_bassgrind_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = float(fHslider5);
		float fSlow31 = 0.6666667f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -2.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = fTemp0 - fRec28[1];
			fRec28[0] = fRec28[1] + fConst32 * fTemp1;
			float fRec29 = fConst31 * fTemp1;
			float fTemp2 = tanhf(fSlow11 * fRec29 + 0.3f) - fRec26[1] - fConst29;
			fRec26[0] = fRec26[1] + fConst35 * fTemp2;
			float fRec27 = fConst34 * fTemp2;
			float fTemp3 = fRec27 - fRec24[1];
			fRec24[0] = fRec24[1] + fConst38 * fTemp3;
			float fRec25 = fRec24[1] + fConst37 * fTemp3;
			float fTemp4 = fTemp0 - (fConst39 * fRec30[1] + fRec31[1]);
			fRec30[0] = fRec30[1] + fConst41 * fTemp4;
			float fTemp5 = fRec30[1] + fConst40 * fTemp4;
			fRec31[0] = fRec31[1] + fConst42 * fTemp5;
			float fRec32 = fRec31[1] + fConst30 * fTemp5;
			float fTemp6 = fSlow12 * fRec32 + 0.8f * fRec25;
			float fTemp7 = fRec20[1] + fSlow5 * (fSlow21 * fTemp6 + fSlow10 * (fRec21[1] + fSlow9 * fRec22[1]));
			float fTemp8 = fSlow24 * fTemp7;
			float fTemp9 = fSlow9 * (fRec22[1] + fSlow28 * (fSlow16 * fTemp6 - fSlow27 * fTemp7 - fSlow26 * fTemp7));
			fRec20[0] = 2.0f * (fRec20[1] + fSlow9 * (fTemp9 + fSlow25 * fTemp6 + fRec21[1] - fTemp8)) - fRec20[1];
			fRec21[0] = 2.0f * (fRec21[1] + fTemp9) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] - fSlow29 * fTemp7) - fRec22[1];
			float fRec23 = fTemp8;
			float fTemp10 = std::fabs(8.0f * fRec23);
			float fTemp11 = ((fTemp10 > fRec19[1]) ? fConst44 : fConst43);
			fRec19[0] = fTemp10 * (1.0f - fTemp11) + fRec19[1] * fTemp11;
			float fTemp12 = fSlow30 * fRec19[0] + 1.0f;
			float fTemp13 = 8.0f * (fRec23 / (fTemp12 * std::sqrt(Fa_bassgrind_faustpower2_f(std::fabs(8.0f * (fRec23 / fTemp12))) + 1.0f)));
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
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp28;
			float fTemp29 = fSlow31 * (fRec2[IOTA0 & 63] + 0.5f * (fConst68 * fRec2[(IOTA0 - iConst67) & 63] + fConst66 * fRec2[(IOTA0 - iConst64) & 63]));
			output0[i0] = FAUSTFLOAT(fTemp29);
			output1[i0] = FAUSTFLOAT(fTemp29);
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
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
dsp* makeFa_bassgrind()    { return new Fa_bassgrind(); }

/* link with : "" */
class Fa_bassdub : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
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
	FAUSTFLOAT fHslider1;
	float fConst28;
	float fConst29;
	float fConst30;
	float fConst31;
	FAUSTFLOAT fHslider2;
	float fConst33;
	float fConst34;
	float fRec29[2];
	float fConst36;
	float fConst37;
	float fRec27[2];
	float fConst39;
	float fConst40;
	float fConst41;
	float fRec25[2];
	FAUSTFLOAT fHslider3;
	float fRec31[2];
	float fRec22[2];
	float fRec23[2];
	float fConst43;
	float fConst44;
	float fConst45;
	float fRec20[2];
	FAUSTFLOAT fHslider4;
	float fRec33[2];
	float fConst46;
	float fConst47;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fConst48;
	float fConst49;
	float fRec15[2];
	float fConst50;
	float fRec16[2];
	float fConst51;
	float fConst52;
	float fRec12[2];
	float fRec13[2];
	float fConst53;
	float fConst54;
	float fConst55;
	float fRec9[2];
	float fRec10[2];
	float fConst56;
	float fConst57;
	float fConst58;
	float fRec6[2];
	float fRec7[2];
	float fConst59;
	float fConst60;
	float fConst61;
	float fRec3[2];
	float fConst62;
	float fRec4[2];
	float fConst63;
	float fConst64;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider6;
 public:
	Fa_bassdub() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(9424.778f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(1.2e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 4523.8936f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(216.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 1597.5424f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		float fConst19 = std::max<float>(0.001f, std::min<float>(6e+01f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 301.5929f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(113.097336f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = 6.2831855f / fConst0;
		fConst29 = 2513.2742f / fConst0;
		fConst30 = 3.1415927f / fConst0;
		fConst31 = tanhf(0.3f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(56.548668f / fConst0, 1.5676547f)));
		fConst33 = std::min<float>(3.4028235e+38f, 1.0f / (fConst32 + 1.0f));
		fConst34 = 2.0f * fConst32 * fConst33;
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst36 = fConst35 * std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = fConst38 * fConst39;
		fConst41 = 2.0f * fConst40;
		float fConst42 = std::tan(std::max<float>(0.0f, std::min<float>(7853.9814f / fConst0, 1.5676547f)));
		fConst43 = std::min<float>(3.4028235e+38f, 1.0f / (fConst42 + 1.0f));
		fConst44 = fConst42 * fConst43;
		fConst45 = 2.0f * fConst44;
		fConst46 = std::exp(-(8.333333f / fConst0));
		fConst47 = std::exp(-(166.66667f / fConst0));
		fConst48 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst49 = 2.0f * fConst48;
		fConst50 = 2.0f * fConst26;
		fConst51 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst52 = fConst24 * fConst51;
		fConst53 = 601.75696f / fConst20;
		fConst54 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst55 = fConst17 * fConst54;
		fConst56 = 1130.9734f / fConst13;
		fConst57 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst58 = fConst10 * fConst57;
		fConst59 = 5695.2446f / fConst6;
		fConst60 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst61 = 2.0f * fConst60;
		fConst62 = 2.0f * fConst1;
		fConst63 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst64 = 2.0f * fConst63;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(-2.0f);
		fHslider1 = FAUSTFLOAT(5e+02f);
		fHslider2 = FAUSTFLOAT(8.0f);
		fHslider3 = FAUSTFLOAT(4.0f);
		fHslider4 = FAUSTFLOAT(2.0f);
		fHslider5 = FAUSTFLOAT(1.0f);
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
			fRec25[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec31[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec22[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec23[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec20[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec33[l7] = 0.0f;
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
	virtual Fa_bassdub* clone() {
		return new Fa_bassdub();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(36.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Bass", &fHslider3, FAUSTFLOAT(4.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Middle", &fHslider0, FAUSTFLOAT(-2.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Mid at", &fHslider1, FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(2.5e+03f), FAUSTFLOAT(2.32f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->addHorizontalSlider("Squeeze", &fHslider5, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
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
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = std::max<float>(0.001f, std::min<float>(float(fHslider1), fConst4));
		float fSlow3 = std::sin(fConst28 * fSlow2);
		float fSlow4 = fConst29 * (std::pow(1e+01f, 0.05f * std::fabs(fSlow0)) / fSlow3);
		float fSlow5 = fConst29 / fSlow3;
		float fSlow6 = ((iSlow1) ? fSlow5 : fSlow4);
		float fSlow7 = std::tan(std::max<float>(0.0f, std::min<float>(fConst30 * fSlow2, 1.5676547f)));
		float fSlow8 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow7 * (fSlow7 + fSlow6) + 1.0f));
		float fSlow9 = std::max<float>(std::fabs(fSlow6), 1.0f);
		float fSlow10 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow12 = ((iSlow1) ? fSlow4 : fSlow5);
		float fSlow13 = std::pow(1e+01f, 0.05f * float(fHslider4));
		float fSlow14 = float(fHslider5);
		float fSlow15 = std::pow(1e+01f, 0.05f * (float(fHslider6) + -2.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow10 * (float(input0[i0]) + float(input1[i0])) + 0.3f) - fRec29[1] - fConst31;
			fRec29[0] = fRec29[1] + fConst34 * fTemp0;
			float fRec30 = fConst33 * fTemp0;
			float fTemp1 = fRec30 - fRec27[1];
			fRec27[0] = fRec27[1] + fConst37 * fTemp1;
			float fRec28 = fRec27[1] + fConst36 * fTemp1;
			float fTemp2 = fRec28 - fRec25[1];
			fRec25[0] = fRec25[1] + fConst41 * fTemp2;
			float fRec26 = fRec25[1] + fConst40 * fTemp2;
			float fTemp3 = fRec28 - fRec31[1];
			fRec31[0] = fRec31[1] + fConst41 * fTemp3;
			float fRec32 = fConst39 * fTemp3;
			float fTemp4 = fRec32 + fSlow11 * fRec26 - (fSlow6 * fRec22[1] + (fSlow7 * fSlow9 * fRec22[1] + fRec23[1]) / fSlow9) / fSlow9;
			float fTemp5 = fRec22[1] + fSlow7 * fSlow9 * fTemp4 * fSlow8;
			fRec22[0] = 2.0f * fTemp5 - fRec22[1];
			float fTemp6 = fRec23[1] + fSlow7 * fSlow9 * fTemp5;
			fRec23[0] = 2.0f * fTemp6 - fRec23[1];
			float fRec24 = fTemp4 * fSlow8 + (fTemp5 * fSlow12 + fTemp6 / fSlow9) / fSlow9;
			float fTemp7 = fRec24 - fRec20[1];
			fRec20[0] = fRec20[1] + fConst45 * fTemp7;
			float fRec21 = fConst43 * fTemp7;
			float fTemp8 = fRec24 - fRec33[1];
			fRec33[0] = fRec33[1] + fConst45 * fTemp8;
			float fRec34 = fRec33[1] + fConst44 * fTemp8;
			float fTemp9 = fRec34 + fSlow13 * fRec21;
			float fTemp10 = std::fabs(fTemp9);
			float fTemp11 = ((fTemp10 > fRec19[1]) ? fConst47 : fConst46);
			fRec19[0] = fTemp10 * (1.0f - fTemp11) + fRec19[1] * fTemp11;
			float fTemp12 = fSlow14 * fRec19[0] + 1.0f;
			float fTemp13 = fTemp9 / (fTemp12 * std::pow(std::pow(std::fabs(fTemp9 / fTemp12), 2.2f) + 1.0f, 0.45454547f));
			float fTemp14 = fTemp13 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst49 * fTemp14;
			float fTemp15 = fRec15[1] + fConst48 * fTemp14;
			fRec16[0] = fRec16[1] + fConst50 * fTemp15;
			float fRec17 = fTemp15;
			float fRec18 = fRec16[1] + fConst26 * fTemp15;
			float fTemp16 = fTemp13 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp17 = fRec12[1] + fConst52 * fTemp16;
			fRec12[0] = 2.0f * fTemp17 - fRec12[1];
			float fTemp18 = fRec13[1] + fConst24 * fTemp17;
			fRec13[0] = 2.0f * fTemp18 - fRec13[1];
			float fRec14 = fConst51 * fTemp16 + fConst25 * (fConst25 * fTemp18 + fConst53 * fTemp17);
			float fTemp19 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp20 = fRec9[1] + fConst55 * fTemp19;
			fRec9[0] = 2.0f * fTemp20 - fRec9[1];
			float fTemp21 = fRec10[1] + fConst17 * fTemp20;
			fRec10[0] = 2.0f * fTemp21 - fRec10[1];
			float fRec11 = fConst54 * fTemp19 + fConst18 * (fConst18 * fTemp21 + fConst56 * fTemp20);
			float fTemp22 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp23 = fRec6[1] + fConst58 * fTemp22;
			fRec6[0] = 2.0f * fTemp23 - fRec6[1];
			float fTemp24 = fRec7[1] + fConst10 * fTemp23;
			fRec7[0] = 2.0f * fTemp24 - fRec7[1];
			float fRec8 = fConst57 * fTemp22 + fConst11 * (fConst11 * fTemp24 + fConst59 * fTemp23);
			float fTemp25 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst61 * fTemp25;
			float fTemp26 = fRec3[1] + fConst60 * fTemp25;
			fRec4[0] = fRec4[1] + fConst62 * fTemp26;
			float fRec5 = fRec4[1] + fConst1 * fTemp26;
			float fTemp27 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst64 * fTemp27;
			float fTemp28 = fRec0[1] + fConst63 * fTemp27;
			fRec1[0] = fRec1[1] + fConst62 * fTemp28;
			float fRec2 = fRec1[1] + fConst1 * fTemp28;
			float fTemp29 = fSlow15 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp29);
			output1[i0] = FAUSTFLOAT(fTemp29);
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec25[1] = fRec25[0];
			fRec31[1] = fRec31[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec20[1] = fRec20[0];
			fRec33[1] = fRec33[0];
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
dsp* makeFa_bassdub()    { return new Fa_bassdub(); }

class Fs_green : public dsp {
 private:
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fRec2[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst4;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
 public:
	Fs_green() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(2199.1147f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		fConst4 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(24.0f);
		fHslider1 = FAUSTFLOAT(2.6e+03f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec2[l0] = 0.0f;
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
	virtual Fs_green* clone() {
		return new Fs_green();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(2.6e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(7e+03f), FAUSTFLOAT(6.7f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * (float(fHslider1) + 7e+02f), 1.5676547f)));
		float fSlow2 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = std::pow(1e+01f, 0.05f * (float(fHslider2) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = fTemp0 - fRec2[1];
			fRec2[0] = fRec2[1] + fConst3 * fTemp1;
			float fRec3 = fConst2 * fTemp1;
			float fTemp2 = fSlow0 * fRec3;
			float fTemp3 = fTemp0 + 0.8095623f * float((fTemp2 > 0.0f) - (fTemp2 < 0.0f)) * (1.0f - std::exp(-(2.0f * std::fabs(fTemp2)))) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow3 * fTemp3;
			float fRec1 = fRec0[1] + fSlow2 * fTemp3;
			float fTemp4 = fSlow4 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_green()    { return new Fs_green(); }

class Fs_moss2 : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fRec2[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst4;
	float fRec0[2];
	float fConst5;
	float fConst6;
	float fConst7;
	float fRec4[2];
	float fConst8;
	float fRec5[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
 public:
	Fs_moss2() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(565.4867f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		fConst4 = 3.1415927f / fConst0;
		fConst5 = fConst1 + 1.4142135f;
		fConst6 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst5 + 1.0f));
		fConst7 = 2.0f * fConst6;
		fConst8 = 2.0f * fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(22.0f);
		fHslider1 = FAUSTFLOAT(3.2e+03f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec2[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec4[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec5[l3] = 0.0f;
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
	virtual Fs_moss2* clone() {
		return new Fs_moss2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Low", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(22.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(3.2e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.5f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * float(fHslider1), 1.5676547f)));
		float fSlow2 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = float(fHslider2);
		float fSlow5 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -3.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = fTemp0 - fRec2[1];
			fRec2[0] = fRec2[1] + fConst3 * fTemp1;
			float fRec3 = fConst2 * fTemp1;
			float fTemp2 = fSlow0 * fRec3;
			float fTemp3 = 1.2872169f * float((fTemp2 > 0.0f) - (fTemp2 < 0.0f)) * (1.0f - std::exp(-(1.5f * std::fabs(fTemp2)))) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow3 * fTemp3;
			float fRec1 = fRec0[1] + fSlow2 * fTemp3;
			float fTemp4 = fTemp0 - (fConst5 * fRec4[1] + fRec5[1]);
			fRec4[0] = fRec4[1] + fConst7 * fTemp4;
			float fTemp5 = fRec4[1] + fConst6 * fTemp4;
			fRec5[0] = fRec5[1] + fConst8 * fTemp5;
			float fRec6 = fRec5[1] + fConst1 * fTemp5;
			float fTemp6 = fSlow5 * (fSlow4 * fRec6 + 0.7f * fRec1);
			output0[i0] = FAUSTFLOAT(fTemp6);
			output1[i0] = FAUSTFLOAT(fTemp6);
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFs_moss2()    { return new Fs_moss2(); }

static float Fs_gold_faustpower2_f(float value) {
	return value * value;
}
class Fs_gold : public dsp {
 private:
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fRec4[2];
	FAUSTFLOAT fHslider0;
	float fConst5;
	float fConst6;
	float fRec2[2];
	float fConst8;
	float fConst9;
	float fConst10;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fRec6[2];
	FAUSTFLOAT fHslider2;
 public:
	Fs_gold() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(942.4778f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst5 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst6 = 2.0f * fConst5;
		float fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(5026.5483f / fConst0, 1.5676547f)));
		fConst8 = std::min<float>(3.4028235e+38f, 1.0f / (fConst7 + 1.0f));
		fConst9 = fConst7 * fConst8;
		fConst10 = 2.0f * fConst9;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec4[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec6[l3] = 0.0f;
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
	virtual Fs_gold* clone() {
		return new Fs_gold();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Dirt", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Treble", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 6e+01f * Fs_gold_faustpower2_f(fSlow0) + 1.0f;
		float fSlow2 = 0.55f * fSlow0 + 0.05f;
		float fSlow3 = 0.5f * (1.0f - 0.6f * fSlow0);
		float fSlow4 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow5 = std::pow(1e+01f, 0.05f * (float(fHslider2) + -1.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = 0.5f * fTemp0 - fRec4[1];
			fRec4[0] = fRec4[1] + fConst3 * fTemp1;
			float fRec5 = fConst2 * fTemp1;
			float fTemp2 = fSlow1 * fRec5;
			float fTemp3 = 1.0024849f * float((fTemp2 > 0.0f) - (fTemp2 < 0.0f)) * (1.0f - std::exp(-(6.0f * std::fabs(fTemp2)))) - fRec2[1];
			fRec2[0] = fRec2[1] + fConst6 * fTemp3;
			float fRec3 = fRec2[1] + fConst5 * fTemp3;
			float fTemp4 = fSlow3 * fTemp0 + fSlow2 * fRec3;
			float fTemp5 = fTemp4 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst10 * fTemp5;
			float fRec1 = fConst8 * fTemp5;
			float fTemp6 = fTemp4 - fRec6[1];
			fRec6[0] = fRec6[1] + fConst10 * fTemp6;
			float fRec7 = fRec6[1] + fConst9 * fTemp6;
			float fTemp7 = fSlow5 * (fRec7 + fSlow4 * fRec1);
			output0[i0] = FAUSTFLOAT(fTemp7);
			output1[i0] = FAUSTFLOAT(fTemp7);
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFs_gold()    { return new Fs_gold(); }

/* link with : "" */
class Fs_blues : public dsp {
 private:
	float fConst0;
	int fSampleRate;
	float fConst3;
	float fConst4;
	float fRec5[2];
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	float fConst5;
	float fRec4[2];
	float fConst7;
	float fConst8;
	float fConst9;
	float fRec2[2];
	float fRec7[2];
	FAUSTFLOAT fHslider1;
	float fConst10;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
 public:
	Fs_blues() {}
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
		fConst0 = tanhf(0.25f);
		float fConst1 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst1, 1.5676547f)));
		fConst3 = std::min<float>(3.4028235e+38f, 1.0f / (fConst2 + 1.0f));
		fConst4 = 2.0f * fConst2 * fConst3;
		fConst5 = std::pow(0.995f, 4.41e+04f / fConst1);
		float fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(785.3982f / fConst1, 1.5676547f)));
		fConst7 = std::min<float>(3.4028235e+38f, 1.0f / (fConst6 + 1.0f));
		fConst8 = fConst6 * fConst7;
		fConst9 = 2.0f * fConst8;
		fConst10 = 3.1415927f / fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(16.0f);
		fHslider1 = FAUSTFLOAT(4e+03f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec5[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec4[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec7[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec0[l5] = 0.0f;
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
	virtual Fs_blues* clone() {
		return new Fs_blues();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(16.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.04f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(4e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(1e+04f), FAUSTFLOAT(9.3f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst10 * float(fHslider1), 1.5676547f)));
		float fSlow2 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = 1.5819767f * std::pow(1e+01f, 0.05f * (float(fHslider2) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec5[1];
			fRec5[0] = fRec5[1] + fConst4 * fTemp0;
			float fRec6 = fConst3 * fTemp0;
			float fTemp1 = tanhf(fSlow0 * fRec6 + 0.25f);
			fVec0[0] = fTemp1 - fConst0;
			fRec4[0] = fConst5 * fRec4[1] + fTemp1 - fVec0[1] - fConst0;
			float fTemp2 = fRec4[0] - fRec2[1];
			fRec2[0] = fRec2[1] + fConst9 * fTemp2;
			float fRec3 = fRec2[1] + fConst8 * fTemp2;
			float fTemp3 = fRec4[0] - fRec7[1];
			fRec7[0] = fRec7[1] + fConst9 * fTemp3;
			float fRec8 = fConst7 * fTemp3;
			float fTemp4 = fRec8 + 0.7943282f * fRec3 - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow3 * fTemp4;
			float fRec1 = fRec0[1] + fSlow2 * fTemp4;
			float fTemp5 = 1.3f * fRec1;
			float fTemp6 = fSlow4 * float((fTemp5 > 0.0f) - (fTemp5 < 0.0f)) * (1.0f - std::exp(-(std::fabs(fTemp5))));
			output0[i0] = FAUSTFLOAT(fTemp6);
			output1[i0] = FAUSTFLOAT(fTemp6);
			fRec5[1] = fRec5[0];
			fVec0[1] = fVec0[0];
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
			fRec7[1] = fRec7[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_blues()    { return new Fs_blues(); }

class Fs_rodent : public dsp {
 private:
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fRec4[2];
	FAUSTFLOAT fHslider0;
	float fConst4;
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
 public:
	Fs_rodent() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(188.49556f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 43982.297f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(34.0f);
		fHslider1 = FAUSTFLOAT(0.45f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec4[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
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
	virtual Fs_rodent* clone() {
		return new Fs_rodent();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Dirt", &fHslider0, FAUSTFLOAT(34.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.06f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Filter", &fHslider1, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::pow(1e+01f, 0.05f * fSlow0);
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * (8e+03f - 1e+02f * fSlow0), 1.5676547f)));
		float fSlow3 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 + 1.0f));
		float fSlow4 = 2.0f * fSlow3;
		float fSlow5 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * std::pow(0.03f, float(fHslider1)), 1.5676547f)));
		float fSlow6 = fSlow5 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow5 + 1.0f));
		float fSlow7 = 2.0f * fSlow6;
		float fSlow8 = std::pow(1e+01f, 0.05f * (float(fHslider2) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec4[1];
			fRec4[0] = fRec4[1] + fConst3 * fTemp0;
			float fRec5 = fConst2 * fTemp0;
			float fTemp1 = fSlow1 * fRec5 - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow4 * fTemp1;
			float fRec3 = fRec2[1] + fSlow3 * fTemp1;
			float fTemp2 = 0.99f * std::max<float>(-1.0f, std::min<float>(1.0f, fRec3));
			float fTemp3 = 1.0003356f * float((fTemp2 > 0.0f) - (fTemp2 < 0.0f)) * (1.0f - std::exp(-(8.0f * std::fabs(fTemp2)))) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow7 * fTemp3;
			float fRec1 = fRec0[1] + fSlow6 * fTemp3;
			float fTemp4 = fSlow8 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_rodent()    { return new Fs_rodent(); }

/* link with : "" */
class Fs_orange : public dsp {
 private:
	float fConst0;
	int fSampleRate;
	float fConst3;
	float fConst4;
	float fRec3[2];
	float fVec0[2];
	float fConst5;
	float fRec2[2];
	FAUSTFLOAT fHslider0;
	float fConst7;
	float fConst8;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fConst10;
	float fConst11;
	float fRec5[2];
	FAUSTFLOAT fHslider2;
 public:
	Fs_orange() {}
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
		fConst0 = tanhf(0.4f);
		float fConst1 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(345.5752f / fConst1, 1.5676547f)));
		fConst3 = std::min<float>(3.4028235e+38f, 1.0f / (fConst2 + 1.0f));
		fConst4 = 2.0f * fConst2 * fConst3;
		fConst5 = std::pow(0.995f, 4.41e+04f / fConst1);
		float fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(2902.8315f / fConst1, 1.5676547f)));
		fConst7 = std::min<float>(3.4028235e+38f, 1.0f / (fConst6 + 1.0f));
		fConst8 = 2.0f * fConst6 * fConst7;
		float fConst9 = std::tan(std::max<float>(0.0f, std::min<float>(1319.4689f / fConst1, 1.5676547f)));
		fConst10 = fConst9 * std::min<float>(3.4028235e+38f, 1.0f / (fConst9 + 1.0f));
		fConst11 = 2.0f * fConst10;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(28.0f);
		fHslider1 = FAUSTFLOAT(0.55f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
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
	virtual Fs_orange* clone() {
		return new Fs_orange();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Dist", &fHslider0, FAUSTFLOAT(28.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(54.0f), FAUSTFLOAT(0.054f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = 1.0f - fSlow1;
		float fSlow3 = 1.7f * std::pow(1e+01f, 0.05f * (float(fHslider2) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec3[1];
			fRec3[0] = fRec3[1] + fConst4 * fTemp0;
			float fRec4 = fConst3 * fTemp0;
			float fTemp1 = tanhf(2.0f * fRec4 + 0.4f);
			fVec0[0] = fTemp1 - fConst0;
			fRec2[0] = fConst5 * fRec2[1] + fTemp1 - fVec0[1] - fConst0;
			float fTemp2 = std::max<float>(-1.0f, std::min<float>(1.0f, fSlow0 * fRec2[0]));
			float fTemp3 = fTemp2 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst8 * fTemp3;
			float fRec1 = fConst7 * fTemp3;
			float fTemp4 = fTemp2 - fRec5[1];
			fRec5[0] = fRec5[1] + fConst11 * fTemp4;
			float fRec6 = fRec5[1] + fConst10 * fTemp4;
			float fTemp5 = fSlow3 * (fSlow2 * fRec6 + fSlow1 * fRec1);
			output0[i0] = FAUSTFLOAT(fTemp5);
			output1[i0] = FAUSTFLOAT(fTemp5);
			fRec3[1] = fRec3[0];
			fVec0[1] = fVec0[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFs_orange()    { return new Fs_orange(); }

class Fs_metalone : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	float fConst9;
	float fConst12;
	float fConst13;
	float fConst15;
	float fConst16;
	float fRec13[2];
	float fConst17;
	float fConst18;
	float fRec10[2];
	float fRec11[2];
	float fConst19;
	FAUSTFLOAT fHslider2;
	float fConst21;
	float fConst22;
	float fConst23;
	float fRec8[2];
	FAUSTFLOAT fHslider3;
	float fRec15[2];
	float fRec5[2];
	float fRec6[2];
	float fConst25;
	float fConst26;
	float fConst27;
	float fRec3[2];
	FAUSTFLOAT fHslider4;
	float fRec17[2];
	float fConst28;
	float fConst29;
	float fRec0[2];
	float fConst30;
	float fRec1[2];
	FAUSTFLOAT fHslider5;
 public:
	Fs_metalone() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(23561.945f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 1.4142135f;
		fConst3 = 0.499f * fConst0;
		fConst4 = 6.2831855f / fConst0;
		fConst5 = 3141.5928f / fConst0;
		fConst6 = 3.1415927f / fConst0;
		float fConst7 = std::max<float>(0.001f, std::min<float>(1e+03f, fConst3)) / fConst0;
		float fConst8 = fConst0 * std::sin(6.2831855f * fConst7);
		fConst9 = 5654.8667f / fConst8;
		float fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst7, 1.5676547f)));
		float fConst11 = std::max<float>(std::fabs(fConst9), 1.0f);
		fConst12 = fConst11 * fConst10;
		fConst13 = 1.0f / fConst11;
		float fConst14 = std::tan(std::max<float>(0.0f, std::min<float>(471.2389f / fConst0, 1.5676547f)));
		fConst15 = std::min<float>(3.4028235e+38f, 1.0f / (fConst14 + 1.0f));
		fConst16 = 2.0f * fConst14 * fConst15;
		fConst17 = std::min<float>(3.4028235e+38f, 1.0f / (fConst10 * (fConst9 + fConst10) + 1.0f));
		fConst18 = fConst12 * fConst17;
		fConst19 = 14204.383f / fConst8;
		float fConst20 = std::tan(std::max<float>(0.0f, std::min<float>(314.15927f / fConst0, 1.5676547f)));
		fConst21 = std::min<float>(3.4028235e+38f, 1.0f / (fConst20 + 1.0f));
		fConst22 = fConst20 * fConst21;
		fConst23 = 2.0f * fConst22;
		float fConst24 = std::tan(std::max<float>(0.0f, std::min<float>(12566.371f / fConst0, 1.5676547f)));
		fConst25 = std::min<float>(3.4028235e+38f, 1.0f / (fConst24 + 1.0f));
		fConst26 = fConst24 * fConst25;
		fConst27 = 2.0f * fConst26;
		fConst28 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst29 = 2.0f * fConst28;
		fConst30 = 2.0f * fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(-8.0f);
		fHslider1 = FAUSTFLOAT(7e+02f);
		fHslider2 = FAUSTFLOAT(38.0f);
		fHslider3 = FAUSTFLOAT(5.0f);
		fHslider4 = FAUSTFLOAT(2.0f);
		fHslider5 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec13[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec10[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec11[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec8[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec15[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec17[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec0[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec1[l10] = 0.0f;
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
	virtual Fs_metalone* clone() {
		return new Fs_metalone();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(38.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.06f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Low", &fHslider3, FAUSTFLOAT(5.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Mid", &fHslider0, FAUSTFLOAT(-8.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Mid at", &fHslider1, FAUSTFLOAT(7e+02f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(5e+03f), FAUSTFLOAT(4.8f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("High", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = std::max<float>(0.001f, std::min<float>(float(fHslider1), fConst3));
		float fSlow3 = std::sin(fConst4 * fSlow2);
		float fSlow4 = fConst5 * (std::pow(1e+01f, 0.05f * std::fabs(fSlow0)) / fSlow3);
		float fSlow5 = fConst5 / fSlow3;
		float fSlow6 = ((iSlow1) ? fSlow5 : fSlow4);
		float fSlow7 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * fSlow2, 1.5676547f)));
		float fSlow8 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow7 * (fSlow7 + fSlow6) + 1.0f));
		float fSlow9 = std::max<float>(std::fabs(fSlow6), 1.0f);
		float fSlow10 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow12 = ((iSlow1) ? fSlow4 : fSlow5);
		float fSlow13 = std::pow(1e+01f, 0.05f * float(fHslider4));
		float fSlow14 = std::pow(1e+01f, 0.05f * (float(fHslider5) + -9.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec13[1];
			fRec13[0] = fRec13[1] + fConst16 * fTemp0;
			float fRec14 = fConst15 * fTemp0;
			float fTemp1 = fRec14 - fConst13 * (fConst13 * (fConst12 * fRec10[1] + fRec11[1]) + fConst9 * fRec10[1]);
			float fTemp2 = fRec10[1] + fConst18 * fTemp1;
			fRec10[0] = 2.0f * fTemp2 - fRec10[1];
			float fTemp3 = fRec11[1] + fConst12 * fTemp2;
			fRec11[0] = 2.0f * fTemp3 - fRec11[1];
			float fRec12 = fConst17 * fTemp1 + fConst13 * (fConst13 * fTemp3 + fConst19 * fTemp2);
			float fTemp4 = fSlow10 * fRec12;
			float fTemp5 = 1.0067836f * float((fTemp4 > 0.0f) - (fTemp4 < 0.0f)) * (1.0f - std::exp(-(5.0f * std::fabs(fTemp4))));
			float fTemp6 = fTemp5 - fRec8[1];
			fRec8[0] = fRec8[1] + fConst23 * fTemp6;
			float fRec9 = fRec8[1] + fConst22 * fTemp6;
			float fTemp7 = fTemp5 - fRec15[1];
			fRec15[0] = fRec15[1] + fConst23 * fTemp7;
			float fRec16 = fConst21 * fTemp7;
			float fTemp8 = fRec16 + fSlow11 * fRec9 - (fSlow6 * fRec5[1] + (fSlow7 * fSlow9 * fRec5[1] + fRec6[1]) / fSlow9) / fSlow9;
			float fTemp9 = fRec5[1] + fSlow7 * fSlow9 * fTemp8 * fSlow8;
			fRec5[0] = 2.0f * fTemp9 - fRec5[1];
			float fTemp10 = fRec6[1] + fSlow7 * fSlow9 * fTemp9;
			fRec6[0] = 2.0f * fTemp10 - fRec6[1];
			float fRec7 = fTemp8 * fSlow8 + (fTemp9 * fSlow12 + fTemp10 / fSlow9) / fSlow9;
			float fTemp11 = fRec7 - fRec3[1];
			fRec3[0] = fRec3[1] + fConst27 * fTemp11;
			float fRec4 = fConst25 * fTemp11;
			float fTemp12 = fRec7 - fRec17[1];
			fRec17[0] = fRec17[1] + fConst27 * fTemp12;
			float fRec18 = fRec17[1] + fConst26 * fTemp12;
			float fTemp13 = fRec18 + fSlow13 * fRec4;
			float fTemp14 = fTemp13 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst29 * fTemp14;
			float fTemp15 = fRec0[1] + fConst28 * fTemp14;
			fRec1[0] = fRec1[1] + fConst30 * fTemp15;
			float fRec2 = fRec1[1] + fConst1 * fTemp15;
			float fTemp16 = fSlow14 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp16);
			output1[i0] = FAUSTFLOAT(fTemp16);
			fRec13[1] = fRec13[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec8[1] = fRec8[0];
			fRec15[1] = fRec15[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec3[1] = fRec3[0];
			fRec17[1] = fRec17[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFs_metalone()    { return new Fs_metalone(); }

class Fs_swede : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst3;
	float fConst4;
	float fConst6;
	float fConst7;
	FAUSTFLOAT fHslider1;
	float fConst9;
	float fConst10;
	float fConst12;
	float fConst13;
	float fRec11[2];
	FAUSTFLOAT fHslider2;
	float fRec8[2];
	float fRec9[2];
	float fRec5[2];
	float fRec6[2];
	float fRec2[2];
	float fRec3[2];
	float fConst15;
	float fConst16;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_swede() {}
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
		float fConst2 = std::max<float>(0.001f, std::min<float>(2.7e+03f, fConst1)) / fConst0;
		fConst3 = 11309.733f / (fConst0 * std::sin(6.2831855f * fConst2));
		fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst2, 1.5676547f)));
		float fConst5 = std::max<float>(0.001f, std::min<float>(1.1e+03f, fConst1)) / fConst0;
		fConst6 = 5654.8667f / (fConst0 * std::sin(6.2831855f * fConst5));
		fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst8 = std::max<float>(0.001f, std::min<float>(105.0f, fConst1)) / fConst0;
		fConst9 = 565.4867f / (fConst0 * std::sin(6.2831855f * fConst8));
		fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst8, 1.5676547f)));
		float fConst11 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst12 = std::min<float>(3.4028235e+38f, 1.0f / (fConst11 + 1.0f));
		fConst13 = 2.0f * fConst11 * fConst12;
		float fConst14 = std::tan(std::max<float>(0.0f, std::min<float>(20420.352f / fConst0, 1.5676547f)));
		fConst15 = fConst14 * std::min<float>(3.4028235e+38f, 1.0f / (fConst14 + 1.0f));
		fConst16 = 2.0f * fConst15;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(14.0f);
		fHslider1 = FAUSTFLOAT(12.0f);
		fHslider2 = FAUSTFLOAT(44.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec11[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec8[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec9[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec5[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec0[l7] = 0.0f;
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
	virtual Fs_swede* clone() {
		return new Fs_swede();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Dist", &fHslider2, FAUSTFLOAT(44.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Low", &fHslider1, FAUSTFLOAT(12.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("High", &fHslider0, FAUSTFLOAT(14.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.032f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 0.6f * fSlow0;
		int iSlow2 = fSlow1 > 0.0f;
		float fSlow3 = fConst3 * std::pow(1e+01f, 0.05f * std::fabs(fSlow1));
		float fSlow4 = ((iSlow2) ? fConst3 : fSlow3);
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * (fConst4 + fSlow4) + 1.0f));
		float fSlow6 = std::max<float>(std::fabs(fSlow4), 1.0f);
		int iSlow7 = fSlow0 > 0.0f;
		float fSlow8 = fConst6 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0));
		float fSlow9 = ((iSlow7) ? fConst6 : fSlow8);
		float fSlow10 = std::min<float>(3.4028235e+38f, 1.0f / (fConst7 * (fConst7 + fSlow9) + 1.0f));
		float fSlow11 = std::max<float>(std::fabs(fSlow9), 1.0f);
		float fSlow12 = float(fHslider1);
		int iSlow13 = fSlow12 > 0.0f;
		float fSlow14 = fConst9 * std::pow(1e+01f, 0.05f * std::fabs(fSlow12));
		float fSlow15 = ((iSlow13) ? fConst9 : fSlow14);
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / (fConst10 * (fConst10 + fSlow15) + 1.0f));
		float fSlow17 = std::max<float>(std::fabs(fSlow15), 1.0f);
		float fSlow18 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow19 = ((iSlow13) ? fSlow14 : fConst9);
		float fSlow20 = ((iSlow7) ? fSlow8 : fConst6);
		float fSlow21 = ((iSlow2) ? fSlow3 : fConst3);
		float fSlow22 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -16.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec11[1];
			fRec11[0] = fRec11[1] + fConst13 * fTemp0;
			float fRec12 = fConst12 * fTemp0;
			float fTemp1 = fSlow18 * fRec12;
			float fTemp2 = 1.0001234f * float((fTemp1 > 0.0f) - (fTemp1 < 0.0f)) * (1.0f - std::exp(-(9.0f * std::fabs(fTemp1)))) - (fSlow15 * fRec8[1] + (fConst10 * fSlow17 * fRec8[1] + fRec9[1]) / fSlow17) / fSlow17;
			float fTemp3 = fRec8[1] + fConst10 * fSlow17 * fTemp2 * fSlow16;
			fRec8[0] = 2.0f * fTemp3 - fRec8[1];
			float fTemp4 = fRec9[1] + fConst10 * fSlow17 * fTemp3;
			fRec9[0] = 2.0f * fTemp4 - fRec9[1];
			float fRec10 = fTemp2 * fSlow16 + (fTemp3 * fSlow19 + fTemp4 / fSlow17) / fSlow17;
			float fTemp5 = fRec10 - (fSlow9 * fRec5[1] + (fConst7 * fSlow11 * fRec5[1] + fRec6[1]) / fSlow11) / fSlow11;
			float fTemp6 = fRec5[1] + fConst7 * fSlow11 * fTemp5 * fSlow10;
			fRec5[0] = 2.0f * fTemp6 - fRec5[1];
			float fTemp7 = fRec6[1] + fConst7 * fSlow11 * fTemp6;
			fRec6[0] = 2.0f * fTemp7 - fRec6[1];
			float fRec7 = fTemp5 * fSlow10 + (fTemp6 * fSlow20 + fTemp7 / fSlow11) / fSlow11;
			float fTemp8 = fRec7 - (fSlow4 * fRec2[1] + (fConst4 * fSlow6 * fRec2[1] + fRec3[1]) / fSlow6) / fSlow6;
			float fTemp9 = fRec2[1] + fConst4 * fSlow6 * fTemp8 * fSlow5;
			fRec2[0] = 2.0f * fTemp9 - fRec2[1];
			float fTemp10 = fRec3[1] + fConst4 * fSlow6 * fTemp9;
			fRec3[0] = 2.0f * fTemp10 - fRec3[1];
			float fRec4 = fTemp8 * fSlow5 + (fTemp9 * fSlow21 + fTemp10 / fSlow6) / fSlow6;
			float fTemp11 = fRec4 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst16 * fTemp11;
			float fRec1 = fRec0[1] + fConst15 * fTemp11;
			float fTemp12 = fSlow22 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp12);
			output1[i0] = FAUSTFLOAT(fTemp12);
			fRec11[1] = fRec11[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_swede()    { return new Fs_swede(); }

/* link with : "" */
class Fs_doom : public dsp {
 private:
	float fConst0;
	int fSampleRate;
	float fConst2;
	float fRec2[2];
	float fConst3;
	float fConst5;
	float fConst6;
	float fRec3[2];
	int IOTA0;
	float fRec4[131072];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst7;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_doom() {}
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
		float fConst1 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst2 = float(int(0.06f * fConst1));
		fConst3 = 1.0f / float(int(0.03f * fConst1));
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(15707.963f / fConst1, 1.5676547f)));
		fConst5 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst6 = 2.0f * fConst5;
		fConst7 = 3.1415927f / fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(32.0f);
		fHslider2 = FAUSTFLOAT(1.9e+03f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec2[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec3[l1] = 0.0f;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 131072; l2 = l2 + 1) {
			fRec4[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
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
	virtual Fs_doom* clone() {
		return new Fs_doom();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Sub", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0012f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider1, FAUSTFLOAT(32.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(54.0f), FAUSTFLOAT(0.054f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(1.9e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(7e+03f), FAUSTFLOAT(6.7f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst7 * float(fHslider2), 1.5676547f)));
		float fSlow3 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 + 1.0f));
		float fSlow4 = 2.0f * fSlow3;
		float fSlow5 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -8.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec2[0] = std::fmod(fConst2 + fRec2[1] + 0.5f, fConst2);
			float fTemp0 = std::min<float>(fConst3 * fRec2[0], 1.0f);
			float fTemp1 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec3[1];
			fRec3[0] = fRec3[1] + fConst6 * fTemp1;
			fRec4[IOTA0 & 131071] = fRec3[1] + fConst5 * fTemp1;
			float fTemp2 = std::max<float>(0.0f, fConst2 + fRec2[0]);
			int iTemp3 = int(std::min<float>(65537.0f, fTemp2));
			float fTemp4 = std::floor(fTemp2);
			float fTemp5 = std::max<float>(0.0f, fRec2[0]);
			int iTemp6 = int(std::min<float>(65537.0f, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			float fTemp8 = 2.0f * (tanhf(fSlow1 * (fRec4[IOTA0 & 131071] + fSlow0 * ((fRec4[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6))) & 131071] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fRec4[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6 + 1))) & 131071]) * fTemp0 + (fRec4[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3))) & 131071] * (fTemp4 + (1.0f - fTemp2)) + (fTemp2 - fTemp4) * fRec4[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3 + 1))) & 131071]) * (1.0f - fTemp0))) + 0.1f) - fConst0);
			float fTemp9 = 1.0523957f * float((fTemp8 > 0.0f) - (fTemp8 < 0.0f)) * (1.0f - std::exp(-(3.0f * std::fabs(fTemp8)))) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow4 * fTemp9;
			float fRec1 = fRec0[1] + fSlow3 * fTemp9;
			float fTemp10 = fSlow5 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp10);
			output1[i0] = FAUSTFLOAT(fTemp10);
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_doom()    { return new Fs_doom(); }

/* link with : "" */
static float Fs_plexibox_faustpower2_f(float value) {
	return value * value;
}
static float Fs_plexibox_faustpower3_f(float value) {
	return value * value * value;
}
class Fs_plexibox : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst7;
	float fConst8;
	float fRec15[2];
	FAUSTFLOAT fHslider2;
	float fConst10;
	float fConst11;
	float fRec13[2];
	float fConst13;
	float fConst14;
	float fRec11[2];
	float fConst16;
	float fConst17;
	float fRec9[2];
	float fConst19;
	float fConst20;
	float fRec7[2];
	FAUSTFLOAT fHslider3;
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fConst21;
	float fConst22;
	float fRec0[2];
	float fConst23;
	float fRec1[2];
	FAUSTFLOAT fHslider4;
 public:
	Fs_plexibox() {}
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
		fConst2 = fConst1 + 1.4142135f;
		fConst3 = 0.5f / fConst0;
		fConst4 = tanhf(-0.15f);
		fConst5 = tanhf(0.2f);
		float fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(439.82297f / fConst0, 1.5676547f)));
		fConst7 = std::min<float>(3.4028235e+38f, 1.0f / (fConst6 + 1.0f));
		fConst8 = 2.0f * fConst6 * fConst7;
		float fConst9 = std::tan(std::max<float>(0.0f, std::min<float>(188.49556f / fConst0, 1.5676547f)));
		fConst10 = std::min<float>(3.4028235e+38f, 1.0f / (fConst9 + 1.0f));
		fConst11 = 2.0f * fConst9 * fConst10;
		float fConst12 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst13 = fConst12 * std::min<float>(3.4028235e+38f, 1.0f / (fConst12 + 1.0f));
		fConst14 = 2.0f * fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(251.32741f / fConst0, 1.5676547f)));
		fConst16 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 + 1.0f));
		fConst17 = 2.0f * fConst15 * fConst16;
		float fConst18 = std::tan(std::max<float>(0.0f, std::min<float>(25132.742f / fConst0, 1.5676547f)));
		fConst19 = fConst18 * std::min<float>(3.4028235e+38f, 1.0f / (fConst18 + 1.0f));
		fConst20 = 2.0f * fConst19;
		fConst21 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst22 = 2.0f * fConst21;
		fConst23 = 2.0f * fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.7f);
		fHslider2 = FAUSTFLOAT(2e+01f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec15[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec13[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec11[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec9[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec7[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec0[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec1[l9] = 0.0f;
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
	virtual Fs_plexibox* clone() {
		return new Fs_plexibox();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(44.0f), FAUSTFLOAT(0.044f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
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
		float fSlow9 = fConst3 * fSlow8;
		float fSlow10 = fConst3 * fSlow7;
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.02227f * fSlow0;
		float fSlow13 = 0.00055f * fSlow2;
		float fSlow14 = float(fHslider3);
		float fSlow15 = 6.75e-05f * fSlow14 + fSlow13 + fSlow12 + 0.00055675f;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow17 = fSlow7 * fSlow4 * fSlow5;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = 9.801e-08f * fSlow14 + fSlow2 * (3.433375e-07f - fSlow6) + fSlow0 * (1.22485e-05f * fSlow2 + 1.87704e-06f) + 4.6926e-08f;
		float fSlow20 = fSlow2 * (fSlow3 + 2.3114025e-11f) + fSlow14 * (fSlow1 + 2.695275e-11f * (1.0f - fSlow2)) + fConst3 * fSlow7 * fSlow16 * (fSlow19 + fConst3 * fSlow18 * fSlow15);
		float fSlow21 = fSlow13 + fSlow12 + 0.00207625f;
		float fSlow22 = Fs_plexibox_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst3 * fSlow8 * (fConst3 * fSlow17 * fSlow22 * (fSlow21 + fConst3 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst3 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst3 * fSlow7 * Fs_plexibox_faustpower2_f(fSlow4) * fSlow5 * Fs_plexibox_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = std::pow(1e+01f, 0.05f * (float(fHslider4) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec15[1];
			fRec15[0] = fRec15[1] + fConst8 * fTemp0;
			float fRec16 = fConst7 * fTemp0;
			float fTemp1 = tanhf(fSlow11 * fRec16 + 0.2f) - fRec13[1] - fConst5;
			fRec13[0] = fRec13[1] + fConst11 * fTemp1;
			float fRec14 = fConst10 * fTemp1;
			float fTemp2 = fRec14 - fRec11[1];
			fRec11[0] = fRec11[1] + fConst14 * fTemp2;
			float fRec12 = fRec11[1] + fConst13 * fTemp2;
			float fTemp3 = tanhf(3.0f * fRec12 + -0.15f) - fRec9[1] - fConst4;
			fRec9[0] = fRec9[1] + fConst17 * fTemp3;
			float fRec10 = fConst16 * fTemp3;
			float fTemp4 = fRec10 - fRec7[1];
			fRec7[0] = fRec7[1] + fConst20 * fTemp4;
			float fRec8 = fRec7[1] + fConst19 * fTemp4;
			float fTemp5 = fRec3[1] + fSlow5 * (fSlow20 * fRec8 + fSlow10 * (fRec4[1] + fSlow9 * fRec5[1]));
			float fTemp6 = fSlow23 * fTemp5;
			float fTemp7 = fSlow9 * (fRec5[1] + fSlow27 * (fSlow15 * fRec8 - fSlow26 * fTemp5 - fSlow25 * fTemp5));
			fRec3[0] = 2.0f * (fRec3[1] + fSlow9 * (fTemp7 + fSlow24 * fRec8 + fRec4[1] - fTemp6)) - fRec3[1];
			fRec4[0] = 2.0f * (fRec4[1] + fTemp7) - fRec4[1];
			fRec5[0] = 2.0f * (fRec5[1] - fSlow28 * fTemp5) - fRec5[1];
			float fRec6 = fTemp6;
			float fTemp8 = 4.0f * fRec6;
			float fTemp9 = 1.2872169f * float((fTemp8 > 0.0f) - (fTemp8 < 0.0f)) * (1.0f - std::exp(-(1.5f * std::fabs(fTemp8))));
			float fTemp10 = fTemp9 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst22 * fTemp10;
			float fTemp11 = fRec0[1] + fConst21 * fTemp10;
			fRec1[0] = fRec1[1] + fConst23 * fTemp11;
			float fRec2 = fRec1[1] + fConst1 * fTemp11;
			float fTemp12 = fSlow29 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp12);
			output1[i0] = FAUSTFLOAT(fTemp12);
			fRec15[1] = fRec15[0];
			fRec13[1] = fRec13[0];
			fRec11[1] = fRec11[0];
			fRec9[1] = fRec9[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFs_plexibox()    { return new Fs_plexibox(); }

/* link with : "" */
class Fs_tweedbox : public dsp {
 private:
	int fSampleRate;
	float fConst3;
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst9;
	FAUSTFLOAT fHslider0;
	float fConst11;
	float fConst12;
	float fRec9[2];
	float fConst14;
	float fConst15;
	float fRec7[2];
	float fConst16;
	float fConst17;
	float fRec6[2];
	FAUSTFLOAT fHslider1;
	float fVec0[2];
	float fConst18;
	float fRec5[2];
	float fConst19;
	float fConst20;
	float fRec2[2];
	float fRec3[2];
	float fConst21;
	FAUSTFLOAT fHslider2;
	float fConst22;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_tweedbox() {}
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
		float fConst1 = std::max<float>(0.001f, std::min<float>(5e+02f, 0.499f * fConst0)) / fConst0;
		float fConst2 = fConst0 * std::sin(6.2831855f * fConst1);
		fConst3 = 3141.5928f / fConst2;
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst1, 1.5676547f)));
		float fConst5 = std::max<float>(std::fabs(fConst3), 1.0f);
		fConst6 = fConst5 * fConst4;
		fConst7 = 1.0f / fConst5;
		fConst8 = tanhf(0.2f);
		fConst9 = tanhf(0.35f);
		float fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(141.37167f / fConst0, 1.5676547f)));
		fConst11 = std::min<float>(3.4028235e+38f, 1.0f / (fConst10 + 1.0f));
		fConst12 = 2.0f * fConst10 * fConst11;
		float fConst13 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst14 = fConst13 * std::min<float>(3.4028235e+38f, 1.0f / (fConst13 + 1.0f));
		fConst15 = 2.0f * fConst14;
		fConst16 = std::exp(-(7.142857f / fConst0));
		fConst17 = std::exp(-(2.5e+02f / fConst0));
		fConst18 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst19 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * (fConst3 + fConst4) + 1.0f));
		fConst20 = fConst6 * fConst19;
		fConst21 = 4437.6177f / fConst2;
		fConst22 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(18.0f);
		fHslider1 = FAUSTFLOAT(2.0f);
		fHslider2 = FAUSTFLOAT(3.5e+03f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec9[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec7[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec6[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec0[l7] = 0.0f;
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
	virtual Fs_tweedbox* clone() {
		return new Fs_tweedbox();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider0, FAUSTFLOAT(18.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(42.0f), FAUSTFLOAT(0.042f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Sag", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(3.5e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.3f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst22 * float(fHslider2), 1.5676547f)));
		float fSlow3 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 + 1.0f));
		float fSlow4 = 2.0f * fSlow3;
		float fSlow5 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow0 * (float(input0[i0]) + float(input1[i0])) + 0.35f) - fRec9[1] - fConst9;
			fRec9[0] = fRec9[1] + fConst12 * fTemp0;
			float fRec10 = fConst11 * fTemp0;
			float fTemp1 = fRec10 - fRec7[1];
			fRec7[0] = fRec7[1] + fConst15 * fTemp1;
			float fRec8 = fRec7[1] + fConst14 * fTemp1;
			float fTemp2 = std::fabs(fRec8);
			float fTemp3 = ((fTemp2 > fRec6[1]) ? fConst17 : fConst16);
			fRec6[0] = fTemp2 * (1.0f - fTemp3) + fRec6[1] * fTemp3;
			float fTemp4 = tanhf(2.4f * (fRec8 / (fSlow1 * fRec6[0] + 1.0f)) + 0.2f);
			fVec0[0] = fTemp4 - fConst8;
			fRec5[0] = fConst18 * fRec5[1] + fTemp4 - fVec0[1] - fConst8;
			float fTemp5 = fRec5[0] - fConst7 * (fConst7 * (fConst6 * fRec2[1] + fRec3[1]) + fConst3 * fRec2[1]);
			float fTemp6 = fRec2[1] + fConst20 * fTemp5;
			fRec2[0] = 2.0f * fTemp6 - fRec2[1];
			float fTemp7 = fRec3[1] + fConst6 * fTemp6;
			fRec3[0] = 2.0f * fTemp7 - fRec3[1];
			float fRec4 = fConst19 * fTemp5 + fConst7 * (fConst7 * fTemp7 + fConst21 * fTemp6);
			float fTemp8 = fRec4 - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow4 * fTemp8;
			float fRec1 = fRec0[1] + fSlow3 * fTemp8;
			float fTemp9 = fSlow5 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp9);
			output1[i0] = FAUSTFLOAT(fTemp9);
			fRec9[1] = fRec9[0];
			fRec7[1] = fRec7[0];
			fRec6[1] = fRec6[0];
			fVec0[1] = fVec0[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_tweedbox()    { return new Fs_tweedbox(); }

/* link with : "" */
class Fs_foxy : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst4;
	float fConst5;
	float fConst6;
	float fRec6[2];
	FAUSTFLOAT fHslider1;
	float fRec8[2];
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fConst7;
	float fRec5[2];
	float fConst9;
	float fConst10;
	float fConst11;
	float fRec3[2];
	float fRec10[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_foxy() {}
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
		fConst2 = tanhf(0.3f);
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(4712.389f / fConst0, 1.5676547f)));
		fConst4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = fConst3 * fConst4;
		fConst6 = 2.0f * fConst5;
		fConst7 = std::pow(0.995f, 4.41e+04f / fConst0);
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(565.4867f / fConst0, 1.5676547f)));
		fConst9 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 + 1.0f));
		fConst10 = fConst8 * fConst9;
		fConst11 = 2.0f * fConst10;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(7.5e+03f);
		fHslider1 = FAUSTFLOAT(8.0f);
		fHslider2 = FAUSTFLOAT(14.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec6[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec8[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec5[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec10[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec1[l7] = 0.0f;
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
	virtual Fs_foxy* clone() {
		return new Fs_foxy();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Cut", &fHslider1, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.018f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.04f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Ceiling", &fHslider0, FAUSTFLOAT(7.5e+03f), FAUSTFLOAT(2.5e+03f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(11.5f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow3 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow4 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow5 = 2.0f * fSlow4;
		float fSlow6 = 2.0f * fSlow0;
		float fSlow7 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -5.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = fTemp0 - fRec6[1];
			fRec6[0] = fRec6[1] + fConst6 * fTemp1;
			float fRec7 = fConst4 * fTemp1;
			float fTemp2 = fTemp0 - fRec8[1];
			fRec8[0] = fRec8[1] + fConst6 * fTemp2;
			float fRec9 = fRec8[1] + fConst5 * fTemp2;
			float fTemp3 = tanhf(fSlow3 * (fRec9 + fSlow2 * fRec7) + 0.3f);
			fVec0[0] = fTemp3 - fConst2;
			fRec5[0] = fConst7 * fRec5[1] + fTemp3 - fVec0[1] - fConst2;
			float fTemp4 = 1.6f * fRec5[0];
			float fTemp5 = 1.4310127f * float((fTemp4 > 0.0f) - (fTemp4 < 0.0f)) * (1.0f - std::exp(-(1.2f * std::fabs(fTemp4))));
			float fTemp6 = fTemp5 - fRec3[1];
			fRec3[0] = fRec3[1] + fConst11 * fTemp6;
			float fRec4 = fRec3[1] + fConst10 * fTemp6;
			float fTemp7 = fTemp5 - fRec10[1];
			fRec10[0] = fRec10[1] + fConst11 * fTemp7;
			float fRec11 = fConst9 * fTemp7;
			float fTemp8 = fRec11 + 0.70794576f * fRec4;
			float fTemp9 = fTemp8 - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow5 * fTemp9;
			float fTemp10 = fRec0[1] + fSlow4 * fTemp9;
			fRec1[0] = fRec1[1] + fSlow6 * fTemp10;
			float fRec2 = fRec1[1] + fSlow0 * fTemp10;
			float fTemp11 = fSlow7 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp11);
			output1[i0] = FAUSTFLOAT(fTemp11);
			fRec6[1] = fRec6[0];
			fRec8[1] = fRec8[0];
			fVec0[1] = fVec0[0];
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			fRec10[1] = fRec10[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFs_foxy()    { return new Fs_foxy(); }

class Fs_transp : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fConst4;
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	float fRec4[2];
	float fConst6;
	float fConst7;
	float fConst8;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	float fRec6[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_transp() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = fConst1 * fConst2;
		fConst4 = 2.0f * fConst3;
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(7853.9814f / fConst0, 1.5676547f)));
		fConst6 = std::min<float>(3.4028235e+38f, 1.0f / (fConst5 + 1.0f));
		fConst7 = fConst5 * fConst6;
		fConst8 = 2.0f * fConst7;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(14.0f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec2[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec4[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec6[l3] = 0.0f;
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
	virtual Fs_transp* clone() {
		return new Fs_transp();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider0, FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(36.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Bass", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Treble", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow2 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow3 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -1.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = fSlow0 * fTemp0;
			float fTemp2 = 0.25f * fTemp0 + 0.949186f * float((fTemp1 > 0.0f) - (fTemp1 < 0.0f)) * (1.0f - std::exp(-(std::fabs(fTemp1))));
			float fTemp3 = fTemp2 - fRec2[1];
			fRec2[0] = fRec2[1] + fConst4 * fTemp3;
			float fRec3 = fRec2[1] + fConst3 * fTemp3;
			float fTemp4 = fTemp2 - fRec4[1];
			fRec4[0] = fRec4[1] + fConst4 * fTemp4;
			float fRec5 = fConst2 * fTemp4;
			float fTemp5 = fRec5 + fSlow1 * fRec3;
			float fTemp6 = fTemp5 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst8 * fTemp6;
			float fRec1 = fConst6 * fTemp6;
			float fTemp7 = fTemp5 - fRec6[1];
			fRec6[0] = fRec6[1] + fConst8 * fTemp7;
			float fRec7 = fRec6[1] + fConst7 * fTemp7;
			float fTemp8 = fSlow3 * (fRec7 + fSlow2 * fRec1);
			output0[i0] = FAUSTFLOAT(fTemp8);
			output1[i0] = FAUSTFLOAT(fTemp8);
			fRec2[1] = fRec2[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFs_transp()    { return new Fs_transp(); }
