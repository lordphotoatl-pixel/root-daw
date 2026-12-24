// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Fr_abyss : public dsp {
 private:
	int IOTA0;
	int fSampleRate;
	float fConst1;
	float fRec16[2];
	float fConst2;
	float fConst4;
	float fConst5;
	float fRec14[2];
	FAUSTFLOAT fHslider0;
	float fVec0[512];
	int iConst8;
	float fConst10;
	int iConst11;
	float fConst12;
	float fRec12[2];
	float fVec1[8192];
	int iConst15;
	float fConst17;
	int iConst18;
	float fConst19;
	FAUSTFLOAT fHslider1;
	float fConst20;
	float fRec10[2];
	FAUSTFLOAT fHslider2;
	float fRec21[2];
	float fVec2[1024];
	int iConst23;
	float fConst25;
	int iConst26;
	float fConst27;
	float fRec19[2];
	float fVec3[16384];
	int iConst30;
	float fConst32;
	int iConst33;
	float fConst34;
	float fRec17[2];
	float fVec4[1024];
	int iConst37;
	float fConst39;
	int iConst40;
	float fConst41;
	float fRec25[2];
	float fVec5[16384];
	int iConst44;
	float fConst46;
	int iConst47;
	float fConst48;
	float fRec23[2];
	float fVec6[256];
	int iConst51;
	float fConst53;
	int iConst54;
	float fConst55;
	float fRec29[2];
	float fVec7[8192];
	int iConst58;
	float fConst60;
	int iConst61;
	float fConst62;
	float fRec27[2];
	float fVec8[2048];
	int iConst65;
	float fConst67;
	int iConst68;
	float fConst69;
	float fRec33[2];
	float fVec9[32768];
	int iConst72;
	float fConst74;
	int iConst75;
	float fConst76;
	float fRec31[2];
	float fVec10[2048];
	int iConst79;
	float fConst81;
	int iConst82;
	float fConst83;
	float fRec37[2];
	float fVec11[16384];
	int iConst86;
	float fConst88;
	int iConst89;
	float fConst90;
	float fRec35[2];
	float fVec12[1024];
	int iConst93;
	float fConst95;
	int iConst96;
	float fConst97;
	float fRec41[2];
	float fVec13[16384];
	int iConst100;
	float fConst102;
	int iConst103;
	float fConst104;
	float fRec39[2];
	float fVec14[2048];
	int iConst107;
	float fConst109;
	int iConst110;
	float fConst111;
	float fRec45[2];
	float fVec15[32768];
	int iConst114;
	float fConst116;
	int iConst117;
	float fConst118;
	float fRec43[2];
	float fRec2[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fRec0[131072];
	float fRec1[131072];
	FAUSTFLOAT fHslider3;
 public:
	Fr_abyss() {}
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
		fConst1 = float(int(0.06f * fConst0));
		fConst2 = 1.0f / float(int(0.03f * fConst0));
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(125.663704f / fConst0, 1.5676547f)));
		fConst4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = 2.0f * fConst3 * fConst4;
		float fConst6 = std::max<float>(0.0f, 0.001875f * fConst0 + -1.0f);
		int iConst7 = int(std::min<float>(4097.0f, fConst6));
		iConst8 = std::min<int>(4097, std::max<int>(0, iConst7 + 1));
		float fConst9 = std::floor(fConst6);
		fConst10 = fConst6 - fConst9;
		iConst11 = std::min<int>(4097, std::max<int>(0, iConst7));
		fConst12 = fConst9 + (1.0f - fConst6);
		float fConst13 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.040970363f * fConst0));
		int iConst14 = int(std::min<float>(65537.0f, fConst13));
		iConst15 = std::min<int>(65537, std::max<int>(0, iConst14 + 1));
		float fConst16 = std::floor(fConst13);
		fConst17 = fConst13 - fConst16;
		iConst18 = std::min<int>(65537, std::max<int>(0, iConst14));
		fConst19 = fConst16 + (1.0f - fConst13);
		fConst20 = 3.1415927f / fConst0;
		float fConst21 = std::max<float>(0.0f, 0.0029791666f * fConst0 + -1.0f);
		int iConst22 = int(std::min<float>(4097.0f, fConst21));
		iConst23 = std::min<int>(4097, std::max<int>(0, iConst22 + 1));
		float fConst24 = std::floor(fConst21);
		fConst25 = fConst21 - fConst24;
		iConst26 = std::min<int>(4097, std::max<int>(0, iConst22));
		fConst27 = fConst24 + (1.0f - fConst21);
		float fConst28 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.047395986f * fConst0));
		int iConst29 = int(std::min<float>(65537.0f, fConst28));
		iConst30 = std::min<int>(65537, std::max<int>(0, iConst29 + 1));
		float fConst31 = std::floor(fConst28);
		fConst32 = fConst28 - fConst31;
		iConst33 = std::min<int>(65537, std::max<int>(0, iConst29));
		fConst34 = fConst31 + (1.0f - fConst28);
		float fConst35 = std::max<float>(0.0f, 0.0051875f * fConst0 + -1.0f);
		int iConst36 = int(std::min<float>(4097.0f, fConst35));
		iConst37 = std::min<int>(4097, std::max<int>(0, iConst36 + 1));
		float fConst38 = std::floor(fConst35);
		fConst39 = fConst35 - fConst38;
		iConst40 = std::min<int>(4097, std::max<int>(0, iConst36));
		fConst41 = fConst38 + (1.0f - fConst35);
		float fConst42 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.06533649f * fConst0));
		int iConst43 = int(std::min<float>(65537.0f, fConst42));
		iConst44 = std::min<int>(65537, std::max<int>(0, iConst43 + 1));
		float fConst45 = std::floor(fConst42);
		fConst46 = fConst42 - fConst45;
		iConst47 = std::min<int>(65537, std::max<int>(0, iConst43));
		fConst48 = fConst45 + (1.0f - fConst42);
		float fConst49 = std::max<float>(0.0f, 0.00077083334f * fConst0 + -1.0f);
		int iConst50 = int(std::min<float>(4097.0f, fConst49));
		iConst51 = std::min<int>(4097, std::max<int>(0, iConst50 + 1));
		float fConst52 = std::floor(fConst49);
		fConst53 = fConst49 - fConst52;
		iConst54 = std::min<int>(4097, std::max<int>(0, iConst50));
		fConst55 = fConst52 + (1.0f - fConst49);
		float fConst56 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.03438f * fConst0));
		int iConst57 = int(std::min<float>(65537.0f, fConst56));
		iConst58 = std::min<int>(65537, std::max<int>(0, iConst57 + 1));
		float fConst59 = std::floor(fConst56);
		fConst60 = fConst56 - fConst59;
		iConst61 = std::min<int>(65537, std::max<int>(0, iConst57));
		fConst62 = fConst59 + (1.0f - fConst56);
		float fConst63 = std::max<float>(0.0f, 0.0073958333f * fConst0 + -1.0f);
		int iConst64 = int(std::min<float>(4097.0f, fConst63));
		iConst65 = std::min<int>(4097, std::max<int>(0, iConst64 + 1));
		float fConst66 = std::floor(fConst63);
		fConst67 = fConst63 - fConst66;
		iConst68 = std::min<int>(4097, std::max<int>(0, iConst64));
		fConst69 = fConst66 + (1.0f - fConst63);
		float fConst70 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.090063505f * fConst0));
		int iConst71 = int(std::min<float>(65537.0f, fConst70));
		iConst72 = std::min<int>(65537, std::max<int>(0, iConst71 + 1));
		float fConst73 = std::floor(fConst70);
		fConst74 = fConst70 - fConst73;
		iConst75 = std::min<int>(65537, std::max<int>(0, iConst71));
		fConst76 = fConst73 + (1.0f - fConst70);
		float fConst77 = std::max<float>(0.0f, 0.0062916665f * fConst0 + -1.0f);
		int iConst78 = int(std::min<float>(4097.0f, fConst77));
		iConst79 = std::min<int>(4097, std::max<int>(0, iConst78 + 1));
		float fConst80 = std::floor(fConst77);
		fConst81 = fConst77 - fConst80;
		iConst82 = std::min<int>(4097, std::max<int>(0, iConst78));
		fConst83 = fConst80 + (1.0f - fConst77);
		float fConst84 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.07557988f * fConst0));
		int iConst85 = int(std::min<float>(65537.0f, fConst84));
		iConst86 = std::min<int>(65537, std::max<int>(0, iConst85 + 1));
		float fConst87 = std::floor(fConst84);
		fConst88 = fConst84 - fConst87;
		iConst89 = std::min<int>(65537, std::max<int>(0, iConst85));
		fConst90 = fConst87 + (1.0f - fConst84);
		float fConst91 = std::max<float>(0.0f, 0.0040833335f * fConst0 + -1.0f);
		int iConst92 = int(std::min<float>(4097.0f, fConst91));
		iConst93 = std::min<int>(4097, std::max<int>(0, iConst92 + 1));
		float fConst94 = std::floor(fConst91);
		fConst95 = fConst91 - fConst94;
		iConst96 = std::min<int>(4097, std::max<int>(0, iConst92));
		fConst97 = fConst94 + (1.0f - fConst91);
		float fConst98 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.05647418f * fConst0));
		int iConst99 = int(std::min<float>(65537.0f, fConst98));
		iConst100 = std::min<int>(65537, std::max<int>(0, iConst99 + 1));
		float fConst101 = std::floor(fConst98);
		fConst102 = fConst98 - fConst101;
		iConst103 = std::min<int>(65537, std::max<int>(0, iConst99));
		fConst104 = fConst101 + (1.0f - fConst98);
		float fConst105 = std::max<float>(0.0f, 0.0085f * fConst0 + -1.0f);
		int iConst106 = int(std::min<float>(4097.0f, fConst105));
		iConst107 = std::min<int>(4097, std::max<int>(0, iConst106 + 1));
		float fConst108 = std::floor(fConst105);
		fConst109 = fConst105 - fConst108;
		iConst110 = std::min<int>(4097, std::max<int>(0, iConst106));
		fConst111 = fConst108 + (1.0f - fConst105);
		float fConst112 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.10419183f * fConst0));
		int iConst113 = int(std::min<float>(65537.0f, fConst112));
		iConst114 = std::min<int>(65537, std::max<int>(0, iConst113 + 1));
		float fConst115 = std::floor(fConst112);
		fConst116 = fConst112 - fConst115;
		iConst117 = std::min<int>(65537, std::max<int>(0, iConst113));
		fConst118 = fConst115 + (1.0f - fConst112);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(3.5e+03f);
		fHslider2 = FAUSTFLOAT(4.0f);
		fHslider3 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec16[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec14[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 512; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec12[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 8192; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec10[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec21[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 1024; l7 = l7 + 1) {
			fVec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec19[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 16384; l9 = l9 + 1) {
			fVec3[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec17[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 1024; l11 = l11 + 1) {
			fVec4[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec25[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 16384; l13 = l13 + 1) {
			fVec5[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec23[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 256; l15 = l15 + 1) {
			fVec6[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec29[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 8192; l17 = l17 + 1) {
			fVec7[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec27[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2048; l19 = l19 + 1) {
			fVec8[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec33[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 32768; l21 = l21 + 1) {
			fVec9[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec31[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2048; l23 = l23 + 1) {
			fVec10[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec37[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 16384; l25 = l25 + 1) {
			fVec11[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec35[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 1024; l27 = l27 + 1) {
			fVec12[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec41[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 16384; l29 = l29 + 1) {
			fVec13[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec39[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2048; l31 = l31 + 1) {
			fVec14[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec45[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 32768; l33 = l33 + 1) {
			fVec15[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec43[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec2[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec3[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec4[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec5[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec6[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec7[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec8[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec9[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 131072; l43 = l43 + 1) {
			fRec0[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 131072; l44 = l44 + 1) {
			fRec1[l44] = 0.0f;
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
	virtual Fr_abyss* clone() {
		return new Fr_abyss();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider2, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.0145f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Damping", &fHslider1, FAUSTFLOAT(3.5e+03f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.2f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Sink", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0006f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst20 * float(fHslider1), 1.5676547f)));
		float fSlow2 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = float(fHslider2);
		float fSlow5 = std::pow(0.001f, 0.040970363f / fSlow4);
		float fSlow6 = std::pow(0.001f, 0.047395986f / fSlow4);
		float fSlow7 = std::pow(0.001f, 0.06533649f / fSlow4);
		float fSlow8 = std::pow(0.001f, 0.03438f / fSlow4);
		float fSlow9 = std::pow(0.001f, 0.090063505f / fSlow4);
		float fSlow10 = std::pow(0.001f, 0.07557988f / fSlow4);
		float fSlow11 = std::pow(0.001f, 0.05647418f / fSlow4);
		float fSlow12 = std::pow(0.001f, 0.10419183f / fSlow4);
		float fSlow13 = float(fHslider3);
		float fSlow14 = 1.0f - fSlow13;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec16[0] = std::fmod(fConst1 + fRec16[1] + 0.5f, fConst1);
			float fTemp0 = std::max<float>(0.0f, fConst1 + fRec16[0]);
			int iTemp1 = int(std::min<float>(65537.0f, fTemp0));
			int iTemp2 = std::min<int>(65537, std::max<int>(0, iTemp1 + 1)) + 1;
			float fTemp3 = std::floor(fTemp0);
			float fTemp4 = fTemp0 - fTemp3;
			int iTemp5 = std::min<int>(65537, std::max<int>(0, iTemp1)) + 1;
			float fTemp6 = fTemp3 + (1.0f - fTemp0);
			float fTemp7 = std::min<float>(fConst2 * fRec16[0], 1.0f);
			float fTemp8 = 1.0f - fTemp7;
			float fTemp9 = std::max<float>(0.0f, fRec16[0]);
			int iTemp10 = int(std::min<float>(65537.0f, fTemp9));
			int iTemp11 = std::min<int>(65537, std::max<int>(0, iTemp10 + 1)) + 1;
			float fTemp12 = std::floor(fTemp9);
			float fTemp13 = fTemp9 - fTemp12;
			int iTemp14 = std::min<int>(65537, std::max<int>(0, iTemp10)) + 1;
			float fTemp15 = fTemp12 + (1.0f - fTemp9);
			float fTemp16 = fTemp7 * (fTemp15 * fRec1[(IOTA0 - iTemp14) & 131071] + fTemp13 * fRec1[(IOTA0 - iTemp11) & 131071]) + fTemp8 * (fTemp6 * fRec1[(IOTA0 - iTemp5) & 131071] + fTemp4 * fRec1[(IOTA0 - iTemp2) & 131071]) - fRec14[1];
			fRec14[0] = fRec14[1] + fConst5 * fTemp16;
			float fRec15 = fConst4 * fTemp16;
			float fTemp17 = float(input1[i0]);
			float fTemp18 = fTemp17 + fSlow0 * fRec15;
			float fTemp19 = fTemp18 - 0.6f * fRec12[1];
			fVec0[IOTA0 & 511] = fTemp19;
			fRec12[0] = fConst12 * fVec0[(IOTA0 - iConst11) & 511] + fConst10 * fVec0[(IOTA0 - iConst8) & 511];
			float fRec13 = 0.6f * fTemp19;
			float fTemp20 = fRec12[1] + fRec13 + fRec3[1];
			fVec1[IOTA0 & 8191] = fTemp20;
			float fTemp21 = fConst19 * fVec1[(IOTA0 - iConst18) & 8191] + fConst17 * fVec1[(IOTA0 - iConst15) & 8191] - fRec10[1];
			fRec10[0] = fRec10[1] + fSlow3 * fTemp21;
			float fRec11 = fRec10[1] + fSlow2 * fTemp21;
			float fTemp22 = fSlow5 * fRec11;
			float fTemp23 = (fRec0[(IOTA0 - iTemp14) & 131071] * fTemp15 + fTemp13 * fRec0[(IOTA0 - iTemp11) & 131071]) * fTemp7 + (fRec0[(IOTA0 - iTemp5) & 131071] * fTemp6 + fTemp4 * fRec0[(IOTA0 - iTemp2) & 131071]) * fTemp8 - fRec21[1];
			fRec21[0] = fRec21[1] + fConst5 * fTemp23;
			float fRec22 = fConst4 * fTemp23;
			float fTemp24 = float(input0[i0]);
			float fTemp25 = fTemp24 + fSlow0 * fRec22;
			float fTemp26 = fTemp25 - 0.6f * fRec19[1];
			fVec2[IOTA0 & 1023] = fTemp26;
			fRec19[0] = fConst27 * fVec2[(IOTA0 - iConst26) & 1023] + fConst25 * fVec2[(IOTA0 - iConst23) & 1023];
			float fRec20 = 0.6f * fTemp26;
			float fTemp27 = fRec19[1] + fRec20 + fRec4[1];
			fVec3[IOTA0 & 16383] = fTemp27;
			float fTemp28 = fConst34 * fVec3[(IOTA0 - iConst33) & 16383] + fConst32 * fVec3[(IOTA0 - iConst30) & 16383] - fRec17[1];
			fRec17[0] = fRec17[1] + fSlow3 * fTemp28;
			float fRec18 = fRec17[1] + fSlow2 * fTemp28;
			float fTemp29 = fSlow6 * fRec18;
			float fTemp30 = fTemp25 - 0.6f * fRec25[1];
			fVec4[IOTA0 & 1023] = fTemp30;
			fRec25[0] = fConst41 * fVec4[(IOTA0 - iConst40) & 1023] + fConst39 * fVec4[(IOTA0 - iConst37) & 1023];
			float fRec26 = 0.6f * fTemp30;
			float fTemp31 = fRec25[1] + fRec26 + fRec6[1];
			fVec5[IOTA0 & 16383] = fTemp31;
			float fTemp32 = fConst48 * fVec5[(IOTA0 - iConst47) & 16383] + fConst46 * fVec5[(IOTA0 - iConst44) & 16383] - fRec23[1];
			fRec23[0] = fRec23[1] + fSlow3 * fTemp32;
			float fRec24 = fRec23[1] + fSlow2 * fTemp32;
			float fTemp33 = fSlow7 * fRec24;
			float fTemp34 = fTemp25 - 0.6f * fRec29[1];
			fVec6[IOTA0 & 255] = fTemp34;
			fRec29[0] = fConst55 * fVec6[(IOTA0 - iConst54) & 255] + fConst53 * fVec6[(IOTA0 - iConst51) & 255];
			float fRec30 = 0.6f * fTemp34;
			float fTemp35 = fRec29[1] + fRec30 + fRec2[1];
			fVec7[IOTA0 & 8191] = fTemp35;
			float fTemp36 = fConst62 * fVec7[(IOTA0 - iConst61) & 8191] + fConst60 * fVec7[(IOTA0 - iConst58) & 8191] - fRec27[1];
			fRec27[0] = fRec27[1] + fSlow3 * fTemp36;
			float fRec28 = fRec27[1] + fSlow2 * fTemp36;
			float fTemp37 = fSlow8 * fRec28;
			float fTemp38 = fTemp37 + fTemp33;
			float fTemp39 = fTemp25 - 0.6f * fRec33[1];
			fVec8[IOTA0 & 2047] = fTemp39;
			fRec33[0] = fConst69 * fVec8[(IOTA0 - iConst68) & 2047] + fConst67 * fVec8[(IOTA0 - iConst65) & 2047];
			float fRec34 = 0.6f * fTemp39;
			float fTemp40 = fRec33[1] + fRec34 + fRec8[1];
			fVec9[IOTA0 & 32767] = fTemp40;
			float fTemp41 = fConst76 * fVec9[(IOTA0 - iConst75) & 32767] + fConst74 * fVec9[(IOTA0 - iConst72) & 32767] - fRec31[1];
			fRec31[0] = fRec31[1] + fSlow3 * fTemp41;
			float fRec32 = fRec31[1] + fSlow2 * fTemp41;
			float fTemp42 = fSlow9 * fRec32;
			float fTemp43 = fTemp42 + fTemp38 + fTemp29;
			float fTemp44 = fTemp18 - 0.6f * fRec37[1];
			fVec10[IOTA0 & 2047] = fTemp44;
			fRec37[0] = fConst83 * fVec10[(IOTA0 - iConst82) & 2047] + fConst81 * fVec10[(IOTA0 - iConst79) & 2047];
			float fRec38 = 0.6f * fTemp44;
			float fTemp45 = fRec37[1] + fRec38 + fRec7[1];
			fVec11[IOTA0 & 16383] = fTemp45;
			float fTemp46 = fConst90 * fVec11[(IOTA0 - iConst89) & 16383] + fConst88 * fVec11[(IOTA0 - iConst86) & 16383] - fRec35[1];
			fRec35[0] = fRec35[1] + fSlow3 * fTemp46;
			float fRec36 = fRec35[1] + fSlow2 * fTemp46;
			float fTemp47 = fSlow10 * fRec36;
			float fTemp48 = fTemp18 - 0.6f * fRec41[1];
			fVec12[IOTA0 & 1023] = fTemp48;
			fRec41[0] = fConst97 * fVec12[(IOTA0 - iConst96) & 1023] + fConst95 * fVec12[(IOTA0 - iConst93) & 1023];
			float fRec42 = 0.6f * fTemp48;
			float fTemp49 = fRec41[1] + fRec42 + fRec5[1];
			fVec13[IOTA0 & 16383] = fTemp49;
			float fTemp50 = fConst104 * fVec13[(IOTA0 - iConst103) & 16383] + fConst102 * fVec13[(IOTA0 - iConst100) & 16383] - fRec39[1];
			fRec39[0] = fRec39[1] + fSlow3 * fTemp50;
			float fRec40 = fRec39[1] + fSlow2 * fTemp50;
			float fTemp51 = fSlow11 * fRec40;
			float fTemp52 = fTemp18 - 0.6f * fRec45[1];
			fVec14[IOTA0 & 2047] = fTemp52;
			fRec45[0] = fConst111 * fVec14[(IOTA0 - iConst110) & 2047] + fConst109 * fVec14[(IOTA0 - iConst107) & 2047];
			float fRec46 = 0.6f * fTemp52;
			float fTemp53 = fRec45[1] + fRec46 + fRec9[1];
			fVec15[IOTA0 & 32767] = fTemp53;
			float fTemp54 = fConst118 * fVec15[(IOTA0 - iConst117) & 32767] + fConst116 * fVec15[(IOTA0 - iConst114) & 32767] - fRec43[1];
			fRec43[0] = fRec43[1] + fSlow3 * fTemp54;
			float fRec44 = fRec43[1] + fSlow2 * fTemp54;
			float fTemp55 = fSlow12 * fRec44;
			fRec2[0] = 0.35355338f * (fTemp55 + fTemp51 + fTemp47 + fTemp43 + fTemp22);
			fRec3[0] = 0.35355338f * (fTemp43 - (fTemp55 + fTemp22 + fTemp47 + fTemp51));
			float fTemp56 = fTemp29 + fTemp42;
			fRec4[0] = 0.35355338f * (fTemp47 + fTemp38 + fTemp22 - (fTemp55 + fTemp56 + fTemp51));
			fRec5[0] = 0.35355338f * (fTemp55 + fTemp38 + fTemp51 - (fTemp47 + fTemp56 + fTemp22));
			float fTemp57 = fTemp33 + fTemp42;
			float fTemp58 = fTemp37 + fTemp29;
			fRec6[0] = 0.35355338f * (fTemp51 + fTemp22 + fTemp58 - (fTemp55 + fTemp47 + fTemp57));
			fRec7[0] = 0.35355338f * (fTemp55 + fTemp47 + fTemp58 - (fTemp51 + fTemp22 + fTemp57));
			float fTemp59 = fTemp33 + fTemp29;
			float fTemp60 = fTemp37 + fTemp42;
			fRec8[0] = 0.35355338f * (fTemp55 + fTemp22 + fTemp60 - (fTemp51 + fTemp47 + fTemp59));
			fRec9[0] = 0.35355338f * (fTemp51 + fTemp47 + fTemp60 - (fTemp55 + fTemp22 + fTemp59));
			fRec0[IOTA0 & 131071] = fRec2[0] + fRec4[0] + fRec6[0] + fRec8[0];
			fRec1[IOTA0 & 131071] = fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0];
			output0[i0] = FAUSTFLOAT(fSlow14 * fTemp24 + fSlow13 * fRec0[IOTA0 & 131071]);
			output1[i0] = FAUSTFLOAT(fSlow14 * fTemp17 + fSlow13 * fRec1[IOTA0 & 131071]);
			IOTA0 = IOTA0 + 1;
			fRec16[1] = fRec16[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
			fRec10[1] = fRec10[0];
			fRec21[1] = fRec21[0];
			fRec19[1] = fRec19[0];
			fRec17[1] = fRec17[0];
			fRec25[1] = fRec25[0];
			fRec23[1] = fRec23[0];
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec33[1] = fRec33[0];
			fRec31[1] = fRec31[0];
			fRec37[1] = fRec37[0];
			fRec35[1] = fRec35[0];
			fRec41[1] = fRec41[0];
			fRec39[1] = fRec39[0];
			fRec45[1] = fRec45[0];
			fRec43[1] = fRec43[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFr_abyss()    { return new Fr_abyss(); }

class Fr_gate : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	float fRec0[2];
	int IOTA0;
	float fVec0[512];
	int iConst5;
	float fConst7;
	int iConst8;
	float fConst9;
	float fRec12[2];
	float fVec1[4096];
	int iConst12;
	float fConst14;
	int iConst15;
	float fConst16;
	float fConst18;
	float fConst19;
	float fRec10[2];
	float fVec2[1024];
	int iConst22;
	float fConst24;
	int iConst25;
	float fConst26;
	float fRec16[2];
	float fVec3[4096];
	int iConst29;
	float fConst31;
	int iConst32;
	float fConst33;
	float fRec14[2];
	float fVec4[1024];
	int iConst36;
	float fConst38;
	int iConst39;
	float fConst40;
	float fRec20[2];
	float fVec5[8192];
	int iConst43;
	float fConst45;
	int iConst46;
	float fConst47;
	float fRec18[2];
	float fVec6[256];
	int iConst50;
	float fConst52;
	int iConst53;
	float fConst54;
	float fRec24[2];
	float fVec7[4096];
	int iConst57;
	float fConst59;
	int iConst60;
	float fConst61;
	float fRec22[2];
	float fVec8[2048];
	int iConst64;
	float fConst66;
	int iConst67;
	float fConst68;
	float fRec28[2];
	float fVec9[8192];
	int iConst71;
	float fConst73;
	int iConst74;
	float fConst75;
	float fRec26[2];
	float fVec10[2048];
	int iConst78;
	float fConst80;
	int iConst81;
	float fConst82;
	float fRec32[2];
	float fVec11[8192];
	int iConst85;
	float fConst87;
	int iConst88;
	float fConst89;
	float fRec30[2];
	float fVec12[1024];
	int iConst92;
	float fConst94;
	int iConst95;
	float fConst96;
	float fRec36[2];
	float fVec13[8192];
	int iConst99;
	float fConst101;
	int iConst102;
	float fConst103;
	float fRec34[2];
	float fVec14[2048];
	int iConst106;
	float fConst108;
	int iConst109;
	float fConst110;
	float fRec40[2];
	float fVec15[16384];
	int iConst113;
	float fConst115;
	int iConst116;
	float fConst117;
	float fRec38[2];
	float fRec2[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	FAUSTFLOAT fHslider3;
 public:
	Fr_gate() {}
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
		fConst2 = std::exp(-(1e+03f / fConst0));
		float fConst3 = std::max<float>(0.0f, 0.001875f * fConst0 + -1.0f);
		int iConst4 = int(std::min<float>(4097.0f, fConst3));
		iConst5 = std::min<int>(4097, std::max<int>(0, iConst4 + 1));
		float fConst6 = std::floor(fConst3);
		fConst7 = fConst3 - fConst6;
		iConst8 = std::min<int>(4097, std::max<int>(0, iConst4));
		fConst9 = fConst6 + (1.0f - fConst3);
		float fConst10 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.018209051f * fConst0));
		int iConst11 = int(std::min<float>(65537.0f, fConst10));
		iConst12 = std::min<int>(65537, std::max<int>(0, iConst11 + 1));
		float fConst13 = std::floor(fConst10);
		fConst14 = fConst10 - fConst13;
		iConst15 = std::min<int>(65537, std::max<int>(0, iConst11));
		fConst16 = fConst13 + (1.0f - fConst10);
		float fConst17 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst18 = fConst17 * std::min<float>(3.4028235e+38f, 1.0f / (fConst17 + 1.0f));
		fConst19 = 2.0f * fConst18;
		float fConst20 = std::max<float>(0.0f, 0.0029791666f * fConst0 + -1.0f);
		int iConst21 = int(std::min<float>(4097.0f, fConst20));
		iConst22 = std::min<int>(4097, std::max<int>(0, iConst21 + 1));
		float fConst23 = std::floor(fConst20);
		fConst24 = fConst20 - fConst23;
		iConst25 = std::min<int>(4097, std::max<int>(0, iConst21));
		fConst26 = fConst23 + (1.0f - fConst20);
		float fConst27 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.021064883f * fConst0));
		int iConst28 = int(std::min<float>(65537.0f, fConst27));
		iConst29 = std::min<int>(65537, std::max<int>(0, iConst28 + 1));
		float fConst30 = std::floor(fConst27);
		fConst31 = fConst27 - fConst30;
		iConst32 = std::min<int>(65537, std::max<int>(0, iConst28));
		fConst33 = fConst30 + (1.0f - fConst27);
		float fConst34 = std::max<float>(0.0f, 0.0051875f * fConst0 + -1.0f);
		int iConst35 = int(std::min<float>(4097.0f, fConst34));
		iConst36 = std::min<int>(4097, std::max<int>(0, iConst35 + 1));
		float fConst37 = std::floor(fConst34);
		fConst38 = fConst34 - fConst37;
		iConst39 = std::min<int>(4097, std::max<int>(0, iConst35));
		fConst40 = fConst37 + (1.0f - fConst34);
		float fConst41 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.02903844f * fConst0));
		int iConst42 = int(std::min<float>(65537.0f, fConst41));
		iConst43 = std::min<int>(65537, std::max<int>(0, iConst42 + 1));
		float fConst44 = std::floor(fConst41);
		fConst45 = fConst41 - fConst44;
		iConst46 = std::min<int>(65537, std::max<int>(0, iConst42));
		fConst47 = fConst44 + (1.0f - fConst41);
		float fConst48 = std::max<float>(0.0f, 0.00077083334f * fConst0 + -1.0f);
		int iConst49 = int(std::min<float>(4097.0f, fConst48));
		iConst50 = std::min<int>(4097, std::max<int>(0, iConst49 + 1));
		float fConst51 = std::floor(fConst48);
		fConst52 = fConst48 - fConst51;
		iConst53 = std::min<int>(4097, std::max<int>(0, iConst49));
		fConst54 = fConst51 + (1.0f - fConst48);
		float fConst55 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.01528f * fConst0));
		int iConst56 = int(std::min<float>(65537.0f, fConst55));
		iConst57 = std::min<int>(65537, std::max<int>(0, iConst56 + 1));
		float fConst58 = std::floor(fConst55);
		fConst59 = fConst55 - fConst58;
		iConst60 = std::min<int>(65537, std::max<int>(0, iConst56));
		fConst61 = fConst58 + (1.0f - fConst55);
		float fConst62 = std::max<float>(0.0f, 0.0073958333f * fConst0 + -1.0f);
		int iConst63 = int(std::min<float>(4097.0f, fConst62));
		iConst64 = std::min<int>(4097, std::max<int>(0, iConst63 + 1));
		float fConst65 = std::floor(fConst62);
		fConst66 = fConst62 - fConst65;
		iConst67 = std::min<int>(4097, std::max<int>(0, iConst63));
		fConst68 = fConst65 + (1.0f - fConst62);
		float fConst69 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.040028226f * fConst0));
		int iConst70 = int(std::min<float>(65537.0f, fConst69));
		iConst71 = std::min<int>(65537, std::max<int>(0, iConst70 + 1));
		float fConst72 = std::floor(fConst69);
		fConst73 = fConst69 - fConst72;
		iConst74 = std::min<int>(65537, std::max<int>(0, iConst70));
		fConst75 = fConst72 + (1.0f - fConst69);
		float fConst76 = std::max<float>(0.0f, 0.0062916665f * fConst0 + -1.0f);
		int iConst77 = int(std::min<float>(4097.0f, fConst76));
		iConst78 = std::min<int>(4097, std::max<int>(0, iConst77 + 1));
		float fConst79 = std::floor(fConst76);
		fConst80 = fConst76 - fConst79;
		iConst81 = std::min<int>(4097, std::max<int>(0, iConst77));
		fConst82 = fConst79 + (1.0f - fConst76);
		float fConst83 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.033591058f * fConst0));
		int iConst84 = int(std::min<float>(65537.0f, fConst83));
		iConst85 = std::min<int>(65537, std::max<int>(0, iConst84 + 1));
		float fConst86 = std::floor(fConst83);
		fConst87 = fConst83 - fConst86;
		iConst88 = std::min<int>(65537, std::max<int>(0, iConst84));
		fConst89 = fConst86 + (1.0f - fConst83);
		float fConst90 = std::max<float>(0.0f, 0.0040833335f * fConst0 + -1.0f);
		int iConst91 = int(std::min<float>(4097.0f, fConst90));
		iConst92 = std::min<int>(4097, std::max<int>(0, iConst91 + 1));
		float fConst93 = std::floor(fConst90);
		fConst94 = fConst90 - fConst93;
		iConst95 = std::min<int>(4097, std::max<int>(0, iConst91));
		fConst96 = fConst93 + (1.0f - fConst90);
		float fConst97 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.025099635f * fConst0));
		int iConst98 = int(std::min<float>(65537.0f, fConst97));
		iConst99 = std::min<int>(65537, std::max<int>(0, iConst98 + 1));
		float fConst100 = std::floor(fConst97);
		fConst101 = fConst97 - fConst100;
		iConst102 = std::min<int>(65537, std::max<int>(0, iConst98));
		fConst103 = fConst100 + (1.0f - fConst97);
		float fConst104 = std::max<float>(0.0f, 0.0085f * fConst0 + -1.0f);
		int iConst105 = int(std::min<float>(4097.0f, fConst104));
		iConst106 = std::min<int>(4097, std::max<int>(0, iConst105 + 1));
		float fConst107 = std::floor(fConst104);
		fConst108 = fConst104 - fConst107;
		iConst109 = std::min<int>(4097, std::max<int>(0, iConst105));
		fConst110 = fConst107 + (1.0f - fConst104);
		float fConst111 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.04630748f * fConst0));
		int iConst112 = int(std::min<float>(65537.0f, fConst111));
		iConst113 = std::min<int>(65537, std::max<int>(0, iConst112 + 1));
		float fConst114 = std::floor(fConst111);
		fConst115 = fConst111 - fConst114;
		iConst116 = std::min<int>(65537, std::max<int>(0, iConst112));
		fConst117 = fConst114 + (1.0f - fConst111);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.05f);
		fHslider1 = FAUSTFLOAT(0.15f);
		fHslider2 = FAUSTFLOAT(0.03f);
		fHslider3 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 512; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec12[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 4096; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec10[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 1024; l6 = l6 + 1) {
			fVec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec16[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 4096; l8 = l8 + 1) {
			fVec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec14[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 1024; l10 = l10 + 1) {
			fVec4[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec20[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 8192; l12 = l12 + 1) {
			fVec5[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec18[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 256; l14 = l14 + 1) {
			fVec6[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec24[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 4096; l16 = l16 + 1) {
			fVec7[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec22[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2048; l18 = l18 + 1) {
			fVec8[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec28[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 8192; l20 = l20 + 1) {
			fVec9[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec26[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2048; l22 = l22 + 1) {
			fVec10[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec32[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 8192; l24 = l24 + 1) {
			fVec11[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec30[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 1024; l26 = l26 + 1) {
			fVec12[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec36[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 8192; l28 = l28 + 1) {
			fVec13[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec34[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2048; l30 = l30 + 1) {
			fVec14[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec40[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 16384; l32 = l32 + 1) {
			fVec15[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec38[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec2[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec3[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec4[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec5[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec6[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec7[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec8[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec9[l41] = 0.0f;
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
	virtual Fr_gate* clone() {
		return new Fr_gate();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Hold", &fHslider1, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.03f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.00077f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Close", &fHslider2, FAUSTFLOAT(0.03f), FAUSTFLOAT(0.005f), FAUSTFLOAT(0.3f), FAUSTFLOAT(0.000295f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Threshold", &fHslider0, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.005f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.000495f));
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
		float fSlow7 = float(fHslider3);
		float fSlow8 = 1.6f * fSlow7;
		float fSlow9 = 1.0f - fSlow7;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = std::fabs(fTemp1 + fTemp0);
			float fTemp3 = ((fTemp2 > fRec1[1]) ? fConst2 : fSlow3);
			fRec1[0] = fTemp2 * (1.0f - fTemp3) + fRec1[1] * fTemp3;
			float fTemp4 = float(fRec1[0] > fSlow0);
			float fTemp5 = ((fTemp4 > fRec0[1]) ? fConst2 : fSlow6);
			fRec0[0] = fTemp4 * (1.0f - fTemp5) + fRec0[1] * fTemp5;
			float fTemp6 = fTemp0 - 0.6f * fRec12[1];
			fVec0[IOTA0 & 511] = fTemp6;
			fRec12[0] = fConst9 * fVec0[(IOTA0 - iConst8) & 511] + fConst7 * fVec0[(IOTA0 - iConst5) & 511];
			float fRec13 = 0.6f * fTemp6;
			float fTemp7 = fRec12[1] + fRec13 + fRec3[1];
			fVec1[IOTA0 & 4095] = fTemp7;
			float fTemp8 = fConst16 * fVec1[(IOTA0 - iConst15) & 4095] + fConst14 * fVec1[(IOTA0 - iConst12) & 4095] - fRec10[1];
			fRec10[0] = fRec10[1] + fConst19 * fTemp8;
			float fRec11 = fRec10[1] + fConst18 * fTemp8;
			float fTemp9 = 0.95893896f * fRec11;
			float fTemp10 = fTemp1 - 0.6f * fRec16[1];
			fVec2[IOTA0 & 1023] = fTemp10;
			fRec16[0] = fConst26 * fVec2[(IOTA0 - iConst25) & 1023] + fConst24 * fVec2[(IOTA0 - iConst22) & 1023];
			float fRec17 = 0.6f * fTemp10;
			float fTemp11 = fRec16[1] + fRec17 + fRec4[1];
			fVec3[IOTA0 & 4095] = fTemp11;
			float fTemp12 = fConst33 * fVec3[(IOTA0 - iConst32) & 4095] + fConst31 * fVec3[(IOTA0 - iConst29) & 4095] - fRec14[1];
			fRec14[0] = fRec14[1] + fConst19 * fTemp12;
			float fRec15 = fRec14[1] + fConst18 * fTemp12;
			float fTemp13 = 0.9526538f * fRec15;
			float fTemp14 = fTemp1 - 0.6f * fRec20[1];
			fVec4[IOTA0 & 1023] = fTemp14;
			fRec20[0] = fConst40 * fVec4[(IOTA0 - iConst39) & 1023] + fConst38 * fVec4[(IOTA0 - iConst36) & 1023];
			float fRec21 = 0.6f * fTemp14;
			float fTemp15 = fRec20[1] + fRec21 + fRec6[1];
			fVec5[IOTA0 & 8191] = fTemp15;
			float fTemp16 = fConst47 * fVec5[(IOTA0 - iConst46) & 8191] + fConst45 * fVec5[(IOTA0 - iConst43) & 8191] - fRec18[1];
			fRec18[0] = fRec18[1] + fConst19 * fTemp16;
			float fRec19 = fRec18[1] + fConst18 * fTemp16;
			float fTemp17 = 0.9353229f * fRec19;
			float fTemp18 = fTemp1 - 0.6f * fRec24[1];
			fVec6[IOTA0 & 255] = fTemp18;
			fRec24[0] = fConst54 * fVec6[(IOTA0 - iConst53) & 255] + fConst52 * fVec6[(IOTA0 - iConst50) & 255];
			float fRec25 = 0.6f * fTemp18;
			float fTemp19 = fRec24[1] + fRec25 + fRec2[1];
			fVec7[IOTA0 & 4095] = fTemp19;
			float fTemp20 = fConst61 * fVec7[(IOTA0 - iConst60) & 4095] + fConst59 * fVec7[(IOTA0 - iConst57) & 4095] - fRec22[1];
			fRec22[0] = fRec22[1] + fConst19 * fTemp20;
			float fRec23 = fRec22[1] + fConst18 * fTemp20;
			float fTemp21 = 0.96542823f * fRec23;
			float fTemp22 = fTemp21 + fTemp17;
			float fTemp23 = fTemp1 - 0.6f * fRec28[1];
			fVec8[IOTA0 & 2047] = fTemp23;
			fRec28[0] = fConst68 * fVec8[(IOTA0 - iConst67) & 2047] + fConst66 * fVec8[(IOTA0 - iConst64) & 2047];
			float fRec29 = 0.6f * fTemp23;
			float fTemp24 = fRec28[1] + fRec29 + fRec8[1];
			fVec9[IOTA0 & 8191] = fTemp24;
			float fTemp25 = fConst75 * fVec9[(IOTA0 - iConst74) & 8191] + fConst73 * fVec9[(IOTA0 - iConst71) & 8191] - fRec26[1];
			fRec26[0] = fRec26[1] + fConst19 * fTemp25;
			float fRec27 = fRec26[1] + fConst18 * fTemp25;
			float fTemp26 = 0.91195154f * fRec27;
			float fTemp27 = fTemp26 + fTemp22 + fTemp13;
			float fTemp28 = fTemp0 - 0.6f * fRec32[1];
			fVec10[IOTA0 & 2047] = fTemp28;
			fRec32[0] = fConst82 * fVec10[(IOTA0 - iConst81) & 2047] + fConst80 * fVec10[(IOTA0 - iConst78) & 2047];
			float fRec33 = 0.6f * fTemp28;
			float fTemp29 = fRec32[1] + fRec33 + fRec7[1];
			fVec11[IOTA0 & 8191] = fTemp29;
			float fTemp30 = fConst89 * fVec11[(IOTA0 - iConst88) & 8191] + fConst87 * fVec11[(IOTA0 - iConst85) & 8191] - fRec30[1];
			fRec30[0] = fRec30[1] + fConst19 * fTemp30;
			float fRec31 = fRec30[1] + fConst18 * fTemp30;
			float fTemp31 = 0.9255693f * fRec31;
			float fTemp32 = fTemp0 - 0.6f * fRec36[1];
			fVec12[IOTA0 & 1023] = fTemp32;
			fRec36[0] = fConst96 * fVec12[(IOTA0 - iConst95) & 1023] + fConst94 * fVec12[(IOTA0 - iConst92) & 1023];
			float fRec37 = 0.6f * fTemp32;
			float fTemp33 = fRec36[1] + fRec37 + fRec5[1];
			fVec13[IOTA0 & 8191] = fTemp33;
			float fTemp34 = fConst103 * fVec13[(IOTA0 - iConst102) & 8191] + fConst101 * fVec13[(IOTA0 - iConst99) & 8191] - fRec34[1];
			fRec34[0] = fRec34[1] + fConst19 * fTemp34;
			float fRec35 = fRec34[1] + fConst18 * fTemp34;
			float fTemp35 = 0.9438443f * fRec35;
			float fTemp36 = fTemp0 - 0.6f * fRec40[1];
			fVec14[IOTA0 & 2047] = fTemp36;
			fRec40[0] = fConst110 * fVec14[(IOTA0 - iConst109) & 2047] + fConst108 * fVec14[(IOTA0 - iConst106) & 2047];
			float fRec41 = 0.6f * fTemp36;
			float fTemp37 = fRec40[1] + fRec41 + fRec9[1];
			fVec15[IOTA0 & 16383] = fTemp37;
			float fTemp38 = fConst117 * fVec15[(IOTA0 - iConst116) & 16383] + fConst115 * fVec15[(IOTA0 - iConst113) & 16383] - fRec38[1];
			fRec38[0] = fRec38[1] + fConst19 * fTemp38;
			float fRec39 = fRec38[1] + fConst18 * fTemp38;
			float fTemp39 = 0.898861f * fRec39;
			fRec2[0] = 0.35355338f * (fTemp39 + fTemp35 + fTemp31 + fTemp27 + fTemp9);
			fRec3[0] = 0.35355338f * (fTemp27 - (fTemp39 + fTemp9 + fTemp31 + fTemp35));
			float fTemp40 = fTemp13 + fTemp26;
			fRec4[0] = 0.35355338f * (fTemp31 + fTemp22 + fTemp9 - (fTemp39 + fTemp40 + fTemp35));
			fRec5[0] = 0.35355338f * (fTemp39 + fTemp22 + fTemp35 - (fTemp31 + fTemp40 + fTemp9));
			float fTemp41 = fTemp17 + fTemp26;
			float fTemp42 = fTemp21 + fTemp13;
			fRec6[0] = 0.35355338f * (fTemp35 + fTemp9 + fTemp42 - (fTemp39 + fTemp31 + fTemp41));
			fRec7[0] = 0.35355338f * (fTemp39 + fTemp31 + fTemp42 - (fTemp35 + fTemp9 + fTemp41));
			float fTemp43 = fTemp17 + fTemp13;
			float fTemp44 = fTemp21 + fTemp26;
			fRec8[0] = 0.35355338f * (fTemp39 + fTemp9 + fTemp44 - (fTemp35 + fTemp31 + fTemp43));
			fRec9[0] = 0.35355338f * (fTemp35 + fTemp31 + fTemp44 - (fTemp39 + fTemp9 + fTemp43));
			output0[i0] = FAUSTFLOAT(fSlow9 * fTemp1 + fSlow8 * (fRec2[0] + fRec4[0] + fRec6[0] + fRec8[0]) * fRec0[0]);
			output1[i0] = FAUSTFLOAT(fSlow9 * fTemp0 + fSlow8 * fRec0[0] * (fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0]));
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			fRec12[1] = fRec12[0];
			fRec10[1] = fRec10[0];
			fRec16[1] = fRec16[0];
			fRec14[1] = fRec14[0];
			fRec20[1] = fRec20[0];
			fRec18[1] = fRec18[0];
			fRec24[1] = fRec24[0];
			fRec22[1] = fRec22[0];
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec32[1] = fRec32[0];
			fRec30[1] = fRec30[0];
			fRec36[1] = fRec36[0];
			fRec34[1] = fRec34[0];
			fRec40[1] = fRec40[0];
			fRec38[1] = fRec38[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFr_gate()    { return new Fr_gate(); }

class Fr_reversehall : public dsp {
 private:
	int IOTA0;
	float fVec0[131072];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst9;
	float fConst10;
	float fConst11;
	float fConst12;
	float fConst13;
	float fConst14;
	float fConst15;
	float fConst16;
	float fConst17;
	float fConst18;
	float fConst19;
	float fConst20;
	float fConst21;
	float fConst22;
	float fConst23;
	float fConst24;
	FAUSTFLOAT fHslider2;
	float fConst25;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	float fVec1[131072];
	float fRec2[2];
 public:
	Fr_reversehall() {}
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
		fConst1 = 0.9827333f * fConst0;
		fConst2 = 0.91213334f * fConst0;
		fConst3 = 0.82486665f * fConst0;
		fConst4 = 0.7376f * fConst0;
		fConst5 = 0.65033334f * fConst0;
		fConst6 = 0.56306666f * fConst0;
		fConst7 = 0.49246666f * fConst0;
		fConst8 = 0.4052f * fConst0;
		fConst9 = 0.31793332f * fConst0;
		fConst10 = 0.23066667f * fConst0;
		fConst11 = 0.16006666f * fConst0;
		fConst12 = 0.0728f * fConst0;
		fConst13 = 0.94743335f * fConst0;
		fConst14 = 0.86016667f * fConst0;
		fConst15 = 0.7729f * fConst0;
		fConst16 = 0.7023f * fConst0;
		fConst17 = 0.6150333f * fConst0;
		fConst18 = 0.52776664f * fConst0;
		fConst19 = 0.4405f * fConst0;
		fConst20 = 0.3699f * fConst0;
		fConst21 = 0.28263333f * fConst0;
		fConst22 = 0.19536667f * fConst0;
		fConst23 = 0.1081f * fConst0;
		fConst24 = 0.020833334f * fConst0;
		fConst25 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(2.5f);
		fHslider2 = FAUSTFLOAT(7e+03f);
		fHslider3 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 131072; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 131072; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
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
	virtual Fr_reversehall* clone() {
		return new Fr_reversehall();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Curve", &fHslider1, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.5f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0055f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(7e+03f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(1.5e+04f), FAUSTFLOAT(14.2f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.6f), FAUSTFLOAT(0.0015f));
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
		float fSlow4 = std::floor(fSlow1);
		float fSlow5 = fSlow1 - fSlow4;
		int iSlow6 = std::min<int>(131073, std::max<int>(0, iSlow2));
		float fSlow7 = fSlow4 + (1.0f - fSlow1);
		float fSlow8 = float(fHslider1);
		float fSlow9 = std::pow(1.0f, fSlow8);
		float fSlow10 = std::max<float>(0.0f, std::min<float>(fConst2 * fSlow0, 1.31e+05f));
		int iSlow11 = int(std::min<float>(131073.0f, fSlow10));
		int iSlow12 = std::min<int>(131073, std::max<int>(0, iSlow11 + 1));
		float fSlow13 = std::floor(fSlow10);
		float fSlow14 = fSlow10 - fSlow13;
		int iSlow15 = std::min<int>(131073, std::max<int>(0, iSlow11));
		float fSlow16 = fSlow13 + (1.0f - fSlow10);
		float fSlow17 = std::pow(0.9166667f, fSlow8);
		float fSlow18 = std::max<float>(0.0f, std::min<float>(fConst3 * fSlow0, 1.31e+05f));
		int iSlow19 = int(std::min<float>(131073.0f, fSlow18));
		int iSlow20 = std::min<int>(131073, std::max<int>(0, iSlow19 + 1));
		float fSlow21 = std::floor(fSlow18);
		float fSlow22 = fSlow18 - fSlow21;
		int iSlow23 = std::min<int>(131073, std::max<int>(0, iSlow19));
		float fSlow24 = fSlow21 + (1.0f - fSlow18);
		float fSlow25 = std::pow(0.8333333f, fSlow8);
		float fSlow26 = std::max<float>(0.0f, std::min<float>(fConst4 * fSlow0, 1.31e+05f));
		int iSlow27 = int(std::min<float>(131073.0f, fSlow26));
		int iSlow28 = std::min<int>(131073, std::max<int>(0, iSlow27 + 1));
		float fSlow29 = std::floor(fSlow26);
		float fSlow30 = fSlow26 - fSlow29;
		int iSlow31 = std::min<int>(131073, std::max<int>(0, iSlow27));
		float fSlow32 = fSlow29 + (1.0f - fSlow26);
		float fSlow33 = std::pow(0.75f, fSlow8);
		float fSlow34 = std::max<float>(0.0f, std::min<float>(fConst5 * fSlow0, 1.31e+05f));
		int iSlow35 = int(std::min<float>(131073.0f, fSlow34));
		int iSlow36 = std::min<int>(131073, std::max<int>(0, iSlow35 + 1));
		float fSlow37 = std::floor(fSlow34);
		float fSlow38 = fSlow34 - fSlow37;
		int iSlow39 = std::min<int>(131073, std::max<int>(0, iSlow35));
		float fSlow40 = fSlow37 + (1.0f - fSlow34);
		float fSlow41 = std::pow(0.6666667f, fSlow8);
		float fSlow42 = std::max<float>(0.0f, std::min<float>(fConst6 * fSlow0, 1.31e+05f));
		int iSlow43 = int(std::min<float>(131073.0f, fSlow42));
		int iSlow44 = std::min<int>(131073, std::max<int>(0, iSlow43 + 1));
		float fSlow45 = std::floor(fSlow42);
		float fSlow46 = fSlow42 - fSlow45;
		int iSlow47 = std::min<int>(131073, std::max<int>(0, iSlow43));
		float fSlow48 = fSlow45 + (1.0f - fSlow42);
		float fSlow49 = std::pow(0.5833333f, fSlow8);
		float fSlow50 = std::max<float>(0.0f, std::min<float>(fConst7 * fSlow0, 1.31e+05f));
		int iSlow51 = int(std::min<float>(131073.0f, fSlow50));
		int iSlow52 = std::min<int>(131073, std::max<int>(0, iSlow51 + 1));
		float fSlow53 = std::floor(fSlow50);
		float fSlow54 = fSlow50 - fSlow53;
		int iSlow55 = std::min<int>(131073, std::max<int>(0, iSlow51));
		float fSlow56 = fSlow53 + (1.0f - fSlow50);
		float fSlow57 = std::pow(0.5f, fSlow8);
		float fSlow58 = std::max<float>(0.0f, std::min<float>(fConst8 * fSlow0, 1.31e+05f));
		int iSlow59 = int(std::min<float>(131073.0f, fSlow58));
		int iSlow60 = std::min<int>(131073, std::max<int>(0, iSlow59 + 1));
		float fSlow61 = std::floor(fSlow58);
		float fSlow62 = fSlow58 - fSlow61;
		int iSlow63 = std::min<int>(131073, std::max<int>(0, iSlow59));
		float fSlow64 = fSlow61 + (1.0f - fSlow58);
		float fSlow65 = std::pow(0.41666666f, fSlow8);
		float fSlow66 = std::max<float>(0.0f, std::min<float>(fConst9 * fSlow0, 1.31e+05f));
		int iSlow67 = int(std::min<float>(131073.0f, fSlow66));
		int iSlow68 = std::min<int>(131073, std::max<int>(0, iSlow67 + 1));
		float fSlow69 = std::floor(fSlow66);
		float fSlow70 = fSlow66 - fSlow69;
		int iSlow71 = std::min<int>(131073, std::max<int>(0, iSlow67));
		float fSlow72 = fSlow69 + (1.0f - fSlow66);
		float fSlow73 = std::pow(0.33333334f, fSlow8);
		float fSlow74 = std::max<float>(0.0f, std::min<float>(fConst10 * fSlow0, 1.31e+05f));
		int iSlow75 = int(std::min<float>(131073.0f, fSlow74));
		int iSlow76 = std::min<int>(131073, std::max<int>(0, iSlow75 + 1));
		float fSlow77 = std::floor(fSlow74);
		float fSlow78 = fSlow74 - fSlow77;
		int iSlow79 = std::min<int>(131073, std::max<int>(0, iSlow75));
		float fSlow80 = fSlow77 + (1.0f - fSlow74);
		float fSlow81 = std::pow(0.25f, fSlow8);
		float fSlow82 = std::max<float>(0.0f, std::min<float>(fConst11 * fSlow0, 1.31e+05f));
		int iSlow83 = int(std::min<float>(131073.0f, fSlow82));
		int iSlow84 = std::min<int>(131073, std::max<int>(0, iSlow83 + 1));
		float fSlow85 = std::floor(fSlow82);
		float fSlow86 = fSlow82 - fSlow85;
		int iSlow87 = std::min<int>(131073, std::max<int>(0, iSlow83));
		float fSlow88 = fSlow85 + (1.0f - fSlow82);
		float fSlow89 = std::pow(0.16666667f, fSlow8);
		float fSlow90 = std::max<float>(0.0f, std::min<float>(fConst12 * fSlow0, 1.31e+05f));
		int iSlow91 = int(std::min<float>(131073.0f, fSlow90));
		int iSlow92 = std::min<int>(131073, std::max<int>(0, iSlow91 + 1));
		float fSlow93 = std::floor(fSlow90);
		float fSlow94 = fSlow90 - fSlow93;
		int iSlow95 = std::min<int>(131073, std::max<int>(0, iSlow91));
		float fSlow96 = fSlow93 + (1.0f - fSlow90);
		float fSlow97 = std::pow(0.083333336f, fSlow8);
		float fSlow98 = std::max<float>(0.0f, std::min<float>(fConst13 * fSlow0, 1.31e+05f));
		int iSlow99 = int(std::min<float>(131073.0f, fSlow98));
		int iSlow100 = std::min<int>(131073, std::max<int>(0, iSlow99 + 1));
		float fSlow101 = std::floor(fSlow98);
		float fSlow102 = fSlow98 - fSlow101;
		int iSlow103 = std::min<int>(131073, std::max<int>(0, iSlow99));
		float fSlow104 = fSlow101 + (1.0f - fSlow98);
		float fSlow105 = std::pow(0.9583333f, fSlow8);
		float fSlow106 = std::max<float>(0.0f, std::min<float>(fConst14 * fSlow0, 1.31e+05f));
		int iSlow107 = int(std::min<float>(131073.0f, fSlow106));
		int iSlow108 = std::min<int>(131073, std::max<int>(0, iSlow107 + 1));
		float fSlow109 = std::floor(fSlow106);
		float fSlow110 = fSlow106 - fSlow109;
		int iSlow111 = std::min<int>(131073, std::max<int>(0, iSlow107));
		float fSlow112 = fSlow109 + (1.0f - fSlow106);
		float fSlow113 = std::pow(0.875f, fSlow8);
		float fSlow114 = std::max<float>(0.0f, std::min<float>(fConst15 * fSlow0, 1.31e+05f));
		int iSlow115 = int(std::min<float>(131073.0f, fSlow114));
		int iSlow116 = std::min<int>(131073, std::max<int>(0, iSlow115 + 1));
		float fSlow117 = std::floor(fSlow114);
		float fSlow118 = fSlow114 - fSlow117;
		int iSlow119 = std::min<int>(131073, std::max<int>(0, iSlow115));
		float fSlow120 = fSlow117 + (1.0f - fSlow114);
		float fSlow121 = std::pow(0.7916667f, fSlow8);
		float fSlow122 = std::max<float>(0.0f, std::min<float>(fConst16 * fSlow0, 1.31e+05f));
		int iSlow123 = int(std::min<float>(131073.0f, fSlow122));
		int iSlow124 = std::min<int>(131073, std::max<int>(0, iSlow123 + 1));
		float fSlow125 = std::floor(fSlow122);
		float fSlow126 = fSlow122 - fSlow125;
		int iSlow127 = std::min<int>(131073, std::max<int>(0, iSlow123));
		float fSlow128 = fSlow125 + (1.0f - fSlow122);
		float fSlow129 = std::pow(0.7083333f, fSlow8);
		float fSlow130 = std::max<float>(0.0f, std::min<float>(fConst17 * fSlow0, 1.31e+05f));
		int iSlow131 = int(std::min<float>(131073.0f, fSlow130));
		int iSlow132 = std::min<int>(131073, std::max<int>(0, iSlow131 + 1));
		float fSlow133 = std::floor(fSlow130);
		float fSlow134 = fSlow130 - fSlow133;
		int iSlow135 = std::min<int>(131073, std::max<int>(0, iSlow131));
		float fSlow136 = fSlow133 + (1.0f - fSlow130);
		float fSlow137 = std::pow(0.625f, fSlow8);
		float fSlow138 = std::max<float>(0.0f, std::min<float>(fConst18 * fSlow0, 1.31e+05f));
		int iSlow139 = int(std::min<float>(131073.0f, fSlow138));
		int iSlow140 = std::min<int>(131073, std::max<int>(0, iSlow139 + 1));
		float fSlow141 = std::floor(fSlow138);
		float fSlow142 = fSlow138 - fSlow141;
		int iSlow143 = std::min<int>(131073, std::max<int>(0, iSlow139));
		float fSlow144 = fSlow141 + (1.0f - fSlow138);
		float fSlow145 = std::pow(0.5416667f, fSlow8);
		float fSlow146 = std::max<float>(0.0f, std::min<float>(fConst19 * fSlow0, 1.31e+05f));
		int iSlow147 = int(std::min<float>(131073.0f, fSlow146));
		int iSlow148 = std::min<int>(131073, std::max<int>(0, iSlow147 + 1));
		float fSlow149 = std::floor(fSlow146);
		float fSlow150 = fSlow146 - fSlow149;
		int iSlow151 = std::min<int>(131073, std::max<int>(0, iSlow147));
		float fSlow152 = fSlow149 + (1.0f - fSlow146);
		float fSlow153 = std::pow(0.45833334f, fSlow8);
		float fSlow154 = std::max<float>(0.0f, std::min<float>(fConst20 * fSlow0, 1.31e+05f));
		int iSlow155 = int(std::min<float>(131073.0f, fSlow154));
		int iSlow156 = std::min<int>(131073, std::max<int>(0, iSlow155 + 1));
		float fSlow157 = std::floor(fSlow154);
		float fSlow158 = fSlow154 - fSlow157;
		int iSlow159 = std::min<int>(131073, std::max<int>(0, iSlow155));
		float fSlow160 = fSlow157 + (1.0f - fSlow154);
		float fSlow161 = std::pow(0.375f, fSlow8);
		float fSlow162 = std::max<float>(0.0f, std::min<float>(fConst21 * fSlow0, 1.31e+05f));
		int iSlow163 = int(std::min<float>(131073.0f, fSlow162));
		int iSlow164 = std::min<int>(131073, std::max<int>(0, iSlow163 + 1));
		float fSlow165 = std::floor(fSlow162);
		float fSlow166 = fSlow162 - fSlow165;
		int iSlow167 = std::min<int>(131073, std::max<int>(0, iSlow163));
		float fSlow168 = fSlow165 + (1.0f - fSlow162);
		float fSlow169 = std::pow(0.29166666f, fSlow8);
		float fSlow170 = std::max<float>(0.0f, std::min<float>(fConst22 * fSlow0, 1.31e+05f));
		int iSlow171 = int(std::min<float>(131073.0f, fSlow170));
		int iSlow172 = std::min<int>(131073, std::max<int>(0, iSlow171 + 1));
		float fSlow173 = std::floor(fSlow170);
		float fSlow174 = fSlow170 - fSlow173;
		int iSlow175 = std::min<int>(131073, std::max<int>(0, iSlow171));
		float fSlow176 = fSlow173 + (1.0f - fSlow170);
		float fSlow177 = std::pow(0.20833333f, fSlow8);
		float fSlow178 = std::max<float>(0.0f, std::min<float>(fConst23 * fSlow0, 1.31e+05f));
		int iSlow179 = int(std::min<float>(131073.0f, fSlow178));
		int iSlow180 = std::min<int>(131073, std::max<int>(0, iSlow179 + 1));
		float fSlow181 = std::floor(fSlow178);
		float fSlow182 = fSlow178 - fSlow181;
		int iSlow183 = std::min<int>(131073, std::max<int>(0, iSlow179));
		float fSlow184 = fSlow181 + (1.0f - fSlow178);
		float fSlow185 = std::pow(0.125f, fSlow8);
		float fSlow186 = std::max<float>(0.0f, std::min<float>(fConst24 * fSlow0, 1.31e+05f));
		int iSlow187 = int(std::min<float>(131073.0f, fSlow186));
		int iSlow188 = std::min<int>(131073, std::max<int>(0, iSlow187 + 1));
		float fSlow189 = std::floor(fSlow186);
		float fSlow190 = fSlow186 - fSlow189;
		int iSlow191 = std::min<int>(131073, std::max<int>(0, iSlow187));
		float fSlow192 = fSlow189 + (1.0f - fSlow186);
		float fSlow193 = std::pow(0.041666668f, fSlow8);
		float fSlow194 = std::tan(std::max<float>(0.0f, std::min<float>(fConst25 * float(fHslider2), 1.5676547f)));
		float fSlow195 = fSlow194 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow194 + 1.0f));
		float fSlow196 = 2.0f * fSlow195;
		float fSlow197 = float(fHslider3);
		float fSlow198 = 1.0f - fSlow197;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[IOTA0 & 131071] = fTemp0;
			float fTemp1 = 0.35f * (fSlow193 * (fSlow192 * fVec0[(IOTA0 - iSlow191) & 131071] + fSlow190 * fVec0[(IOTA0 - iSlow188) & 131071]) + fSlow185 * (fSlow184 * fVec0[(IOTA0 - iSlow183) & 131071] + fSlow182 * fVec0[(IOTA0 - iSlow180) & 131071]) + fSlow177 * (fSlow176 * fVec0[(IOTA0 - iSlow175) & 131071] + fSlow174 * fVec0[(IOTA0 - iSlow172) & 131071]) + fSlow169 * (fSlow168 * fVec0[(IOTA0 - iSlow167) & 131071] + fSlow166 * fVec0[(IOTA0 - iSlow164) & 131071]) + fSlow161 * (fSlow160 * fVec0[(IOTA0 - iSlow159) & 131071] + fSlow158 * fVec0[(IOTA0 - iSlow156) & 131071]) + fSlow153 * (fSlow152 * fVec0[(IOTA0 - iSlow151) & 131071] + fSlow150 * fVec0[(IOTA0 - iSlow148) & 131071]) + fSlow145 * (fSlow144 * fVec0[(IOTA0 - iSlow143) & 131071] + fSlow142 * fVec0[(IOTA0 - iSlow140) & 131071]) + fSlow137 * (fSlow136 * fVec0[(IOTA0 - iSlow135) & 131071] + fSlow134 * fVec0[(IOTA0 - iSlow132) & 131071]) + fSlow129 * (fSlow128 * fVec0[(IOTA0 - iSlow127) & 131071] + fSlow126 * fVec0[(IOTA0 - iSlow124) & 131071]) + fSlow121 * (fSlow120 * fVec0[(IOTA0 - iSlow119) & 131071] + fSlow118 * fVec0[(IOTA0 - iSlow116) & 131071]) + fSlow113 * (fSlow112 * fVec0[(IOTA0 - iSlow111) & 131071] + fSlow110 * fVec0[(IOTA0 - iSlow108) & 131071]) + fSlow105 * (fSlow104 * fVec0[(IOTA0 - iSlow103) & 131071] + fSlow102 * fVec0[(IOTA0 - iSlow100) & 131071]) - (fSlow97 * (fSlow96 * fVec0[(IOTA0 - iSlow95) & 131071] + fSlow94 * fVec0[(IOTA0 - iSlow92) & 131071]) + fSlow89 * (fSlow88 * fVec0[(IOTA0 - iSlow87) & 131071] + fSlow86 * fVec0[(IOTA0 - iSlow84) & 131071]) + fSlow81 * (fSlow80 * fVec0[(IOTA0 - iSlow79) & 131071] + fSlow78 * fVec0[(IOTA0 - iSlow76) & 131071]) + fSlow73 * (fSlow72 * fVec0[(IOTA0 - iSlow71) & 131071] + fSlow70 * fVec0[(IOTA0 - iSlow68) & 131071]) + fSlow65 * (fSlow64 * fVec0[(IOTA0 - iSlow63) & 131071] + fSlow62 * fVec0[(IOTA0 - iSlow60) & 131071]) + fSlow57 * (fSlow56 * fVec0[(IOTA0 - iSlow55) & 131071] + fSlow54 * fVec0[(IOTA0 - iSlow52) & 131071]) + fSlow49 * (fSlow48 * fVec0[(IOTA0 - iSlow47) & 131071] + fSlow46 * fVec0[(IOTA0 - iSlow44) & 131071]) + fSlow41 * (fSlow40 * fVec0[(IOTA0 - iSlow39) & 131071] + fSlow38 * fVec0[(IOTA0 - iSlow36) & 131071]) + fSlow33 * (fSlow32 * fVec0[(IOTA0 - iSlow31) & 131071] + fSlow30 * fVec0[(IOTA0 - iSlow28) & 131071]) + fSlow25 * (fSlow24 * fVec0[(IOTA0 - iSlow23) & 131071] + fSlow22 * fVec0[(IOTA0 - iSlow20) & 131071]) + fSlow17 * (fSlow16 * fVec0[(IOTA0 - iSlow15) & 131071] + fSlow14 * fVec0[(IOTA0 - iSlow12) & 131071]) + fSlow9 * (fSlow7 * fVec0[(IOTA0 - iSlow6) & 131071] + fSlow5 * fVec0[(IOTA0 - iSlow3) & 131071]))) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow196 * fTemp1;
			float fRec1 = fRec0[1] + fSlow195 * fTemp1;
			output0[i0] = FAUSTFLOAT(fSlow198 * fTemp0 + fSlow197 * fRec1);
			float fTemp2 = float(input1[i0]);
			fVec1[IOTA0 & 131071] = fTemp2;
			float fTemp3 = 0.35f * (fSlow193 * (fSlow192 * fVec1[(IOTA0 - iSlow191) & 131071] + fSlow190 * fVec1[(IOTA0 - iSlow188) & 131071]) + fSlow185 * (fSlow184 * fVec1[(IOTA0 - iSlow183) & 131071] + fSlow182 * fVec1[(IOTA0 - iSlow180) & 131071]) + fSlow177 * (fSlow176 * fVec1[(IOTA0 - iSlow175) & 131071] + fSlow174 * fVec1[(IOTA0 - iSlow172) & 131071]) + fSlow169 * (fSlow168 * fVec1[(IOTA0 - iSlow167) & 131071] + fSlow166 * fVec1[(IOTA0 - iSlow164) & 131071]) + fSlow161 * (fSlow160 * fVec1[(IOTA0 - iSlow159) & 131071] + fSlow158 * fVec1[(IOTA0 - iSlow156) & 131071]) + fSlow153 * (fSlow152 * fVec1[(IOTA0 - iSlow151) & 131071] + fSlow150 * fVec1[(IOTA0 - iSlow148) & 131071]) + fSlow145 * (fSlow144 * fVec1[(IOTA0 - iSlow143) & 131071] + fSlow142 * fVec1[(IOTA0 - iSlow140) & 131071]) + fSlow137 * (fSlow136 * fVec1[(IOTA0 - iSlow135) & 131071] + fSlow134 * fVec1[(IOTA0 - iSlow132) & 131071]) + fSlow129 * (fSlow128 * fVec1[(IOTA0 - iSlow127) & 131071] + fSlow126 * fVec1[(IOTA0 - iSlow124) & 131071]) + fSlow121 * (fSlow120 * fVec1[(IOTA0 - iSlow119) & 131071] + fSlow118 * fVec1[(IOTA0 - iSlow116) & 131071]) + fSlow113 * (fSlow112 * fVec1[(IOTA0 - iSlow111) & 131071] + fSlow110 * fVec1[(IOTA0 - iSlow108) & 131071]) + fSlow105 * (fSlow104 * fVec1[(IOTA0 - iSlow103) & 131071] + fSlow102 * fVec1[(IOTA0 - iSlow100) & 131071]) - (fSlow97 * (fSlow96 * fVec1[(IOTA0 - iSlow95) & 131071] + fSlow94 * fVec1[(IOTA0 - iSlow92) & 131071]) + fSlow89 * (fSlow88 * fVec1[(IOTA0 - iSlow87) & 131071] + fSlow86 * fVec1[(IOTA0 - iSlow84) & 131071]) + fSlow81 * (fSlow80 * fVec1[(IOTA0 - iSlow79) & 131071] + fSlow78 * fVec1[(IOTA0 - iSlow76) & 131071]) + fSlow73 * (fSlow72 * fVec1[(IOTA0 - iSlow71) & 131071] + fSlow70 * fVec1[(IOTA0 - iSlow68) & 131071]) + fSlow65 * (fSlow64 * fVec1[(IOTA0 - iSlow63) & 131071] + fSlow62 * fVec1[(IOTA0 - iSlow60) & 131071]) + fSlow57 * (fSlow56 * fVec1[(IOTA0 - iSlow55) & 131071] + fSlow54 * fVec1[(IOTA0 - iSlow52) & 131071]) + fSlow49 * (fSlow48 * fVec1[(IOTA0 - iSlow47) & 131071] + fSlow46 * fVec1[(IOTA0 - iSlow44) & 131071]) + fSlow41 * (fSlow40 * fVec1[(IOTA0 - iSlow39) & 131071] + fSlow38 * fVec1[(IOTA0 - iSlow36) & 131071]) + fSlow33 * (fSlow32 * fVec1[(IOTA0 - iSlow31) & 131071] + fSlow30 * fVec1[(IOTA0 - iSlow28) & 131071]) + fSlow25 * (fSlow24 * fVec1[(IOTA0 - iSlow23) & 131071] + fSlow22 * fVec1[(IOTA0 - iSlow20) & 131071]) + fSlow17 * (fSlow16 * fVec1[(IOTA0 - iSlow15) & 131071] + fSlow14 * fVec1[(IOTA0 - iSlow12) & 131071]) + fSlow9 * (fSlow7 * fVec1[(IOTA0 - iSlow6) & 131071] + fSlow5 * fVec1[(IOTA0 - iSlow3) & 131071]))) - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow196 * fTemp3;
			float fRec3 = fRec2[1] + fSlow195 * fTemp3;
			output1[i0] = FAUSTFLOAT(fSlow198 * fTemp2 + fSlow197 * fRec3);
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFr_reversehall()    { return new Fr_reversehall(); }

class Fr_tiles : public dsp {
 private:
	int IOTA0;
	int fSampleRate;
	int iConst2;
	float fConst3;
	float fConst4;
	int iConst7;
	float fConst9;
	int iConst10;
	float fConst11;
	FAUSTFLOAT fHslider0;
	float fConst12;
	float fRec5[2];
	FAUSTFLOAT fHslider1;
	float fRec4[32768];
	FAUSTFLOAT fHslider2;
	float fConst13;
	float fConst14;
	float fConst15;
	float fConst16;
	float fConst17;
	float fConst18;
	float fConst19;
	float fVec0[512];
	float fRec2[2];
	float fVec1[128];
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	float fRec12[2];
	float fRec11[32768];
	float fVec2[512];
	float fRec9[2];
	float fVec3[128];
	float fRec7[2];
 public:
	Fr_tiles() {}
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
		float fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		fConst4 = fConst1 + -2.0f;
		float fConst5 = std::max<float>(0.0f, std::min<float>(0.0113f * fConst0, fConst4));
		int iConst6 = int(std::min<float>(fConst3, fConst5));
		iConst7 = std::min<int>(iConst2, std::max<int>(0, iConst6 + 1)) + 1;
		float fConst8 = std::floor(fConst5);
		fConst9 = fConst5 - fConst8;
		iConst10 = std::min<int>(iConst2, std::max<int>(0, iConst6)) + 1;
		fConst11 = fConst8 + (1.0f - fConst5);
		fConst12 = 3.1415927f / fConst0;
		fConst13 = 0.03738f * fConst0;
		fConst14 = 0.0297f * fConst0;
		fConst15 = 0.0228f * fConst0;
		fConst16 = 0.01668f * fConst0;
		fConst17 = 0.01134f * fConst0;
		fConst18 = 0.00678f * fConst0;
		fConst19 = 0.003f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(8e+03f);
		fHslider1 = FAUSTFLOAT(0.7f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fHslider3 = FAUSTFLOAT(0.35f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec5[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 32768; l1 = l1 + 1) {
			fRec4[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 512; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 128; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec0[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec12[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 32768; l7 = l7 + 1) {
			fRec11[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 512; l8 = l8 + 1) {
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec9[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 128; l10 = l10 + 1) {
			fVec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec7[l11] = 0.0f;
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
	virtual Fr_tiles* clone() {
		return new Fr_tiles();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider3, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Hardness", &fHslider0, FAUSTFLOAT(8e+03f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(14.5f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Size", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.4f), FAUSTFLOAT(2.5f), FAUSTFLOAT(0.0021f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst12 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 + 1.0f));
		float fSlow2 = 2.0f * fSlow1;
		float fSlow3 = float(fHslider1);
		float fSlow4 = float(fHslider2);
		float fSlow5 = std::max<float>(0.0f, std::min<float>(fConst13 * fSlow4, fConst4));
		int iSlow6 = int(std::min<float>(fConst3, fSlow5));
		int iSlow7 = std::min<int>(iConst2, std::max<int>(0, iSlow6 + 1));
		float fSlow8 = std::floor(fSlow5);
		float fSlow9 = fSlow5 - fSlow8;
		int iSlow10 = std::min<int>(iConst2, std::max<int>(0, iSlow6));
		float fSlow11 = fSlow8 + (1.0f - fSlow5);
		float fSlow12 = std::max<float>(0.0f, std::min<float>(fConst14 * fSlow4, fConst4));
		int iSlow13 = int(std::min<float>(fConst3, fSlow12));
		int iSlow14 = std::min<int>(iConst2, std::max<int>(0, iSlow13 + 1));
		float fSlow15 = std::floor(fSlow12);
		float fSlow16 = fSlow12 - fSlow15;
		int iSlow17 = std::min<int>(iConst2, std::max<int>(0, iSlow13));
		float fSlow18 = fSlow15 + (1.0f - fSlow12);
		float fSlow19 = std::max<float>(0.0f, std::min<float>(fConst15 * fSlow4, fConst4));
		int iSlow20 = int(std::min<float>(fConst3, fSlow19));
		int iSlow21 = std::min<int>(iConst2, std::max<int>(0, iSlow20 + 1));
		float fSlow22 = std::floor(fSlow19);
		float fSlow23 = fSlow19 - fSlow22;
		int iSlow24 = std::min<int>(iConst2, std::max<int>(0, iSlow20));
		float fSlow25 = fSlow22 + (1.0f - fSlow19);
		float fSlow26 = std::max<float>(0.0f, std::min<float>(fConst16 * fSlow4, fConst4));
		int iSlow27 = int(std::min<float>(fConst3, fSlow26));
		int iSlow28 = std::min<int>(iConst2, std::max<int>(0, iSlow27 + 1));
		float fSlow29 = std::floor(fSlow26);
		float fSlow30 = fSlow26 - fSlow29;
		int iSlow31 = std::min<int>(iConst2, std::max<int>(0, iSlow27));
		float fSlow32 = fSlow29 + (1.0f - fSlow26);
		float fSlow33 = std::max<float>(0.0f, std::min<float>(fConst17 * fSlow4, fConst4));
		int iSlow34 = int(std::min<float>(fConst3, fSlow33));
		int iSlow35 = std::min<int>(iConst2, std::max<int>(0, iSlow34 + 1));
		float fSlow36 = std::floor(fSlow33);
		float fSlow37 = fSlow33 - fSlow36;
		int iSlow38 = std::min<int>(iConst2, std::max<int>(0, iSlow34));
		float fSlow39 = fSlow36 + (1.0f - fSlow33);
		float fSlow40 = std::max<float>(0.0f, std::min<float>(fConst18 * fSlow4, fConst4));
		int iSlow41 = int(std::min<float>(fConst3, fSlow40));
		int iSlow42 = std::min<int>(iConst2, std::max<int>(0, iSlow41 + 1));
		float fSlow43 = std::floor(fSlow40);
		float fSlow44 = fSlow40 - fSlow43;
		int iSlow45 = std::min<int>(iConst2, std::max<int>(0, iSlow41));
		float fSlow46 = fSlow43 + (1.0f - fSlow40);
		float fSlow47 = std::max<float>(0.0f, std::min<float>(fConst19 * fSlow4, fConst4));
		int iSlow48 = int(std::min<float>(fConst3, fSlow47));
		int iSlow49 = std::min<int>(iConst2, std::max<int>(0, iSlow48 + 1));
		float fSlow50 = std::floor(fSlow47);
		float fSlow51 = fSlow47 - fSlow50;
		int iSlow52 = std::min<int>(iConst2, std::max<int>(0, iSlow48));
		float fSlow53 = fSlow50 + (1.0f - fSlow47);
		float fSlow54 = float(fHslider3);
		float fSlow55 = 1.0f - fSlow54;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fConst11 * fRec4[(IOTA0 - iConst10) & 32767] + fConst9 * fRec4[(IOTA0 - iConst7) & 32767] - fRec5[1];
			fRec5[0] = fRec5[1] + fSlow2 * fTemp0;
			float fRec6 = fRec5[1] + fSlow1 * fTemp0;
			float fTemp1 = float(input0[i0]);
			fRec4[IOTA0 & 32767] = fTemp1 + fSlow3 * fRec6;
			float fTemp2 = 0.35f * (fSlow53 * fRec4[(IOTA0 - iSlow52) & 32767] + fSlow51 * fRec4[(IOTA0 - iSlow49) & 32767] + 0.85f * (fSlow46 * fRec4[(IOTA0 - iSlow45) & 32767] + fSlow44 * fRec4[(IOTA0 - iSlow42) & 32767]) + 0.7225f * (fSlow39 * fRec4[(IOTA0 - iSlow38) & 32767] + fSlow37 * fRec4[(IOTA0 - iSlow35) & 32767]) + 0.614125f * (fSlow32 * fRec4[(IOTA0 - iSlow31) & 32767] + fSlow30 * fRec4[(IOTA0 - iSlow28) & 32767]) + 0.5220063f * (fSlow25 * fRec4[(IOTA0 - iSlow24) & 32767] + fSlow23 * fRec4[(IOTA0 - iSlow21) & 32767]) + 0.44370532f * (fSlow18 * fRec4[(IOTA0 - iSlow17) & 32767] + fSlow16 * fRec4[(IOTA0 - iSlow14) & 32767]) + 0.37714952f * (fSlow11 * fRec4[(IOTA0 - iSlow10) & 32767] + fSlow9 * fRec4[(IOTA0 - iSlow7) & 32767])) - 0.7f * fRec2[1];
			fVec0[IOTA0 & 511] = fTemp2;
			fRec2[0] = fVec0[(IOTA0 - 330) & 511];
			float fRec3 = 0.7f * fTemp2;
			float fTemp3 = fRec3 + fRec2[1] - 0.7f * fRec0[1];
			fVec1[IOTA0 & 127] = fTemp3;
			fRec0[0] = fVec1[(IOTA0 - 112) & 127];
			float fRec1 = 0.7f * fTemp3;
			output0[i0] = FAUSTFLOAT(fSlow55 * fTemp1 + fSlow54 * (fRec1 + fRec0[1]));
			float fTemp4 = fConst11 * fRec11[(IOTA0 - iConst10) & 32767] + fConst9 * fRec11[(IOTA0 - iConst7) & 32767] - fRec12[1];
			fRec12[0] = fRec12[1] + fSlow2 * fTemp4;
			float fRec13 = fRec12[1] + fSlow1 * fTemp4;
			float fTemp5 = float(input1[i0]);
			fRec11[IOTA0 & 32767] = fTemp5 + fSlow3 * fRec13;
			float fTemp6 = 0.35f * (fSlow53 * fRec11[(IOTA0 - iSlow52) & 32767] + fSlow51 * fRec11[(IOTA0 - iSlow49) & 32767] + 0.85f * (fSlow46 * fRec11[(IOTA0 - iSlow45) & 32767] + fSlow44 * fRec11[(IOTA0 - iSlow42) & 32767]) + 0.7225f * (fSlow39 * fRec11[(IOTA0 - iSlow38) & 32767] + fSlow37 * fRec11[(IOTA0 - iSlow35) & 32767]) + 0.614125f * (fSlow32 * fRec11[(IOTA0 - iSlow31) & 32767] + fSlow30 * fRec11[(IOTA0 - iSlow28) & 32767]) + 0.5220063f * (fSlow25 * fRec11[(IOTA0 - iSlow24) & 32767] + fSlow23 * fRec11[(IOTA0 - iSlow21) & 32767]) + 0.44370532f * (fSlow18 * fRec11[(IOTA0 - iSlow17) & 32767] + fSlow16 * fRec11[(IOTA0 - iSlow14) & 32767]) + 0.37714952f * (fSlow11 * fRec11[(IOTA0 - iSlow10) & 32767] + fSlow9 * fRec11[(IOTA0 - iSlow7) & 32767])) - 0.7f * fRec9[1];
			fVec2[IOTA0 & 511] = fTemp6;
			fRec9[0] = fVec2[(IOTA0 - 330) & 511];
			float fRec10 = 0.7f * fTemp6;
			float fTemp7 = fRec10 + fRec9[1] - 0.7f * fRec7[1];
			fVec3[IOTA0 & 127] = fTemp7;
			fRec7[0] = fVec3[(IOTA0 - 112) & 127];
			float fRec8 = 0.7f * fTemp7;
			output1[i0] = FAUSTFLOAT(fSlow55 * fTemp5 + fSlow54 * (fRec8 + fRec7[1]));
			IOTA0 = IOTA0 + 1;
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec12[1] = fRec12[0];
			fRec9[1] = fRec9[0];
			fRec7[1] = fRec7[0];
		}
	}
};
dsp* makeFr_tiles()    { return new Fr_tiles(); }

class Fr_spring2 : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int IOTA0;
	FAUSTFLOAT fHslider1;
	float fVec0[2];
	float fRec38[2];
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
	float fRec21[2];
	float fRec20[2];
	float fRec19[2];
	float fRec18[2];
	float fRec17[2];
	float fRec16[2];
	float fRec15[2];
	float fRec14[2];
	float fRec13[2];
	float fRec12[2];
	float fRec11[2];
	float fRec10[2];
	float fRec9[16384];
	int iConst8;
	float fConst10;
	int iConst11;
	float fConst12;
	float fConst14;
	float fConst15;
	float fRec7[2];
	float fRec6[2];
	float fVec1[2];
	float fRec71[2];
	float fRec70[2];
	float fRec69[2];
	float fRec68[2];
	float fRec67[2];
	float fRec66[2];
	float fRec65[2];
	float fRec64[2];
	float fRec63[2];
	float fRec62[2];
	float fRec61[2];
	float fRec60[2];
	float fRec59[2];
	float fRec58[2];
	float fRec57[2];
	float fRec56[2];
	float fRec55[2];
	float fRec54[2];
	float fRec53[2];
	float fRec52[2];
	float fRec51[2];
	float fRec50[2];
	float fRec49[2];
	float fRec48[2];
	float fRec47[2];
	float fRec46[2];
	float fRec45[2];
	float fRec44[2];
	float fRec43[2];
	float fRec42[8192];
	int iConst18;
	float fConst20;
	int iConst21;
	float fConst22;
	float fRec40[2];
	float fRec39[2];
	float fRec3[2];
	float fRec4[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider2;
 public:
	Fr_spring2() {}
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
		float fConst2 = 0.5f * fConst0;
		int iConst3 = int(fConst2) + 1;
		float fConst4 = float(iConst3);
		float fConst5 = fConst2 + -2.0f;
		float fConst6 = std::max<float>(0.0f, std::min<float>(0.0533f * fConst0, fConst5));
		int iConst7 = int(std::min<float>(fConst4, fConst6));
		iConst8 = std::min<int>(iConst3, std::max<int>(0, iConst7 + 1));
		float fConst9 = std::floor(fConst6);
		fConst10 = fConst6 - fConst9;
		iConst11 = std::min<int>(iConst3, std::max<int>(0, iConst7));
		fConst12 = fConst9 + (1.0f - fConst6);
		float fConst13 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst14 = std::min<float>(3.4028235e+38f, 1.0f / (fConst13 + 1.0f));
		fConst15 = 2.0f * fConst13 * fConst14;
		float fConst16 = std::max<float>(0.0f, std::min<float>(0.041f * fConst0, fConst5));
		int iConst17 = int(std::min<float>(fConst4, fConst16));
		iConst18 = std::min<int>(iConst3, std::max<int>(0, iConst17 + 1));
		float fConst19 = std::floor(fConst16);
		fConst20 = fConst16 - fConst19;
		iConst21 = std::min<int>(iConst3, std::max<int>(0, iConst17));
		fConst22 = fConst19 + (1.0f - fConst16);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.8e+03f);
		fHslider1 = FAUSTFLOAT(0.75f);
		fHslider2 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec38[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec37[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec36[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec35[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec34[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec33[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec32[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec31[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec30[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec29[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec28[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec27[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec26[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec25[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec24[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec23[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec22[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec21[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec20[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec19[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec18[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec17[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec16[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec15[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec14[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec13[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec12[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec11[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec10[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 16384; l30 = l30 + 1) {
			fRec9[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec7[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec6[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fVec1[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec71[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec70[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec69[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec68[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec67[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec66[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec65[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec64[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec63[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec62[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec61[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec60[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec59[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec58[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec57[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec56[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec55[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec54[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec53[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec52[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec51[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec50[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec49[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec48[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec47[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec46[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec45[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec44[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec43[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 8192; l63 = l63 + 1) {
			fRec42[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec40[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec39[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec3[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec4[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec0[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec1[l69] = 0.0f;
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
	virtual Fr_spring2* clone() {
		return new Fr_spring2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(3.8e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(7e+03f), FAUSTFLOAT(5.8f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Decay", &fHslider1, FAUSTFLOAT(0.75f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.93f), FAUSTFLOAT(0.00073f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 0.76536685f;
		float fSlow2 = fSlow0 + 1.847759f;
		float fSlow3 = float(fHslider1);
		float fSlow4 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow2 + 1.0f));
		float fSlow5 = 2.0f * fSlow4;
		float fSlow6 = 2.0f * fSlow0;
		float fSlow7 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow8 = 2.0f * fSlow7;
		float fSlow9 = float(fHslider2);
		float fSlow10 = 1.0f - fSlow9;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = 0.5f * (fTemp1 + fTemp0);
			float fTemp3 = fSlow3 * fRec6[1];
			fVec0[0] = fTemp2 - fTemp3;
			fRec38[0] = fVec0[1] + 0.58f * (fRec38[1] + (fTemp3 - fTemp2));
			fRec37[0] = fRec38[1] - 0.58f * (fRec38[0] - fRec37[1]);
			fRec36[0] = fRec37[1] - 0.58f * (fRec37[0] - fRec36[1]);
			fRec35[0] = fRec36[1] - 0.58f * (fRec36[0] - fRec35[1]);
			fRec34[0] = fRec35[1] - 0.58f * (fRec35[0] - fRec34[1]);
			fRec33[0] = fRec34[1] - 0.58f * (fRec34[0] - fRec33[1]);
			fRec32[0] = fRec33[1] - 0.58f * (fRec33[0] - fRec32[1]);
			fRec31[0] = fRec32[1] - 0.58f * (fRec32[0] - fRec31[1]);
			fRec30[0] = fRec31[1] - 0.58f * (fRec31[0] - fRec30[1]);
			fRec29[0] = fRec30[1] - 0.58f * (fRec30[0] - fRec29[1]);
			fRec28[0] = fRec29[1] - 0.58f * (fRec29[0] - fRec28[1]);
			fRec27[0] = fRec28[1] - 0.58f * (fRec28[0] - fRec27[1]);
			fRec26[0] = fRec27[1] - 0.58f * (fRec27[0] - fRec26[1]);
			fRec25[0] = fRec26[1] - 0.58f * (fRec26[0] - fRec25[1]);
			fRec24[0] = fRec25[1] - 0.58f * (fRec25[0] - fRec24[1]);
			fRec23[0] = fRec24[1] - 0.58f * (fRec24[0] - fRec23[1]);
			fRec22[0] = fRec23[1] - 0.58f * (fRec23[0] - fRec22[1]);
			fRec21[0] = fRec22[1] - 0.58f * (fRec22[0] - fRec21[1]);
			fRec20[0] = fRec21[1] - 0.58f * (fRec21[0] - fRec20[1]);
			fRec19[0] = fRec20[1] - 0.58f * (fRec20[0] - fRec19[1]);
			fRec18[0] = fRec19[1] - 0.58f * (fRec19[0] - fRec18[1]);
			fRec17[0] = fRec18[1] - 0.58f * (fRec18[0] - fRec17[1]);
			fRec16[0] = fRec17[1] - 0.58f * (fRec17[0] - fRec16[1]);
			fRec15[0] = fRec16[1] - 0.58f * (fRec16[0] - fRec15[1]);
			fRec14[0] = fRec15[1] - 0.58f * (fRec15[0] - fRec14[1]);
			fRec13[0] = fRec14[1] - 0.58f * (fRec14[0] - fRec13[1]);
			fRec12[0] = fRec13[1] - 0.58f * (fRec13[0] - fRec12[1]);
			fRec11[0] = fRec12[1] - 0.58f * (fRec12[0] - fRec11[1]);
			fRec10[0] = fRec11[1] - 0.58f * (fRec11[0] - fRec10[1]);
			fRec9[IOTA0 & 16383] = fRec10[1] - 0.58f * (fRec10[0] - fRec9[(IOTA0 - 1) & 16383]);
			float fTemp4 = fConst12 * fRec9[(IOTA0 - iConst11) & 16383] + fConst10 * fRec9[(IOTA0 - iConst8) & 16383] - fRec7[1];
			fRec7[0] = fRec7[1] + fConst15 * fTemp4;
			float fRec8 = fConst14 * fTemp4;
			fRec6[0] = fRec8;
			float fTemp5 = fSlow3 * fRec39[1];
			fVec1[0] = fTemp2 - fTemp5;
			fRec71[0] = fVec1[1] + 0.62f * (fRec71[1] + (fTemp5 - fTemp2));
			fRec70[0] = fRec71[1] - 0.62f * (fRec71[0] - fRec70[1]);
			fRec69[0] = fRec70[1] - 0.62f * (fRec70[0] - fRec69[1]);
			fRec68[0] = fRec69[1] - 0.62f * (fRec69[0] - fRec68[1]);
			fRec67[0] = fRec68[1] - 0.62f * (fRec68[0] - fRec67[1]);
			fRec66[0] = fRec67[1] - 0.62f * (fRec67[0] - fRec66[1]);
			fRec65[0] = fRec66[1] - 0.62f * (fRec66[0] - fRec65[1]);
			fRec64[0] = fRec65[1] - 0.62f * (fRec65[0] - fRec64[1]);
			fRec63[0] = fRec64[1] - 0.62f * (fRec64[0] - fRec63[1]);
			fRec62[0] = fRec63[1] - 0.62f * (fRec63[0] - fRec62[1]);
			fRec61[0] = fRec62[1] - 0.62f * (fRec62[0] - fRec61[1]);
			fRec60[0] = fRec61[1] - 0.62f * (fRec61[0] - fRec60[1]);
			fRec59[0] = fRec60[1] - 0.62f * (fRec60[0] - fRec59[1]);
			fRec58[0] = fRec59[1] - 0.62f * (fRec59[0] - fRec58[1]);
			fRec57[0] = fRec58[1] - 0.62f * (fRec58[0] - fRec57[1]);
			fRec56[0] = fRec57[1] - 0.62f * (fRec57[0] - fRec56[1]);
			fRec55[0] = fRec56[1] - 0.62f * (fRec56[0] - fRec55[1]);
			fRec54[0] = fRec55[1] - 0.62f * (fRec55[0] - fRec54[1]);
			fRec53[0] = fRec54[1] - 0.62f * (fRec54[0] - fRec53[1]);
			fRec52[0] = fRec53[1] - 0.62f * (fRec53[0] - fRec52[1]);
			fRec51[0] = fRec52[1] - 0.62f * (fRec52[0] - fRec51[1]);
			fRec50[0] = fRec51[1] - 0.62f * (fRec51[0] - fRec50[1]);
			fRec49[0] = fRec50[1] - 0.62f * (fRec50[0] - fRec49[1]);
			fRec48[0] = fRec49[1] - 0.62f * (fRec49[0] - fRec48[1]);
			fRec47[0] = fRec48[1] - 0.62f * (fRec48[0] - fRec47[1]);
			fRec46[0] = fRec47[1] - 0.62f * (fRec47[0] - fRec46[1]);
			fRec45[0] = fRec46[1] - 0.62f * (fRec46[0] - fRec45[1]);
			fRec44[0] = fRec45[1] - 0.62f * (fRec45[0] - fRec44[1]);
			fRec43[0] = fRec44[1] - 0.62f * (fRec44[0] - fRec43[1]);
			fRec42[IOTA0 & 8191] = fRec43[1] - 0.62f * (fRec43[0] - fRec42[(IOTA0 - 1) & 8191]);
			float fTemp6 = fConst22 * fRec42[(IOTA0 - iConst21) & 8191] + fConst20 * fRec42[(IOTA0 - iConst18) & 8191] - fRec40[1];
			fRec40[0] = fRec40[1] + fConst15 * fTemp6;
			float fRec41 = fConst14 * fTemp6;
			fRec39[0] = fRec41;
			float fTemp7 = 0.7f * (fRec39[0] + fRec6[0]);
			float fTemp8 = fTemp7 - (fSlow2 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow5 * fTemp8;
			float fTemp9 = fRec3[1] + fSlow4 * fTemp8;
			fRec4[0] = fRec4[1] + fSlow6 * fTemp9;
			float fRec5 = fRec4[1] + fSlow0 * fTemp9;
			float fTemp10 = fRec5 - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow8 * fTemp10;
			float fTemp11 = fRec0[1] + fSlow7 * fTemp10;
			fRec1[0] = fRec1[1] + fSlow6 * fTemp11;
			float fRec2 = fRec1[1] + fSlow0 * fTemp11;
			float fTemp12 = fSlow9 * fRec2;
			output0[i0] = FAUSTFLOAT(fSlow10 * fTemp1 + fTemp12);
			output1[i0] = FAUSTFLOAT(fTemp12 + fSlow10 * fTemp0);
			IOTA0 = IOTA0 + 1;
			fVec0[1] = fVec0[0];
			fRec38[1] = fRec38[0];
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
			fRec21[1] = fRec21[0];
			fRec20[1] = fRec20[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			fRec17[1] = fRec17[0];
			fRec16[1] = fRec16[0];
			fRec15[1] = fRec15[0];
			fRec14[1] = fRec14[0];
			fRec13[1] = fRec13[0];
			fRec12[1] = fRec12[0];
			fRec11[1] = fRec11[0];
			fRec10[1] = fRec10[0];
			fRec7[1] = fRec7[0];
			fRec6[1] = fRec6[0];
			fVec1[1] = fVec1[0];
			fRec71[1] = fRec71[0];
			fRec70[1] = fRec70[0];
			fRec69[1] = fRec69[0];
			fRec68[1] = fRec68[0];
			fRec67[1] = fRec67[0];
			fRec66[1] = fRec66[0];
			fRec65[1] = fRec65[0];
			fRec64[1] = fRec64[0];
			fRec63[1] = fRec63[0];
			fRec62[1] = fRec62[0];
			fRec61[1] = fRec61[0];
			fRec60[1] = fRec60[0];
			fRec59[1] = fRec59[0];
			fRec58[1] = fRec58[0];
			fRec57[1] = fRec57[0];
			fRec56[1] = fRec56[0];
			fRec55[1] = fRec55[0];
			fRec54[1] = fRec54[0];
			fRec53[1] = fRec53[0];
			fRec52[1] = fRec52[0];
			fRec51[1] = fRec51[0];
			fRec50[1] = fRec50[0];
			fRec49[1] = fRec49[0];
			fRec48[1] = fRec48[0];
			fRec47[1] = fRec47[0];
			fRec46[1] = fRec46[0];
			fRec45[1] = fRec45[0];
			fRec44[1] = fRec44[0];
			fRec43[1] = fRec43[0];
			fRec40[1] = fRec40[0];
			fRec39[1] = fRec39[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFr_spring2()    { return new Fr_spring2(); }

class Fr_plate2 : public dsp {
 private:
	int IOTA0;
	float fVec0[128];
	float fRec20[2];
	float fVec1[256];
	float fRec18[2];
	float fVec2[512];
	float fRec16[2];
	float fVec3[512];
	float fRec14[2];
	float fVec4[512];
	int fSampleRate;
	int iConst3;
	float fConst5;
	int iConst6;
	float fConst7;
	float fRec12[2];
	float fVec5[2048];
	int iConst10;
	float fConst12;
	int iConst13;
	float fConst14;
	FAUSTFLOAT fHslider0;
	float fConst15;
	float fRec10[2];
	FAUSTFLOAT fHslider1;
	float fVec6[128];
	float fRec32[2];
	float fVec7[256];
	float fRec30[2];
	float fVec8[512];
	float fRec28[2];
	float fVec9[512];
	float fRec26[2];
	float fVec10[1024];
	int iConst18;
	float fConst20;
	int iConst21;
	float fConst22;
	float fRec24[2];
	float fVec11[2048];
	int iConst25;
	float fConst27;
	int iConst28;
	float fConst29;
	float fRec22[2];
	float fVec12[1024];
	int iConst32;
	float fConst34;
	int iConst35;
	float fConst36;
	float fRec36[2];
	float fVec13[4096];
	int iConst39;
	float fConst41;
	int iConst42;
	float fConst43;
	float fRec34[2];
	float fVec14[256];
	int iConst46;
	float fConst48;
	int iConst49;
	float fConst50;
	float fRec40[2];
	float fVec15[2048];
	int iConst53;
	float fConst55;
	int iConst56;
	float fConst57;
	float fRec38[2];
	float fVec16[2048];
	int iConst60;
	float fConst62;
	int iConst63;
	float fConst64;
	float fRec44[2];
	float fVec17[4096];
	int iConst67;
	float fConst69;
	int iConst70;
	float fConst71;
	float fRec42[2];
	float fVec18[2048];
	int iConst74;
	float fConst76;
	int iConst77;
	float fConst78;
	float fRec48[2];
	float fVec19[4096];
	int iConst81;
	float fConst83;
	int iConst84;
	float fConst85;
	float fRec46[2];
	float fVec20[1024];
	int iConst88;
	float fConst90;
	int iConst91;
	float fConst92;
	float fRec52[2];
	float fVec21[4096];
	int iConst95;
	float fConst97;
	int iConst98;
	float fConst99;
	float fRec50[2];
	float fVec22[2048];
	int iConst102;
	float fConst104;
	int iConst105;
	float fConst106;
	float fRec56[2];
	float fVec23[4096];
	int iConst109;
	float fConst111;
	int iConst112;
	float fConst113;
	float fRec54[2];
	float fRec2[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	FAUSTFLOAT fHslider2;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	float fRec58[2];
 public:
	Fr_plate2() {}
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
		float fConst1 = std::max<float>(0.0f, 0.001875f * fConst0 + -1.0f);
		int iConst2 = int(std::min<float>(4097.0f, fConst1));
		iConst3 = std::min<int>(4097, std::max<int>(0, iConst2 + 1));
		float fConst4 = std::floor(fConst1);
		fConst5 = fConst1 - fConst4;
		iConst6 = std::min<int>(4097, std::max<int>(0, iConst2));
		fConst7 = fConst4 + (1.0f - fConst1);
		float fConst8 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.00796646f * fConst0));
		int iConst9 = int(std::min<float>(65537.0f, fConst8));
		iConst10 = std::min<int>(65537, std::max<int>(0, iConst9 + 1));
		float fConst11 = std::floor(fConst8);
		fConst12 = fConst8 - fConst11;
		iConst13 = std::min<int>(65537, std::max<int>(0, iConst9));
		fConst14 = fConst11 + (1.0f - fConst8);
		fConst15 = 3.1415927f / fConst0;
		float fConst16 = std::max<float>(0.0f, 0.0029791666f * fConst0 + -1.0f);
		int iConst17 = int(std::min<float>(4097.0f, fConst16));
		iConst18 = std::min<int>(4097, std::max<int>(0, iConst17 + 1));
		float fConst19 = std::floor(fConst16);
		fConst20 = fConst16 - fConst19;
		iConst21 = std::min<int>(4097, std::max<int>(0, iConst17));
		fConst22 = fConst19 + (1.0f - fConst16);
		float fConst23 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.009215887f * fConst0));
		int iConst24 = int(std::min<float>(65537.0f, fConst23));
		iConst25 = std::min<int>(65537, std::max<int>(0, iConst24 + 1));
		float fConst26 = std::floor(fConst23);
		fConst27 = fConst23 - fConst26;
		iConst28 = std::min<int>(65537, std::max<int>(0, iConst24));
		fConst29 = fConst26 + (1.0f - fConst23);
		float fConst30 = std::max<float>(0.0f, 0.0051875f * fConst0 + -1.0f);
		int iConst31 = int(std::min<float>(4097.0f, fConst30));
		iConst32 = std::min<int>(4097, std::max<int>(0, iConst31 + 1));
		float fConst33 = std::floor(fConst30);
		fConst34 = fConst30 - fConst33;
		iConst35 = std::min<int>(4097, std::max<int>(0, iConst31));
		fConst36 = fConst33 + (1.0f - fConst30);
		float fConst37 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.012704317f * fConst0));
		int iConst38 = int(std::min<float>(65537.0f, fConst37));
		iConst39 = std::min<int>(65537, std::max<int>(0, iConst38 + 1));
		float fConst40 = std::floor(fConst37);
		fConst41 = fConst37 - fConst40;
		iConst42 = std::min<int>(65537, std::max<int>(0, iConst38));
		fConst43 = fConst40 + (1.0f - fConst37);
		float fConst44 = std::max<float>(0.0f, 0.00077083334f * fConst0 + -1.0f);
		int iConst45 = int(std::min<float>(4097.0f, fConst44));
		iConst46 = std::min<int>(4097, std::max<int>(0, iConst45 + 1));
		float fConst47 = std::floor(fConst44);
		fConst48 = fConst44 - fConst47;
		iConst49 = std::min<int>(4097, std::max<int>(0, iConst45));
		fConst50 = fConst47 + (1.0f - fConst44);
		float fConst51 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.006685f * fConst0));
		int iConst52 = int(std::min<float>(65537.0f, fConst51));
		iConst53 = std::min<int>(65537, std::max<int>(0, iConst52 + 1));
		float fConst54 = std::floor(fConst51);
		fConst55 = fConst51 - fConst54;
		iConst56 = std::min<int>(65537, std::max<int>(0, iConst52));
		fConst57 = fConst54 + (1.0f - fConst51);
		float fConst58 = std::max<float>(0.0f, 0.0073958333f * fConst0 + -1.0f);
		int iConst59 = int(std::min<float>(4097.0f, fConst58));
		iConst60 = std::min<int>(4097, std::max<int>(0, iConst59 + 1));
		float fConst61 = std::floor(fConst58);
		fConst62 = fConst58 - fConst61;
		iConst63 = std::min<int>(4097, std::max<int>(0, iConst59));
		fConst64 = fConst61 + (1.0f - fConst58);
		float fConst65 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.01751235f * fConst0));
		int iConst66 = int(std::min<float>(65537.0f, fConst65));
		iConst67 = std::min<int>(65537, std::max<int>(0, iConst66 + 1));
		float fConst68 = std::floor(fConst65);
		fConst69 = fConst65 - fConst68;
		iConst70 = std::min<int>(65537, std::max<int>(0, iConst66));
		fConst71 = fConst68 + (1.0f - fConst65);
		float fConst72 = std::max<float>(0.0f, 0.0062916665f * fConst0 + -1.0f);
		int iConst73 = int(std::min<float>(4097.0f, fConst72));
		iConst74 = std::min<int>(4097, std::max<int>(0, iConst73 + 1));
		float fConst75 = std::floor(fConst72);
		fConst76 = fConst72 - fConst75;
		iConst77 = std::min<int>(4097, std::max<int>(0, iConst73));
		fConst78 = fConst75 + (1.0f - fConst72);
		float fConst79 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.014696088f * fConst0));
		int iConst80 = int(std::min<float>(65537.0f, fConst79));
		iConst81 = std::min<int>(65537, std::max<int>(0, iConst80 + 1));
		float fConst82 = std::floor(fConst79);
		fConst83 = fConst79 - fConst82;
		iConst84 = std::min<int>(65537, std::max<int>(0, iConst80));
		fConst85 = fConst82 + (1.0f - fConst79);
		float fConst86 = std::max<float>(0.0f, 0.0040833335f * fConst0 + -1.0f);
		int iConst87 = int(std::min<float>(4097.0f, fConst86));
		iConst88 = std::min<int>(4097, std::max<int>(0, iConst87 + 1));
		float fConst89 = std::floor(fConst86);
		fConst90 = fConst86 - fConst89;
		iConst91 = std::min<int>(4097, std::max<int>(0, iConst87));
		fConst92 = fConst89 + (1.0f - fConst86);
		float fConst93 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.01098109f * fConst0));
		int iConst94 = int(std::min<float>(65537.0f, fConst93));
		iConst95 = std::min<int>(65537, std::max<int>(0, iConst94 + 1));
		float fConst96 = std::floor(fConst93);
		fConst97 = fConst93 - fConst96;
		iConst98 = std::min<int>(65537, std::max<int>(0, iConst94));
		fConst99 = fConst96 + (1.0f - fConst93);
		float fConst100 = std::max<float>(0.0f, 0.0085f * fConst0 + -1.0f);
		int iConst101 = int(std::min<float>(4097.0f, fConst100));
		iConst102 = std::min<int>(4097, std::max<int>(0, iConst101 + 1));
		float fConst103 = std::floor(fConst100);
		fConst104 = fConst100 - fConst103;
		iConst105 = std::min<int>(4097, std::max<int>(0, iConst101));
		fConst106 = fConst103 + (1.0f - fConst100);
		float fConst107 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.020259522f * fConst0));
		int iConst108 = int(std::min<float>(65537.0f, fConst107));
		iConst109 = std::min<int>(65537, std::max<int>(0, iConst108 + 1));
		float fConst110 = std::floor(fConst107);
		fConst111 = fConst107 - fConst110;
		iConst112 = std::min<int>(65537, std::max<int>(0, iConst108));
		fConst113 = fConst110 + (1.0f - fConst107);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(6.5e+03f);
		fHslider1 = FAUSTFLOAT(1.8f);
		fHslider2 = FAUSTFLOAT(1.5e+02f);
		fHslider3 = FAUSTFLOAT(0.35f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 128; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec20[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 256; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec18[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 512; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec16[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 512; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec14[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 512; l8 = l8 + 1) {
			fVec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec12[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2048; l10 = l10 + 1) {
			fVec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 128; l12 = l12 + 1) {
			fVec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec32[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 256; l14 = l14 + 1) {
			fVec7[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec30[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 512; l16 = l16 + 1) {
			fVec8[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec28[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 512; l18 = l18 + 1) {
			fVec9[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec26[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 1024; l20 = l20 + 1) {
			fVec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec24[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2048; l22 = l22 + 1) {
			fVec11[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec22[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 1024; l24 = l24 + 1) {
			fVec12[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec36[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 4096; l26 = l26 + 1) {
			fVec13[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec34[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 256; l28 = l28 + 1) {
			fVec14[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec40[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2048; l30 = l30 + 1) {
			fVec15[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec38[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2048; l32 = l32 + 1) {
			fVec16[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec44[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 4096; l34 = l34 + 1) {
			fVec17[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec42[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2048; l36 = l36 + 1) {
			fVec18[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec48[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 4096; l38 = l38 + 1) {
			fVec19[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec46[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 1024; l40 = l40 + 1) {
			fVec20[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec52[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 4096; l42 = l42 + 1) {
			fVec21[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec50[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2048; l44 = l44 + 1) {
			fVec22[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec56[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 4096; l46 = l46 + 1) {
			fVec23[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec54[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec2[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec3[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec4[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec5[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec6[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec7[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec8[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec9[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec0[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec58[l57] = 0.0f;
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
	virtual Fr_plate2* clone() {
		return new Fr_plate2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider3, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider1, FAUSTFLOAT(1.8f), FAUSTFLOAT(0.3f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0077f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Damping", &fHslider0, FAUSTFLOAT(6.5e+03f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(14.5f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Low cut", &fHslider2, FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(0.57f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst15 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 + 1.0f));
		float fSlow2 = 2.0f * fSlow1;
		float fSlow3 = float(fHslider1);
		float fSlow4 = std::pow(0.001f, 0.00796646f / fSlow3);
		float fSlow5 = std::pow(0.001f, 0.009215887f / fSlow3);
		float fSlow6 = std::pow(0.001f, 0.012704317f / fSlow3);
		float fSlow7 = std::pow(0.001f, 0.006685f / fSlow3);
		float fSlow8 = std::pow(0.001f, 0.01751235f / fSlow3);
		float fSlow9 = std::pow(0.001f, 0.014696088f / fSlow3);
		float fSlow10 = std::pow(0.001f, 0.01098109f / fSlow3);
		float fSlow11 = std::pow(0.001f, 0.020259522f / fSlow3);
		float fSlow12 = std::tan(std::max<float>(0.0f, std::min<float>(fConst15 * float(fHslider2), 1.5676547f)));
		float fSlow13 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow12 + 1.0f));
		float fSlow14 = 2.0f * fSlow12 * fSlow13;
		float fSlow15 = float(fHslider3);
		float fSlow16 = 1.0f - fSlow15;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = fTemp0 - 0.7f * fRec20[1];
			fVec0[IOTA0 & 127] = fTemp1;
			fRec20[0] = fVec0[(IOTA0 - 112) & 127];
			float fRec21 = 0.7f * fTemp1;
			float fTemp2 = fRec21 + fRec20[1] - 0.7f * fRec18[1];
			fVec1[IOTA0 & 255] = fTemp2;
			fRec18[0] = fVec1[(IOTA0 - 209) & 255];
			float fRec19 = 0.7f * fTemp2;
			float fTemp3 = fRec19 + fRec18[1] - 0.7f * fRec16[1];
			fVec2[IOTA0 & 511] = fTemp3;
			fRec16[0] = fVec2[(IOTA0 - 306) & 511];
			float fRec17 = 0.7f * fTemp3;
			float fTemp4 = fRec17 + fRec16[1] - 0.7f * fRec14[1];
			fVec3[IOTA0 & 511] = fTemp4;
			fRec14[0] = fVec3[(IOTA0 - 403) & 511];
			float fRec15 = 0.7f * fTemp4;
			float fTemp5 = fRec15 + fRec14[1];
			float fTemp6 = fTemp5 - 0.6f * fRec12[1];
			fVec4[IOTA0 & 511] = fTemp6;
			fRec12[0] = fConst7 * fVec4[(IOTA0 - iConst6) & 511] + fConst5 * fVec4[(IOTA0 - iConst3) & 511];
			float fRec13 = 0.6f * fTemp6;
			float fTemp7 = fRec12[1] + fRec13 + fRec3[1];
			fVec5[IOTA0 & 2047] = fTemp7;
			float fTemp8 = fConst14 * fVec5[(IOTA0 - iConst13) & 2047] + fConst12 * fVec5[(IOTA0 - iConst10) & 2047] - fRec10[1];
			fRec10[0] = fRec10[1] + fSlow2 * fTemp8;
			float fRec11 = fRec10[1] + fSlow1 * fTemp8;
			float fTemp9 = fSlow4 * fRec11;
			float fTemp10 = float(input0[i0]);
			float fTemp11 = fTemp10 - 0.7f * fRec32[1];
			fVec6[IOTA0 & 127] = fTemp11;
			fRec32[0] = fVec6[(IOTA0 - 112) & 127];
			float fRec33 = 0.7f * fTemp11;
			float fTemp12 = fRec33 + fRec32[1] - 0.7f * fRec30[1];
			fVec7[IOTA0 & 255] = fTemp12;
			fRec30[0] = fVec7[(IOTA0 - 209) & 255];
			float fRec31 = 0.7f * fTemp12;
			float fTemp13 = fRec31 + fRec30[1] - 0.7f * fRec28[1];
			fVec8[IOTA0 & 511] = fTemp13;
			fRec28[0] = fVec8[(IOTA0 - 306) & 511];
			float fRec29 = 0.7f * fTemp13;
			float fTemp14 = fRec29 + fRec28[1] - 0.7f * fRec26[1];
			fVec9[IOTA0 & 511] = fTemp14;
			fRec26[0] = fVec9[(IOTA0 - 403) & 511];
			float fRec27 = 0.7f * fTemp14;
			float fTemp15 = fRec27 + fRec26[1];
			float fTemp16 = fTemp15 - 0.6f * fRec24[1];
			fVec10[IOTA0 & 1023] = fTemp16;
			fRec24[0] = fConst22 * fVec10[(IOTA0 - iConst21) & 1023] + fConst20 * fVec10[(IOTA0 - iConst18) & 1023];
			float fRec25 = 0.6f * fTemp16;
			float fTemp17 = fRec24[1] + fRec25 + fRec4[1];
			fVec11[IOTA0 & 2047] = fTemp17;
			float fTemp18 = fConst29 * fVec11[(IOTA0 - iConst28) & 2047] + fConst27 * fVec11[(IOTA0 - iConst25) & 2047] - fRec22[1];
			fRec22[0] = fRec22[1] + fSlow2 * fTemp18;
			float fRec23 = fRec22[1] + fSlow1 * fTemp18;
			float fTemp19 = fSlow5 * fRec23;
			float fTemp20 = fTemp15 - 0.6f * fRec36[1];
			fVec12[IOTA0 & 1023] = fTemp20;
			fRec36[0] = fConst36 * fVec12[(IOTA0 - iConst35) & 1023] + fConst34 * fVec12[(IOTA0 - iConst32) & 1023];
			float fRec37 = 0.6f * fTemp20;
			float fTemp21 = fRec36[1] + fRec37 + fRec6[1];
			fVec13[IOTA0 & 4095] = fTemp21;
			float fTemp22 = fConst43 * fVec13[(IOTA0 - iConst42) & 4095] + fConst41 * fVec13[(IOTA0 - iConst39) & 4095] - fRec34[1];
			fRec34[0] = fRec34[1] + fSlow2 * fTemp22;
			float fRec35 = fRec34[1] + fSlow1 * fTemp22;
			float fTemp23 = fSlow6 * fRec35;
			float fTemp24 = fTemp15 - 0.6f * fRec40[1];
			fVec14[IOTA0 & 255] = fTemp24;
			fRec40[0] = fConst50 * fVec14[(IOTA0 - iConst49) & 255] + fConst48 * fVec14[(IOTA0 - iConst46) & 255];
			float fRec41 = 0.6f * fTemp24;
			float fTemp25 = fRec40[1] + fRec41 + fRec2[1];
			fVec15[IOTA0 & 2047] = fTemp25;
			float fTemp26 = fConst57 * fVec15[(IOTA0 - iConst56) & 2047] + fConst55 * fVec15[(IOTA0 - iConst53) & 2047] - fRec38[1];
			fRec38[0] = fRec38[1] + fSlow2 * fTemp26;
			float fRec39 = fRec38[1] + fSlow1 * fTemp26;
			float fTemp27 = fSlow7 * fRec39;
			float fTemp28 = fTemp27 + fTemp23;
			float fTemp29 = fTemp15 - 0.6f * fRec44[1];
			fVec16[IOTA0 & 2047] = fTemp29;
			fRec44[0] = fConst64 * fVec16[(IOTA0 - iConst63) & 2047] + fConst62 * fVec16[(IOTA0 - iConst60) & 2047];
			float fRec45 = 0.6f * fTemp29;
			float fTemp30 = fRec44[1] + fRec45 + fRec8[1];
			fVec17[IOTA0 & 4095] = fTemp30;
			float fTemp31 = fConst71 * fVec17[(IOTA0 - iConst70) & 4095] + fConst69 * fVec17[(IOTA0 - iConst67) & 4095] - fRec42[1];
			fRec42[0] = fRec42[1] + fSlow2 * fTemp31;
			float fRec43 = fRec42[1] + fSlow1 * fTemp31;
			float fTemp32 = fSlow8 * fRec43;
			float fTemp33 = fTemp32 + fTemp28 + fTemp19;
			float fTemp34 = fTemp5 - 0.6f * fRec48[1];
			fVec18[IOTA0 & 2047] = fTemp34;
			fRec48[0] = fConst78 * fVec18[(IOTA0 - iConst77) & 2047] + fConst76 * fVec18[(IOTA0 - iConst74) & 2047];
			float fRec49 = 0.6f * fTemp34;
			float fTemp35 = fRec48[1] + fRec49 + fRec7[1];
			fVec19[IOTA0 & 4095] = fTemp35;
			float fTemp36 = fConst85 * fVec19[(IOTA0 - iConst84) & 4095] + fConst83 * fVec19[(IOTA0 - iConst81) & 4095] - fRec46[1];
			fRec46[0] = fRec46[1] + fSlow2 * fTemp36;
			float fRec47 = fRec46[1] + fSlow1 * fTemp36;
			float fTemp37 = fSlow9 * fRec47;
			float fTemp38 = fTemp5 - 0.6f * fRec52[1];
			fVec20[IOTA0 & 1023] = fTemp38;
			fRec52[0] = fConst92 * fVec20[(IOTA0 - iConst91) & 1023] + fConst90 * fVec20[(IOTA0 - iConst88) & 1023];
			float fRec53 = 0.6f * fTemp38;
			float fTemp39 = fRec52[1] + fRec53 + fRec5[1];
			fVec21[IOTA0 & 4095] = fTemp39;
			float fTemp40 = fConst99 * fVec21[(IOTA0 - iConst98) & 4095] + fConst97 * fVec21[(IOTA0 - iConst95) & 4095] - fRec50[1];
			fRec50[0] = fRec50[1] + fSlow2 * fTemp40;
			float fRec51 = fRec50[1] + fSlow1 * fTemp40;
			float fTemp41 = fSlow10 * fRec51;
			float fTemp42 = fTemp5 - 0.6f * fRec56[1];
			fVec22[IOTA0 & 2047] = fTemp42;
			fRec56[0] = fConst106 * fVec22[(IOTA0 - iConst105) & 2047] + fConst104 * fVec22[(IOTA0 - iConst102) & 2047];
			float fRec57 = 0.6f * fTemp42;
			float fTemp43 = fRec56[1] + fRec57 + fRec9[1];
			fVec23[IOTA0 & 4095] = fTemp43;
			float fTemp44 = fConst113 * fVec23[(IOTA0 - iConst112) & 4095] + fConst111 * fVec23[(IOTA0 - iConst109) & 4095] - fRec54[1];
			fRec54[0] = fRec54[1] + fSlow2 * fTemp44;
			float fRec55 = fRec54[1] + fSlow1 * fTemp44;
			float fTemp45 = fSlow11 * fRec55;
			fRec2[0] = 0.35355338f * (fTemp45 + fTemp41 + fTemp37 + fTemp33 + fTemp9);
			fRec3[0] = 0.35355338f * (fTemp33 - (fTemp45 + fTemp9 + fTemp37 + fTemp41));
			float fTemp46 = fTemp19 + fTemp32;
			fRec4[0] = 0.35355338f * (fTemp37 + fTemp28 + fTemp9 - (fTemp45 + fTemp46 + fTemp41));
			fRec5[0] = 0.35355338f * (fTemp45 + fTemp28 + fTemp41 - (fTemp37 + fTemp46 + fTemp9));
			float fTemp47 = fTemp23 + fTemp32;
			float fTemp48 = fTemp27 + fTemp19;
			fRec6[0] = 0.35355338f * (fTemp41 + fTemp9 + fTemp48 - (fTemp45 + fTemp37 + fTemp47));
			fRec7[0] = 0.35355338f * (fTemp45 + fTemp37 + fTemp48 - (fTemp41 + fTemp9 + fTemp47));
			float fTemp49 = fTemp23 + fTemp19;
			float fTemp50 = fTemp27 + fTemp32;
			fRec8[0] = 0.35355338f * (fTemp45 + fTemp9 + fTemp50 - (fTemp41 + fTemp37 + fTemp49));
			fRec9[0] = 0.35355338f * (fTemp41 + fTemp37 + fTemp50 - (fTemp45 + fTemp9 + fTemp49));
			float fTemp51 = fRec2[0] + fRec4[0] + fRec6[0] + fRec8[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow14 * fTemp51;
			float fRec1 = fSlow13 * fTemp51;
			output0[i0] = FAUSTFLOAT(fSlow16 * fTemp10 + fSlow15 * fRec1);
			float fTemp52 = fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0] - fRec58[1];
			fRec58[0] = fRec58[1] + fSlow14 * fTemp52;
			float fRec59 = fSlow13 * fTemp52;
			output1[i0] = FAUSTFLOAT(fSlow16 * fTemp0 + fSlow15 * fRec59);
			IOTA0 = IOTA0 + 1;
			fRec20[1] = fRec20[0];
			fRec18[1] = fRec18[0];
			fRec16[1] = fRec16[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
			fRec10[1] = fRec10[0];
			fRec32[1] = fRec32[0];
			fRec30[1] = fRec30[0];
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec22[1] = fRec22[0];
			fRec36[1] = fRec36[0];
			fRec34[1] = fRec34[0];
			fRec40[1] = fRec40[0];
			fRec38[1] = fRec38[0];
			fRec44[1] = fRec44[0];
			fRec42[1] = fRec42[0];
			fRec48[1] = fRec48[0];
			fRec46[1] = fRec46[0];
			fRec52[1] = fRec52[0];
			fRec50[1] = fRec50[0];
			fRec56[1] = fRec56[0];
			fRec54[1] = fRec54[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec0[1] = fRec0[0];
			fRec58[1] = fRec58[0];
		}
	}
};
dsp* makeFr_plate2()    { return new Fr_plate2(); }

class Fr_cloudbank : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int IOTA0;
	float fVec0[1024];
	FAUSTFLOAT fHslider1;
	float fRec20[2];
	float fVec1[1024];
	float fRec18[2];
	float fVec2[2048];
	float fRec16[2];
	float fVec3[2048];
	float fRec14[2];
	float fVec4[4096];
	float fRec12[2];
	float fVec5[8192];
	float fRec10[2];
	float fVec6[8192];
	float fRec8[2];
	float fVec7[16384];
	float fRec6[2];
	float fVec8[16384];
	float fRec4[2];
	float fVec9[16384];
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	int fSampleRate;
	float fConst0;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	float fVec10[1024];
	float fRec42[2];
	float fVec11[1024];
	float fRec40[2];
	float fVec12[2048];
	float fRec38[2];
	float fVec13[2048];
	float fRec36[2];
	float fVec14[4096];
	float fRec34[2];
	float fVec15[8192];
	float fRec32[2];
	float fVec16[8192];
	float fRec30[2];
	float fVec17[16384];
	float fRec28[2];
	float fVec18[16384];
	float fRec26[2];
	float fVec19[16384];
	float fRec24[2];
	float fRec22[2];
 public:
	Fr_cloudbank() {}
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
		fHslider0 = FAUSTFLOAT(0.7f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(8e+03f);
		fHslider3 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 1024; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec20[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 1024; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec18[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2048; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec16[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2048; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec14[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 4096; l8 = l8 + 1) {
			fVec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec12[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 8192; l10 = l10 + 1) {
			fVec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 8192; l12 = l12 + 1) {
			fVec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec8[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 16384; l14 = l14 + 1) {
			fVec7[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec6[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 16384; l16 = l16 + 1) {
			fVec8[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec4[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 16384; l18 = l18 + 1) {
			fVec9[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec2[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec0[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 1024; l21 = l21 + 1) {
			fVec10[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec42[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 1024; l23 = l23 + 1) {
			fVec11[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec40[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2048; l25 = l25 + 1) {
			fVec12[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec38[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2048; l27 = l27 + 1) {
			fVec13[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec36[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 4096; l29 = l29 + 1) {
			fVec14[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec34[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 8192; l31 = l31 + 1) {
			fVec15[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec32[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 8192; l33 = l33 + 1) {
			fVec16[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec30[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 16384; l35 = l35 + 1) {
			fVec17[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec28[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 16384; l37 = l37 + 1) {
			fVec18[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec26[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 16384; l39 = l39 + 1) {
			fVec19[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec24[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec22[l41] = 0.0f;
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
	virtual Fr_cloudbank* clone() {
		return new Fr_cloudbank();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Size", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(1.4f), FAUSTFLOAT(0.0011f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Blur", &fHslider0, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.85f), FAUSTFLOAT(0.00065f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(8e+03f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(15.2f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		int iSlow2 = std::max<int>(0, int(397.0f * fSlow1) + -1);
		int iSlow3 = std::min<int>(16385, iSlow2);
		int iSlow4 = std::min<int>(16385, std::max<int>(0, iSlow3 + 1));
		float fSlow5 = float(iSlow2);
		float fSlow6 = std::floor(fSlow5);
		float fSlow7 = fSlow5 - fSlow6;
		int iSlow8 = std::min<int>(16385, std::max<int>(0, iSlow3));
		float fSlow9 = fSlow6 + (1.0f - fSlow5);
		int iSlow10 = std::max<int>(0, int(5.1e+02f * fSlow1) + -1);
		int iSlow11 = std::min<int>(16385, iSlow10);
		int iSlow12 = std::min<int>(16385, std::max<int>(0, iSlow11 + 1));
		float fSlow13 = float(iSlow10);
		float fSlow14 = std::floor(fSlow13);
		float fSlow15 = fSlow13 - fSlow14;
		int iSlow16 = std::min<int>(16385, std::max<int>(0, iSlow11));
		float fSlow17 = fSlow14 + (1.0f - fSlow13);
		int iSlow18 = std::max<int>(0, int(849.0f * fSlow1) + -1);
		int iSlow19 = std::min<int>(16385, iSlow18);
		int iSlow20 = std::min<int>(16385, std::max<int>(0, iSlow19 + 1));
		float fSlow21 = float(iSlow18);
		float fSlow22 = std::floor(fSlow21);
		float fSlow23 = fSlow21 - fSlow22;
		int iSlow24 = std::min<int>(16385, std::max<int>(0, iSlow19));
		float fSlow25 = fSlow22 + (1.0f - fSlow21);
		int iSlow26 = std::max<int>(0, int(1414.0f * fSlow1) + -1);
		int iSlow27 = std::min<int>(16385, iSlow26);
		int iSlow28 = std::min<int>(16385, std::max<int>(0, iSlow27 + 1));
		float fSlow29 = float(iSlow26);
		float fSlow30 = std::floor(fSlow29);
		float fSlow31 = fSlow29 - fSlow30;
		int iSlow32 = std::min<int>(16385, std::max<int>(0, iSlow27));
		float fSlow33 = fSlow30 + (1.0f - fSlow29);
		int iSlow34 = std::max<int>(0, int(2205.0f * fSlow1) + -1);
		int iSlow35 = std::min<int>(16385, iSlow34);
		int iSlow36 = std::min<int>(16385, std::max<int>(0, iSlow35 + 1));
		float fSlow37 = float(iSlow34);
		float fSlow38 = std::floor(fSlow37);
		float fSlow39 = fSlow37 - fSlow38;
		int iSlow40 = std::min<int>(16385, std::max<int>(0, iSlow35));
		float fSlow41 = fSlow38 + (1.0f - fSlow37);
		int iSlow42 = std::max<int>(0, int(3222.0f * fSlow1) + -1);
		int iSlow43 = std::min<int>(16385, iSlow42);
		int iSlow44 = std::min<int>(16385, std::max<int>(0, iSlow43 + 1));
		float fSlow45 = float(iSlow42);
		float fSlow46 = std::floor(fSlow45);
		float fSlow47 = fSlow45 - fSlow46;
		int iSlow48 = std::min<int>(16385, std::max<int>(0, iSlow43));
		float fSlow49 = fSlow46 + (1.0f - fSlow45);
		int iSlow50 = std::max<int>(0, int(4465.0f * fSlow1) + -1);
		int iSlow51 = std::min<int>(16385, iSlow50);
		int iSlow52 = std::min<int>(16385, std::max<int>(0, iSlow51 + 1));
		float fSlow53 = float(iSlow50);
		float fSlow54 = std::floor(fSlow53);
		float fSlow55 = fSlow53 - fSlow54;
		int iSlow56 = std::min<int>(16385, std::max<int>(0, iSlow51));
		float fSlow57 = fSlow54 + (1.0f - fSlow53);
		int iSlow58 = std::max<int>(0, int(5934.0f * fSlow1) + -1);
		int iSlow59 = std::min<int>(16385, iSlow58);
		int iSlow60 = std::min<int>(16385, std::max<int>(0, iSlow59 + 1));
		float fSlow61 = float(iSlow58);
		float fSlow62 = std::floor(fSlow61);
		float fSlow63 = fSlow61 - fSlow62;
		int iSlow64 = std::min<int>(16385, std::max<int>(0, iSlow59));
		float fSlow65 = fSlow62 + (1.0f - fSlow61);
		int iSlow66 = std::max<int>(0, int(7629.0f * fSlow1) + -1);
		int iSlow67 = std::min<int>(16385, iSlow66);
		int iSlow68 = std::min<int>(16385, std::max<int>(0, iSlow67 + 1));
		float fSlow69 = float(iSlow66);
		float fSlow70 = std::floor(fSlow69);
		float fSlow71 = fSlow69 - fSlow70;
		int iSlow72 = std::min<int>(16385, std::max<int>(0, iSlow67));
		float fSlow73 = fSlow70 + (1.0f - fSlow69);
		int iSlow74 = std::max<int>(0, int(9.55e+03f * fSlow1) + -1);
		int iSlow75 = std::min<int>(16385, iSlow74);
		int iSlow76 = std::min<int>(16385, std::max<int>(0, iSlow75 + 1));
		float fSlow77 = float(iSlow74);
		float fSlow78 = std::floor(fSlow77);
		float fSlow79 = fSlow77 - fSlow78;
		int iSlow80 = std::min<int>(16385, std::max<int>(0, iSlow75));
		float fSlow81 = fSlow78 + (1.0f - fSlow77);
		float fSlow82 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider2), 1.5676547f)));
		float fSlow83 = fSlow82 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow82 + 1.0f));
		float fSlow84 = 2.0f * fSlow83;
		float fSlow85 = float(fHslider3);
		float fSlow86 = 1.0f - fSlow85;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - fSlow0 * fRec20[1];
			fVec0[IOTA0 & 1023] = fTemp1;
			fRec20[0] = fSlow9 * fVec0[(IOTA0 - iSlow8) & 1023] + fSlow7 * fVec0[(IOTA0 - iSlow4) & 1023];
			float fRec21 = fSlow0 * fTemp1;
			float fTemp2 = fRec21 + fRec20[1] - fSlow0 * fRec18[1];
			fVec1[IOTA0 & 1023] = fTemp2;
			fRec18[0] = fSlow17 * fVec1[(IOTA0 - iSlow16) & 1023] + fSlow15 * fVec1[(IOTA0 - iSlow12) & 1023];
			float fRec19 = fSlow0 * fTemp2;
			float fTemp3 = fRec19 + fRec18[1] - fSlow0 * fRec16[1];
			fVec2[IOTA0 & 2047] = fTemp3;
			fRec16[0] = fSlow25 * fVec2[(IOTA0 - iSlow24) & 2047] + fSlow23 * fVec2[(IOTA0 - iSlow20) & 2047];
			float fRec17 = fSlow0 * fTemp3;
			float fTemp4 = fRec17 + fRec16[1] - fSlow0 * fRec14[1];
			fVec3[IOTA0 & 2047] = fTemp4;
			fRec14[0] = fSlow33 * fVec3[(IOTA0 - iSlow32) & 2047] + fSlow31 * fVec3[(IOTA0 - iSlow28) & 2047];
			float fRec15 = fSlow0 * fTemp4;
			float fTemp5 = fRec15 + fRec14[1] - fSlow0 * fRec12[1];
			fVec4[IOTA0 & 4095] = fTemp5;
			fRec12[0] = fSlow41 * fVec4[(IOTA0 - iSlow40) & 4095] + fSlow39 * fVec4[(IOTA0 - iSlow36) & 4095];
			float fRec13 = fSlow0 * fTemp5;
			float fTemp6 = fRec13 + fRec12[1] - fSlow0 * fRec10[1];
			fVec5[IOTA0 & 8191] = fTemp6;
			fRec10[0] = fSlow49 * fVec5[(IOTA0 - iSlow48) & 8191] + fSlow47 * fVec5[(IOTA0 - iSlow44) & 8191];
			float fRec11 = fSlow0 * fTemp6;
			float fTemp7 = fRec11 + fRec10[1] - fSlow0 * fRec8[1];
			fVec6[IOTA0 & 8191] = fTemp7;
			fRec8[0] = fSlow57 * fVec6[(IOTA0 - iSlow56) & 8191] + fSlow55 * fVec6[(IOTA0 - iSlow52) & 8191];
			float fRec9 = fSlow0 * fTemp7;
			float fTemp8 = fRec9 + fRec8[1] - fSlow0 * fRec6[1];
			fVec7[IOTA0 & 16383] = fTemp8;
			fRec6[0] = fSlow65 * fVec7[(IOTA0 - iSlow64) & 16383] + fSlow63 * fVec7[(IOTA0 - iSlow60) & 16383];
			float fRec7 = fSlow0 * fTemp8;
			float fTemp9 = fRec7 + fRec6[1] - fSlow0 * fRec4[1];
			fVec8[IOTA0 & 16383] = fTemp9;
			fRec4[0] = fSlow73 * fVec8[(IOTA0 - iSlow72) & 16383] + fSlow71 * fVec8[(IOTA0 - iSlow68) & 16383];
			float fRec5 = fSlow0 * fTemp9;
			float fTemp10 = fRec5 + fRec4[1] - fSlow0 * fRec2[1];
			fVec9[IOTA0 & 16383] = fTemp10;
			fRec2[0] = fSlow81 * fVec9[(IOTA0 - iSlow80) & 16383] + fSlow79 * fVec9[(IOTA0 - iSlow76) & 16383];
			float fRec3 = fSlow0 * fTemp10;
			float fTemp11 = fRec3 + fRec2[1] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow84 * fTemp11;
			float fRec1 = fRec0[1] + fSlow83 * fTemp11;
			output0[i0] = FAUSTFLOAT(fSlow86 * fTemp0 + fSlow85 * fRec1);
			float fTemp12 = float(input1[i0]);
			float fTemp13 = fTemp12 - fSlow0 * fRec42[1];
			fVec10[IOTA0 & 1023] = fTemp13;
			fRec42[0] = fSlow9 * fVec10[(IOTA0 - iSlow8) & 1023] + fSlow7 * fVec10[(IOTA0 - iSlow4) & 1023];
			float fRec43 = fSlow0 * fTemp13;
			float fTemp14 = fRec43 + fRec42[1] - fSlow0 * fRec40[1];
			fVec11[IOTA0 & 1023] = fTemp14;
			fRec40[0] = fSlow17 * fVec11[(IOTA0 - iSlow16) & 1023] + fSlow15 * fVec11[(IOTA0 - iSlow12) & 1023];
			float fRec41 = fSlow0 * fTemp14;
			float fTemp15 = fRec41 + fRec40[1] - fSlow0 * fRec38[1];
			fVec12[IOTA0 & 2047] = fTemp15;
			fRec38[0] = fSlow25 * fVec12[(IOTA0 - iSlow24) & 2047] + fSlow23 * fVec12[(IOTA0 - iSlow20) & 2047];
			float fRec39 = fSlow0 * fTemp15;
			float fTemp16 = fRec39 + fRec38[1] - fSlow0 * fRec36[1];
			fVec13[IOTA0 & 2047] = fTemp16;
			fRec36[0] = fSlow33 * fVec13[(IOTA0 - iSlow32) & 2047] + fSlow31 * fVec13[(IOTA0 - iSlow28) & 2047];
			float fRec37 = fSlow0 * fTemp16;
			float fTemp17 = fRec37 + fRec36[1] - fSlow0 * fRec34[1];
			fVec14[IOTA0 & 4095] = fTemp17;
			fRec34[0] = fSlow41 * fVec14[(IOTA0 - iSlow40) & 4095] + fSlow39 * fVec14[(IOTA0 - iSlow36) & 4095];
			float fRec35 = fSlow0 * fTemp17;
			float fTemp18 = fRec35 + fRec34[1] - fSlow0 * fRec32[1];
			fVec15[IOTA0 & 8191] = fTemp18;
			fRec32[0] = fSlow49 * fVec15[(IOTA0 - iSlow48) & 8191] + fSlow47 * fVec15[(IOTA0 - iSlow44) & 8191];
			float fRec33 = fSlow0 * fTemp18;
			float fTemp19 = fRec33 + fRec32[1] - fSlow0 * fRec30[1];
			fVec16[IOTA0 & 8191] = fTemp19;
			fRec30[0] = fSlow57 * fVec16[(IOTA0 - iSlow56) & 8191] + fSlow55 * fVec16[(IOTA0 - iSlow52) & 8191];
			float fRec31 = fSlow0 * fTemp19;
			float fTemp20 = fRec31 + fRec30[1] - fSlow0 * fRec28[1];
			fVec17[IOTA0 & 16383] = fTemp20;
			fRec28[0] = fSlow65 * fVec17[(IOTA0 - iSlow64) & 16383] + fSlow63 * fVec17[(IOTA0 - iSlow60) & 16383];
			float fRec29 = fSlow0 * fTemp20;
			float fTemp21 = fRec29 + fRec28[1] - fSlow0 * fRec26[1];
			fVec18[IOTA0 & 16383] = fTemp21;
			fRec26[0] = fSlow73 * fVec18[(IOTA0 - iSlow72) & 16383] + fSlow71 * fVec18[(IOTA0 - iSlow68) & 16383];
			float fRec27 = fSlow0 * fTemp21;
			float fTemp22 = fRec27 + fRec26[1] - fSlow0 * fRec24[1];
			fVec19[IOTA0 & 16383] = fTemp22;
			fRec24[0] = fSlow81 * fVec19[(IOTA0 - iSlow80) & 16383] + fSlow79 * fVec19[(IOTA0 - iSlow76) & 16383];
			float fRec25 = fSlow0 * fTemp22;
			float fTemp23 = fRec25 + fRec24[1] - fRec22[1];
			fRec22[0] = fRec22[1] + fSlow84 * fTemp23;
			float fRec23 = fRec22[1] + fSlow83 * fTemp23;
			output1[i0] = FAUSTFLOAT(fSlow86 * fTemp12 + fSlow85 * fRec23);
			IOTA0 = IOTA0 + 1;
			fRec20[1] = fRec20[0];
			fRec18[1] = fRec18[0];
			fRec16[1] = fRec16[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
			fRec10[1] = fRec10[0];
			fRec8[1] = fRec8[0];
			fRec6[1] = fRec6[0];
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec42[1] = fRec42[0];
			fRec40[1] = fRec40[0];
			fRec38[1] = fRec38[0];
			fRec36[1] = fRec36[0];
			fRec34[1] = fRec34[0];
			fRec32[1] = fRec32[0];
			fRec30[1] = fRec30[0];
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec22[1] = fRec22[0];
		}
	}
};
dsp* makeFr_cloudbank()    { return new Fr_cloudbank(); }

static float Fr_stairs_faustpower2_f(float value) {
	return value * value;
}
class Fr_stairs : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider1;
	int IOTA0;
	float fVec0[16384];
	int iConst6;
	float fConst7;
	FAUSTFLOAT fHslider2;
	float fConst8;
	float fConst9;
	float fRec2[2];
	float fRec3[2];
	float fRec0[2];
	float fVec1[32768];
	float fConst10;
	float fRec5[2];
	float fRec6[2];
	float fRec1[2];
	FAUSTFLOAT fHslider3;
 public:
	Fr_stairs() {}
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
		fConst2 = 2.0f * fConst0;
		fConst3 = 2.0f * fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(785.3982f / fConst0, 1.5676547f)));
		fConst4 = 0.5f / fConst0;
		float fConst5 = 0.5f * fConst0;
		iConst6 = int(fConst5) + 1;
		fConst7 = float(iConst6);
		fConst8 = fConst5 + -2.0f;
		fConst9 = 1.0f / fConst0;
		fConst10 = 1.31f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5e+03f);
		fHslider1 = FAUSTFLOAT(0.75f);
		fHslider2 = FAUSTFLOAT(0.031f);
		fHslider3 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 16384; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 32768; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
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
	virtual Fr_stairs* clone() {
		return new Fr_stairs();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(5e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(10.8f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Flutter", &fHslider1, FAUSTFLOAT(0.75f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.93f), FAUSTFLOAT(0.00093f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Height", &fHslider2, FAUSTFLOAT(0.031f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.08f), FAUSTFLOAT(7e-05f));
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
		float fSlow3 = Fr_stairs_faustpower2_f(fSlow2);
		float fSlow4 = std::max<float>(std::max<float>(0.0f, fSlow1 - fSlow3 / std::max<float>(fSlow1, 1.1754944e-38f)), 0.0005f * fSlow2);
		float fSlow5 = fSlow4 + fConst4 * fSlow3;
		float fSlow6 = float(fHslider1);
		float fSlow7 = float(fHslider2);
		float fSlow8 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow7, fConst8));
		int iSlow9 = int(std::min<float>(fConst7, fSlow8));
		int iSlow10 = std::min<int>(iConst6, std::max<int>(0, iSlow9 + 1));
		float fSlow11 = std::floor(fSlow8);
		float fSlow12 = fSlow8 - fSlow11;
		int iSlow13 = std::min<int>(iConst6, std::max<int>(0, iSlow9));
		float fSlow14 = fSlow11 + (1.0f - fSlow8);
		float fSlow15 = std::max<float>(1.1754944e-38f, std::max<float>(fSlow2, fSlow4));
		float fSlow16 = 1.0f / fSlow15;
		float fSlow17 = fConst4 * fSlow5 + 1.0f;
		float fSlow18 = fSlow15 / fSlow17;
		float fSlow19 = fConst9 * fSlow18;
		float fSlow20 = fConst4 * fSlow18;
		float fSlow21 = fSlow3 / fSlow15;
		float fSlow22 = fConst9 * fSlow21;
		float fSlow23 = std::max<float>(0.0f, std::min<float>(fConst10 * fSlow7, fConst8));
		int iSlow24 = int(std::min<float>(fConst7, fSlow23));
		int iSlow25 = std::min<int>(iConst6, std::max<int>(0, iSlow24 + 1));
		float fSlow26 = std::floor(fSlow23);
		float fSlow27 = fSlow23 - fSlow26;
		int iSlow28 = std::min<int>(iConst6, std::max<int>(0, iSlow24));
		float fSlow29 = fSlow26 + (1.0f - fSlow23);
		float fSlow30 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = fTemp0 + fSlow6 * fRec1[1];
			fVec0[IOTA0 & 16383] = fTemp1;
			float fTemp2 = fSlow16 * (fSlow4 * (fSlow14 * fVec0[(IOTA0 - iSlow13) & 16383] + fSlow12 * fVec0[(IOTA0 - iSlow10) & 16383]) - fSlow5 * fRec2[1]) - fRec3[1];
			fRec2[0] = fRec2[1] + fSlow19 * fTemp2;
			float fTemp3 = fRec2[1] + fSlow20 * fTemp2;
			fRec3[0] = fRec3[1] + fSlow22 * fTemp3;
			float fRec4 = fTemp3;
			fRec0[0] = fRec4;
			float fTemp4 = float(input0[i0]);
			float fTemp5 = fTemp4 + fSlow6 * fRec0[1];
			fVec1[IOTA0 & 32767] = fTemp5;
			float fTemp6 = fSlow16 * (fSlow4 * (fSlow29 * fVec1[(IOTA0 - iSlow28) & 32767] + fSlow27 * fVec1[(IOTA0 - iSlow25) & 32767]) - fSlow5 * fRec5[1]) - fRec6[1];
			fRec5[0] = fRec5[1] + fSlow19 * fTemp6;
			float fTemp7 = fRec5[1] + fSlow20 * fTemp6;
			fRec6[0] = fRec6[1] + fSlow22 * fTemp7;
			float fRec7 = fTemp7;
			fRec1[0] = fRec7;
			output0[i0] = FAUSTFLOAT(fTemp4 + fSlow30 * fRec0[0]);
			output1[i0] = FAUSTFLOAT(fTemp0 + fSlow30 * fRec1[0]);
			IOTA0 = IOTA0 + 1;
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFr_stairs()    { return new Fr_stairs(); }

class Fr_bloomer : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	int IOTA0;
	float fVec0[512];
	int iConst5;
	float fConst7;
	int iConst8;
	float fConst9;
	float fRec19[2];
	float fVec1[8192];
	int iConst12;
	float fConst14;
	int iConst15;
	float fConst16;
	FAUSTFLOAT fHslider2;
	float fConst17;
	float fRec17[2];
	FAUSTFLOAT fHslider3;
	float fVec2[1024];
	int iConst20;
	float fConst22;
	int iConst23;
	float fConst24;
	float fRec23[2];
	float fVec3[8192];
	int iConst27;
	float fConst29;
	int iConst30;
	float fConst31;
	float fRec21[2];
	float fVec4[1024];
	int iConst34;
	float fConst36;
	int iConst37;
	float fConst38;
	float fRec27[2];
	float fVec5[16384];
	int iConst41;
	float fConst43;
	int iConst44;
	float fConst45;
	float fRec25[2];
	float fVec6[2048];
	int iConst48;
	float fConst50;
	int iConst51;
	float fConst52;
	float fRec31[2];
	float fVec7[32768];
	int iConst55;
	float fConst57;
	int iConst58;
	float fConst59;
	float fRec29[2];
	float fVec8[256];
	int iConst62;
	float fConst64;
	int iConst65;
	float fConst66;
	float fRec35[2];
	float fVec9[8192];
	int iConst69;
	float fConst71;
	int iConst72;
	float fConst73;
	float fRec33[2];
	float fVec10[4096];
	int iConst76;
	float fConst78;
	int iConst79;
	float fConst80;
	float fRec39[2];
	float fVec11[65536];
	int iConst83;
	float fConst85;
	int iConst86;
	float fConst87;
	float fRec37[2];
	float fVec12[4096];
	int iConst90;
	float fConst92;
	int iConst93;
	float fConst94;
	float fRec43[2];
	float fVec13[32768];
	int iConst97;
	float fConst99;
	int iConst100;
	float fConst101;
	float fRec41[2];
	float fVec14[2048];
	int iConst104;
	float fConst106;
	int iConst107;
	float fConst108;
	float fRec47[2];
	float fVec15[16384];
	int iConst111;
	float fConst113;
	int iConst114;
	float fConst115;
	float fRec45[2];
	float fVec16[4096];
	int iConst118;
	float fConst120;
	int iConst121;
	float fConst122;
	float fRec51[2];
	float fVec17[65536];
	int iConst125;
	float fConst127;
	int iConst128;
	float fConst129;
	float fRec49[2];
	float fVec18[4096];
	int iConst132;
	float fConst134;
	int iConst135;
	float fConst136;
	float fRec55[2];
	float fVec19[32768];
	int iConst139;
	float fConst141;
	int iConst142;
	float fConst143;
	float fRec53[2];
	float fVec20[2048];
	int iConst146;
	float fConst148;
	int iConst149;
	float fConst150;
	float fRec59[2];
	float fVec21[16384];
	int iConst153;
	float fConst155;
	int iConst156;
	float fConst157;
	float fRec57[2];
	float fVec22[4096];
	int iConst160;
	float fConst162;
	int iConst163;
	float fConst164;
	float fRec63[2];
	float fVec23[65536];
	int iConst167;
	float fConst169;
	int iConst170;
	float fConst171;
	float fRec61[2];
	float fVec24[1024];
	int iConst174;
	float fConst176;
	int iConst177;
	float fConst178;
	float fRec67[2];
	float fVec25[16384];
	int iConst181;
	float fConst183;
	int iConst184;
	float fConst185;
	float fRec65[2];
	float fVec26[4096];
	int iConst188;
	float fConst190;
	int iConst191;
	float fConst192;
	float fRec71[2];
	float fVec27[65536];
	int iConst195;
	float fConst197;
	int iConst198;
	float fConst199;
	float fRec69[2];
	float fVec28[2048];
	int iConst202;
	float fConst204;
	int iConst205;
	float fConst206;
	float fRec75[2];
	float fVec29[32768];
	int iConst209;
	float fConst211;
	int iConst212;
	float fConst213;
	float fRec73[2];
	float fVec30[4096];
	int iConst216;
	float fConst218;
	int iConst219;
	float fConst220;
	float fRec79[2];
	float fVec31[65536];
	int iConst223;
	float fConst225;
	int iConst226;
	float fConst227;
	float fRec77[2];
	float fRec1[2];
	float fRec2[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	float fRec11[2];
	float fRec12[2];
	float fRec13[2];
	float fRec14[2];
	float fRec15[2];
	float fRec16[2];
	FAUSTFLOAT fHslider4;
 public:
	Fr_bloomer() {}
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
		fConst2 = std::exp(-(2e+02f / fConst0));
		float fConst3 = std::max<float>(0.0f, 0.001875f * fConst0 + -1.0f);
		int iConst4 = int(std::min<float>(4097.0f, fConst3));
		iConst5 = std::min<int>(4097, std::max<int>(0, iConst4 + 1));
		float fConst6 = std::floor(fConst3);
		fConst7 = fConst3 - fConst6;
		iConst8 = std::min<int>(4097, std::max<int>(0, iConst4));
		fConst9 = fConst6 + (1.0f - fConst3);
		float fConst10 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.036418103f * fConst0));
		int iConst11 = int(std::min<float>(65537.0f, fConst10));
		iConst12 = std::min<int>(65537, std::max<int>(0, iConst11 + 1));
		float fConst13 = std::floor(fConst10);
		fConst14 = fConst10 - fConst13;
		iConst15 = std::min<int>(65537, std::max<int>(0, iConst11));
		fConst16 = fConst13 + (1.0f - fConst10);
		fConst17 = 3.1415927f / fConst0;
		float fConst18 = std::max<float>(0.0f, 0.0029791666f * fConst0 + -1.0f);
		int iConst19 = int(std::min<float>(4097.0f, fConst18));
		iConst20 = std::min<int>(4097, std::max<int>(0, iConst19 + 1));
		float fConst21 = std::floor(fConst18);
		fConst22 = fConst18 - fConst21;
		iConst23 = std::min<int>(4097, std::max<int>(0, iConst19));
		fConst24 = fConst21 + (1.0f - fConst18);
		float fConst25 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.042129766f * fConst0));
		int iConst26 = int(std::min<float>(65537.0f, fConst25));
		iConst27 = std::min<int>(65537, std::max<int>(0, iConst26 + 1));
		float fConst28 = std::floor(fConst25);
		fConst29 = fConst25 - fConst28;
		iConst30 = std::min<int>(65537, std::max<int>(0, iConst26));
		fConst31 = fConst28 + (1.0f - fConst25);
		float fConst32 = std::max<float>(0.0f, 0.0051875f * fConst0 + -1.0f);
		int iConst33 = int(std::min<float>(4097.0f, fConst32));
		iConst34 = std::min<int>(4097, std::max<int>(0, iConst33 + 1));
		float fConst35 = std::floor(fConst32);
		fConst36 = fConst32 - fConst35;
		iConst37 = std::min<int>(4097, std::max<int>(0, iConst33));
		fConst38 = fConst35 + (1.0f - fConst32);
		float fConst39 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.05807688f * fConst0));
		int iConst40 = int(std::min<float>(65537.0f, fConst39));
		iConst41 = std::min<int>(65537, std::max<int>(0, iConst40 + 1));
		float fConst42 = std::floor(fConst39);
		fConst43 = fConst39 - fConst42;
		iConst44 = std::min<int>(65537, std::max<int>(0, iConst40));
		fConst45 = fConst42 + (1.0f - fConst39);
		float fConst46 = std::max<float>(0.0f, 0.009604166f * fConst0 + -1.0f);
		int iConst47 = int(std::min<float>(4097.0f, fConst46));
		iConst48 = std::min<int>(4097, std::max<int>(0, iConst47 + 1));
		float fConst49 = std::floor(fConst46);
		fConst50 = fConst46 - fConst49;
		iConst51 = std::min<int>(4097, std::max<int>(0, iConst47));
		fConst52 = fConst49 + (1.0f - fConst46);
		float fConst53 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.11034903f * fConst0));
		int iConst54 = int(std::min<float>(65537.0f, fConst53));
		iConst55 = std::min<int>(65537, std::max<int>(0, iConst54 + 1));
		float fConst56 = std::floor(fConst53);
		fConst57 = fConst53 - fConst56;
		iConst58 = std::min<int>(65537, std::max<int>(0, iConst54));
		fConst59 = fConst56 + (1.0f - fConst53);
		float fConst60 = std::max<float>(0.0f, 0.00077083334f * fConst0 + -1.0f);
		int iConst61 = int(std::min<float>(4097.0f, fConst60));
		iConst62 = std::min<int>(4097, std::max<int>(0, iConst61 + 1));
		float fConst63 = std::floor(fConst60);
		fConst64 = fConst60 - fConst63;
		iConst65 = std::min<int>(4097, std::max<int>(0, iConst61));
		fConst66 = fConst63 + (1.0f - fConst60);
		float fConst67 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.03056f * fConst0));
		int iConst68 = int(std::min<float>(65537.0f, fConst67));
		iConst69 = std::min<int>(65537, std::max<int>(0, iConst68 + 1));
		float fConst70 = std::floor(fConst67);
		fConst71 = fConst67 - fConst70;
		iConst72 = std::min<int>(65537, std::max<int>(0, iConst68));
		fConst73 = fConst70 + (1.0f - fConst67);
		float fConst74 = std::max<float>(0.0f, 0.014020833f * fConst0 + -1.0f);
		int iConst75 = int(std::min<float>(4097.0f, fConst74));
		iConst76 = std::min<int>(4097, std::max<int>(0, iConst75 + 1));
		float fConst77 = std::floor(fConst74);
		fConst78 = fConst74 - fConst77;
		iConst79 = std::min<int>(4097, std::max<int>(0, iConst75));
		fConst80 = fConst77 + (1.0f - fConst74);
		float fConst81 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.20359643f * fConst0));
		int iConst82 = int(std::min<float>(65537.0f, fConst81));
		iConst83 = std::min<int>(65537, std::max<int>(0, iConst82 + 1));
		float fConst84 = std::floor(fConst81);
		fConst85 = fConst81 - fConst84;
		iConst86 = std::min<int>(65537, std::max<int>(0, iConst82));
		fConst87 = fConst84 + (1.0f - fConst81);
		float fConst88 = std::max<float>(0.0f, 0.0118125f * fConst0 + -1.0f);
		int iConst89 = int(std::min<float>(4097.0f, fConst88));
		iConst90 = std::min<int>(4097, std::max<int>(0, iConst89 + 1));
		float fConst91 = std::floor(fConst88);
		fConst92 = fConst88 - fConst91;
		iConst93 = std::min<int>(4097, std::max<int>(0, iConst89));
		fConst94 = fConst91 + (1.0f - fConst88);
		float fConst95 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.14768992f * fConst0));
		int iConst96 = int(std::min<float>(65537.0f, fConst95));
		iConst97 = std::min<int>(65537, std::max<int>(0, iConst96 + 1));
		float fConst98 = std::floor(fConst95);
		fConst99 = fConst95 - fConst98;
		iConst100 = std::min<int>(65537, std::max<int>(0, iConst96));
		fConst101 = fConst98 + (1.0f - fConst95);
		float fConst102 = std::max<float>(0.0f, 0.0073958333f * fConst0 + -1.0f);
		int iConst103 = int(std::min<float>(4097.0f, fConst102));
		iConst104 = std::min<int>(4097, std::max<int>(0, iConst103 + 1));
		float fConst105 = std::floor(fConst102);
		fConst106 = fConst102 - fConst105;
		iConst107 = std::min<int>(4097, std::max<int>(0, iConst103));
		fConst108 = fConst105 + (1.0f - fConst102);
		float fConst109 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.08005645f * fConst0));
		int iConst110 = int(std::min<float>(65537.0f, fConst109));
		iConst111 = std::min<int>(65537, std::max<int>(0, iConst110 + 1));
		float fConst112 = std::floor(fConst109);
		fConst113 = fConst109 - fConst112;
		iConst114 = std::min<int>(65537, std::max<int>(0, iConst110));
		fConst115 = fConst112 + (1.0f - fConst109);
		float fConst116 = std::max<float>(0.0f, 0.016229168f * fConst0 + -1.0f);
		int iConst117 = int(std::min<float>(4097.0f, fConst116));
		iConst118 = std::min<int>(4097, std::max<int>(0, iConst117 + 1));
		float fConst119 = std::floor(fConst116);
		fConst120 = fConst116 - fConst119;
		iConst121 = std::min<int>(4097, std::max<int>(0, iConst117));
		fConst122 = fConst119 + (1.0f - fConst116);
		float fConst123 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.28065205f * fConst0));
		int iConst124 = int(std::min<float>(65537.0f, fConst123));
		iConst125 = std::min<int>(65537, std::max<int>(0, iConst124 + 1));
		float fConst126 = std::floor(fConst123);
		fConst127 = fConst123 - fConst126;
		iConst128 = std::min<int>(65537, std::max<int>(0, iConst124));
		fConst129 = fConst126 + (1.0f - fConst123);
		float fConst130 = std::max<float>(0.0f, 0.010708333f * fConst0 + -1.0f);
		int iConst131 = int(std::min<float>(4097.0f, fConst130));
		iConst132 = std::min<int>(4097, std::max<int>(0, iConst131 + 1));
		float fConst133 = std::floor(fConst130);
		fConst134 = fConst130 - fConst133;
		iConst135 = std::min<int>(4097, std::max<int>(0, iConst131));
		fConst136 = fConst133 + (1.0f - fConst130);
		float fConst137 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.12766953f * fConst0));
		int iConst138 = int(std::min<float>(65537.0f, fConst137));
		iConst139 = std::min<int>(65537, std::max<int>(0, iConst138 + 1));
		float fConst140 = std::floor(fConst137);
		fConst141 = fConst137 - fConst140;
		iConst142 = std::min<int>(65537, std::max<int>(0, iConst138));
		fConst143 = fConst140 + (1.0f - fConst137);
		float fConst144 = std::max<float>(0.0f, 0.0062916665f * fConst0 + -1.0f);
		int iConst145 = int(std::min<float>(4097.0f, fConst144));
		iConst146 = std::min<int>(4097, std::max<int>(0, iConst145 + 1));
		float fConst147 = std::floor(fConst144);
		fConst148 = fConst144 - fConst147;
		iConst149 = std::min<int>(4097, std::max<int>(0, iConst145));
		fConst150 = fConst147 + (1.0f - fConst144);
		float fConst151 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.067182116f * fConst0));
		int iConst152 = int(std::min<float>(65537.0f, fConst151));
		iConst153 = std::min<int>(65537, std::max<int>(0, iConst152 + 1));
		float fConst154 = std::floor(fConst151);
		fConst155 = fConst151 - fConst154;
		iConst156 = std::min<int>(65537, std::max<int>(0, iConst152));
		fConst157 = fConst154 + (1.0f - fConst151);
		float fConst158 = std::max<float>(0.0f, 0.015125f * fConst0 + -1.0f);
		int iConst159 = int(std::min<float>(4097.0f, fConst158));
		iConst160 = std::min<int>(4097, std::max<int>(0, iConst159 + 1));
		float fConst161 = std::floor(fConst158);
		fConst162 = fConst158 - fConst161;
		iConst163 = std::min<int>(4097, std::max<int>(0, iConst159));
		fConst164 = fConst161 + (1.0f - fConst158);
		float fConst165 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.2355116f * fConst0));
		int iConst166 = int(std::min<float>(65537.0f, fConst165));
		iConst167 = std::min<int>(65537, std::max<int>(0, iConst166 + 1));
		float fConst168 = std::floor(fConst165);
		fConst169 = fConst165 - fConst168;
		iConst170 = std::min<int>(65537, std::max<int>(0, iConst166));
		fConst171 = fConst168 + (1.0f - fConst165);
		float fConst172 = std::max<float>(0.0f, 0.0040833335f * fConst0 + -1.0f);
		int iConst173 = int(std::min<float>(4097.0f, fConst172));
		iConst174 = std::min<int>(4097, std::max<int>(0, iConst173 + 1));
		float fConst175 = std::floor(fConst172);
		fConst176 = fConst172 - fConst175;
		iConst177 = std::min<int>(4097, std::max<int>(0, iConst173));
		fConst178 = fConst175 + (1.0f - fConst172);
		float fConst179 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.05019927f * fConst0));
		int iConst180 = int(std::min<float>(65537.0f, fConst179));
		iConst181 = std::min<int>(65537, std::max<int>(0, iConst180 + 1));
		float fConst182 = std::floor(fConst179);
		fConst183 = fConst179 - fConst182;
		iConst184 = std::min<int>(65537, std::max<int>(0, iConst180));
		fConst185 = fConst182 + (1.0f - fConst179);
		float fConst186 = std::max<float>(0.0f, 0.012916666f * fConst0 + -1.0f);
		int iConst187 = int(std::min<float>(4097.0f, fConst186));
		iConst188 = std::min<int>(4097, std::max<int>(0, iConst187 + 1));
		float fConst189 = std::floor(fConst186);
		fConst190 = fConst186 - fConst189;
		iConst191 = std::min<int>(4097, std::max<int>(0, iConst187));
		fConst192 = fConst189 + (1.0f - fConst186);
		float fConst193 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.17598365f * fConst0));
		int iConst194 = int(std::min<float>(65537.0f, fConst193));
		iConst195 = std::min<int>(65537, std::max<int>(0, iConst194 + 1));
		float fConst196 = std::floor(fConst193);
		fConst197 = fConst193 - fConst196;
		iConst198 = std::min<int>(65537, std::max<int>(0, iConst194));
		fConst199 = fConst196 + (1.0f - fConst193);
		float fConst200 = std::max<float>(0.0f, 0.0085f * fConst0 + -1.0f);
		int iConst201 = int(std::min<float>(4097.0f, fConst200));
		iConst202 = std::min<int>(4097, std::max<int>(0, iConst201 + 1));
		float fConst203 = std::floor(fConst200);
		fConst204 = fConst200 - fConst203;
		iConst205 = std::min<int>(4097, std::max<int>(0, iConst201));
		fConst206 = fConst203 + (1.0f - fConst200);
		float fConst207 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.09261496f * fConst0));
		int iConst208 = int(std::min<float>(65537.0f, fConst207));
		iConst209 = std::min<int>(65537, std::max<int>(0, iConst208 + 1));
		float fConst210 = std::floor(fConst207);
		fConst211 = fConst207 - fConst210;
		iConst212 = std::min<int>(65537, std::max<int>(0, iConst208));
		fConst213 = fConst210 + (1.0f - fConst207);
		float fConst214 = std::max<float>(0.0f, 0.017333332f * fConst0 + -1.0f);
		int iConst215 = int(std::min<float>(4097.0f, fConst214));
		iConst216 = std::min<int>(4097, std::max<int>(0, iConst215 + 1));
		float fConst217 = std::floor(fConst214);
		fConst218 = fConst214 - fConst217;
		iConst219 = std::min<int>(4097, std::max<int>(0, iConst215));
		fConst220 = fConst217 + (1.0f - fConst214);
		float fConst221 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.32467204f * fConst0));
		int iConst222 = int(std::min<float>(65537.0f, fConst221));
		iConst223 = std::min<int>(65537, std::max<int>(0, iConst222 + 1));
		float fConst224 = std::floor(fConst221);
		fConst225 = fConst221 - fConst224;
		iConst226 = std::min<int>(65537, std::max<int>(0, iConst222));
		fConst227 = fConst224 + (1.0f - fConst221);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(14.0f);
		fHslider2 = FAUSTFLOAT(7e+03f);
		fHslider3 = FAUSTFLOAT(4.0f);
		fHslider4 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 512; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec19[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 8192; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec17[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 1024; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec23[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 8192; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec21[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 1024; l9 = l9 + 1) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec27[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 16384; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec25[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2048; l13 = l13 + 1) {
			fVec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec31[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 32768; l15 = l15 + 1) {
			fVec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec29[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 256; l17 = l17 + 1) {
			fVec8[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec35[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 8192; l19 = l19 + 1) {
			fVec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec33[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 4096; l21 = l21 + 1) {
			fVec10[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec39[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 65536; l23 = l23 + 1) {
			fVec11[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec37[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 4096; l25 = l25 + 1) {
			fVec12[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec43[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 32768; l27 = l27 + 1) {
			fVec13[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec41[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2048; l29 = l29 + 1) {
			fVec14[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec47[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 16384; l31 = l31 + 1) {
			fVec15[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec45[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 4096; l33 = l33 + 1) {
			fVec16[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec51[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 65536; l35 = l35 + 1) {
			fVec17[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec49[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 4096; l37 = l37 + 1) {
			fVec18[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec55[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 32768; l39 = l39 + 1) {
			fVec19[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec53[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2048; l41 = l41 + 1) {
			fVec20[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec59[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 16384; l43 = l43 + 1) {
			fVec21[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec57[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 4096; l45 = l45 + 1) {
			fVec22[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec63[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 65536; l47 = l47 + 1) {
			fVec23[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec61[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 1024; l49 = l49 + 1) {
			fVec24[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec67[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 16384; l51 = l51 + 1) {
			fVec25[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec65[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 4096; l53 = l53 + 1) {
			fVec26[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec71[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 65536; l55 = l55 + 1) {
			fVec27[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec69[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2048; l57 = l57 + 1) {
			fVec28[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec75[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 32768; l59 = l59 + 1) {
			fVec29[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec73[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 4096; l61 = l61 + 1) {
			fVec30[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec79[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 65536; l63 = l63 + 1) {
			fVec31[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec77[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec1[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec2[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec3[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec4[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec5[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec6[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec7[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec8[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fRec9[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec10[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec11[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec12[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec13[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec14[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec15[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec16[l80] = 0.0f;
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
	virtual Fr_bloomer* clone() {
		return new Fr_bloomer();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider3, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.0145f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Damping", &fHslider2, FAUSTFLOAT(7e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(1.5e+04f), FAUSTFLOAT(14.0f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Bloom", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00195f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "5", "");
		ui_interface->addHorizontalSlider("Duck", &fHslider1, FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.04f));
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
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst17 * float(fHslider2), 1.5676547f)));
		float fSlow5 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 + 1.0f));
		float fSlow6 = 2.0f * fSlow5;
		float fSlow7 = float(fHslider3);
		float fSlow8 = std::pow(0.001f, 0.036418103f / fSlow7);
		float fSlow9 = std::pow(0.001f, 0.042129766f / fSlow7);
		float fSlow10 = std::pow(0.001f, 0.05807688f / fSlow7);
		float fSlow11 = std::pow(0.001f, 0.11034903f / fSlow7);
		float fSlow12 = std::pow(0.001f, 0.03056f / fSlow7);
		float fSlow13 = std::pow(0.001f, 0.20359643f / fSlow7);
		float fSlow14 = std::pow(0.001f, 0.14768992f / fSlow7);
		float fSlow15 = std::pow(0.001f, 0.08005645f / fSlow7);
		float fSlow16 = std::pow(0.001f, 0.28065205f / fSlow7);
		float fSlow17 = std::pow(0.001f, 0.12766953f / fSlow7);
		float fSlow18 = std::pow(0.001f, 0.067182116f / fSlow7);
		float fSlow19 = std::pow(0.001f, 0.2355116f / fSlow7);
		float fSlow20 = std::pow(0.001f, 0.05019927f / fSlow7);
		float fSlow21 = std::pow(0.001f, 0.17598365f / fSlow7);
		float fSlow22 = std::pow(0.001f, 0.09261496f / fSlow7);
		float fSlow23 = std::pow(0.001f, 0.32467204f / fSlow7);
		float fSlow24 = float(fHslider4);
		float fSlow25 = 1.0f - 0.3f * fSlow24;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = std::fabs(fTemp1 + fTemp0);
			float fTemp3 = ((fTemp2 > fRec0[1]) ? fConst2 : fSlow2);
			fRec0[0] = fTemp2 * (1.0f - fTemp3) + fRec0[1] * fTemp3;
			float fTemp4 = fSlow3 * fRec0[0] + 1.0f;
			float fTemp5 = fTemp0 - 0.6f * fRec19[1];
			fVec0[IOTA0 & 511] = fTemp5;
			fRec19[0] = fConst9 * fVec0[(IOTA0 - iConst8) & 511] + fConst7 * fVec0[(IOTA0 - iConst5) & 511];
			float fRec20 = 0.6f * fTemp5;
			float fTemp6 = fRec19[1] + fRec20 + fRec2[1];
			fVec1[IOTA0 & 8191] = fTemp6;
			float fTemp7 = fConst16 * fVec1[(IOTA0 - iConst15) & 8191] + fConst14 * fVec1[(IOTA0 - iConst12) & 8191] - fRec17[1];
			fRec17[0] = fRec17[1] + fSlow6 * fTemp7;
			float fRec18 = fRec17[1] + fSlow5 * fTemp7;
			float fTemp8 = fSlow8 * fRec18;
			float fTemp9 = fTemp1 - 0.6f * fRec23[1];
			fVec2[IOTA0 & 1023] = fTemp9;
			fRec23[0] = fConst24 * fVec2[(IOTA0 - iConst23) & 1023] + fConst22 * fVec2[(IOTA0 - iConst20) & 1023];
			float fRec24 = 0.6f * fTemp9;
			float fTemp10 = fRec23[1] + fRec24 + fRec3[1];
			fVec3[IOTA0 & 8191] = fTemp10;
			float fTemp11 = fConst31 * fVec3[(IOTA0 - iConst30) & 8191] + fConst29 * fVec3[(IOTA0 - iConst27) & 8191] - fRec21[1];
			fRec21[0] = fRec21[1] + fSlow6 * fTemp11;
			float fRec22 = fRec21[1] + fSlow5 * fTemp11;
			float fTemp12 = fSlow9 * fRec22;
			float fTemp13 = fTemp1 - 0.6f * fRec27[1];
			fVec4[IOTA0 & 1023] = fTemp13;
			fRec27[0] = fConst38 * fVec4[(IOTA0 - iConst37) & 1023] + fConst36 * fVec4[(IOTA0 - iConst34) & 1023];
			float fRec28 = 0.6f * fTemp13;
			float fTemp14 = fRec27[1] + fRec28 + fRec5[1];
			fVec5[IOTA0 & 16383] = fTemp14;
			float fTemp15 = fConst45 * fVec5[(IOTA0 - iConst44) & 16383] + fConst43 * fVec5[(IOTA0 - iConst41) & 16383] - fRec25[1];
			fRec25[0] = fRec25[1] + fSlow6 * fTemp15;
			float fRec26 = fRec25[1] + fSlow5 * fTemp15;
			float fTemp16 = fSlow10 * fRec26;
			float fTemp17 = fTemp1 - 0.6f * fRec31[1];
			fVec6[IOTA0 & 2047] = fTemp17;
			fRec31[0] = fConst52 * fVec6[(IOTA0 - iConst51) & 2047] + fConst50 * fVec6[(IOTA0 - iConst48) & 2047];
			float fRec32 = 0.6f * fTemp17;
			float fTemp18 = fRec31[1] + fRec32 + fRec9[1];
			fVec7[IOTA0 & 32767] = fTemp18;
			float fTemp19 = fConst59 * fVec7[(IOTA0 - iConst58) & 32767] + fConst57 * fVec7[(IOTA0 - iConst55) & 32767] - fRec29[1];
			fRec29[0] = fRec29[1] + fSlow6 * fTemp19;
			float fRec30 = fRec29[1] + fSlow5 * fTemp19;
			float fTemp20 = fSlow11 * fRec30;
			float fTemp21 = fTemp1 - 0.6f * fRec35[1];
			fVec8[IOTA0 & 255] = fTemp21;
			fRec35[0] = fConst66 * fVec8[(IOTA0 - iConst65) & 255] + fConst64 * fVec8[(IOTA0 - iConst62) & 255];
			float fRec36 = 0.6f * fTemp21;
			float fTemp22 = fRec35[1] + fRec36 + fRec1[1];
			fVec9[IOTA0 & 8191] = fTemp22;
			float fTemp23 = fConst73 * fVec9[(IOTA0 - iConst72) & 8191] + fConst71 * fVec9[(IOTA0 - iConst69) & 8191] - fRec33[1];
			fRec33[0] = fRec33[1] + fSlow6 * fTemp23;
			float fRec34 = fRec33[1] + fSlow5 * fTemp23;
			float fTemp24 = fSlow12 * fRec34;
			float fTemp25 = fTemp24 + fTemp20;
			float fTemp26 = fTemp1 - 0.6f * fRec39[1];
			fVec10[IOTA0 & 4095] = fTemp26;
			fRec39[0] = fConst80 * fVec10[(IOTA0 - iConst79) & 4095] + fConst78 * fVec10[(IOTA0 - iConst76) & 4095];
			float fRec40 = 0.6f * fTemp26;
			float fTemp27 = fRec39[1] + fRec40 + fRec13[1];
			fVec11[IOTA0 & 65535] = fTemp27;
			float fTemp28 = fConst87 * fVec11[(IOTA0 - iConst86) & 65535] + fConst85 * fVec11[(IOTA0 - iConst83) & 65535] - fRec37[1];
			fRec37[0] = fRec37[1] + fSlow6 * fTemp28;
			float fRec38 = fRec37[1] + fSlow5 * fTemp28;
			float fTemp29 = fSlow13 * fRec38;
			float fTemp30 = fTemp29 + fTemp25 + fTemp16;
			float fTemp31 = fTemp1 - 0.6f * fRec43[1];
			fVec12[IOTA0 & 4095] = fTemp31;
			fRec43[0] = fConst94 * fVec12[(IOTA0 - iConst93) & 4095] + fConst92 * fVec12[(IOTA0 - iConst90) & 4095];
			float fRec44 = 0.6f * fTemp31;
			float fTemp32 = fRec43[1] + fRec44 + fRec11[1];
			fVec13[IOTA0 & 32767] = fTemp32;
			float fTemp33 = fConst101 * fVec13[(IOTA0 - iConst100) & 32767] + fConst99 * fVec13[(IOTA0 - iConst97) & 32767] - fRec41[1];
			fRec41[0] = fRec41[1] + fSlow6 * fTemp33;
			float fRec42 = fRec41[1] + fSlow5 * fTemp33;
			float fTemp34 = fSlow14 * fRec42;
			float fTemp35 = fTemp1 - 0.6f * fRec47[1];
			fVec14[IOTA0 & 2047] = fTemp35;
			fRec47[0] = fConst108 * fVec14[(IOTA0 - iConst107) & 2047] + fConst106 * fVec14[(IOTA0 - iConst104) & 2047];
			float fRec48 = 0.6f * fTemp35;
			float fTemp36 = fRec47[1] + fRec48 + fRec7[1];
			fVec15[IOTA0 & 16383] = fTemp36;
			float fTemp37 = fConst115 * fVec15[(IOTA0 - iConst114) & 16383] + fConst113 * fVec15[(IOTA0 - iConst111) & 16383] - fRec45[1];
			fRec45[0] = fRec45[1] + fSlow6 * fTemp37;
			float fRec46 = fRec45[1] + fSlow5 * fTemp37;
			float fTemp38 = fSlow15 * fRec46;
			float fTemp39 = fTemp1 - 0.6f * fRec51[1];
			fVec16[IOTA0 & 4095] = fTemp39;
			fRec51[0] = fConst122 * fVec16[(IOTA0 - iConst121) & 4095] + fConst120 * fVec16[(IOTA0 - iConst118) & 4095];
			float fRec52 = 0.6f * fTemp39;
			float fTemp40 = fRec51[1] + fRec52 + fRec15[1];
			fVec17[IOTA0 & 65535] = fTemp40;
			float fTemp41 = fConst129 * fVec17[(IOTA0 - iConst128) & 65535] + fConst127 * fVec17[(IOTA0 - iConst125) & 65535] - fRec49[1];
			fRec49[0] = fRec49[1] + fSlow6 * fTemp41;
			float fRec50 = fRec49[1] + fSlow5 * fTemp41;
			float fTemp42 = fSlow16 * fRec50;
			float fTemp43 = fTemp42 + fTemp38 + fTemp34 + fTemp30 + fTemp12;
			float fTemp44 = fTemp0 - 0.6f * fRec55[1];
			fVec18[IOTA0 & 4095] = fTemp44;
			fRec55[0] = fConst136 * fVec18[(IOTA0 - iConst135) & 4095] + fConst134 * fVec18[(IOTA0 - iConst132) & 4095];
			float fRec56 = 0.6f * fTemp44;
			float fTemp45 = fRec55[1] + fRec56 + fRec10[1];
			fVec19[IOTA0 & 32767] = fTemp45;
			float fTemp46 = fConst143 * fVec19[(IOTA0 - iConst142) & 32767] + fConst141 * fVec19[(IOTA0 - iConst139) & 32767] - fRec53[1];
			fRec53[0] = fRec53[1] + fSlow6 * fTemp46;
			float fRec54 = fRec53[1] + fSlow5 * fTemp46;
			float fTemp47 = fSlow17 * fRec54;
			float fTemp48 = fTemp0 - 0.6f * fRec59[1];
			fVec20[IOTA0 & 2047] = fTemp48;
			fRec59[0] = fConst150 * fVec20[(IOTA0 - iConst149) & 2047] + fConst148 * fVec20[(IOTA0 - iConst146) & 2047];
			float fRec60 = 0.6f * fTemp48;
			float fTemp49 = fRec59[1] + fRec60 + fRec6[1];
			fVec21[IOTA0 & 16383] = fTemp49;
			float fTemp50 = fConst157 * fVec21[(IOTA0 - iConst156) & 16383] + fConst155 * fVec21[(IOTA0 - iConst153) & 16383] - fRec57[1];
			fRec57[0] = fRec57[1] + fSlow6 * fTemp50;
			float fRec58 = fRec57[1] + fSlow5 * fTemp50;
			float fTemp51 = fSlow18 * fRec58;
			float fTemp52 = fTemp0 - 0.6f * fRec63[1];
			fVec22[IOTA0 & 4095] = fTemp52;
			fRec63[0] = fConst164 * fVec22[(IOTA0 - iConst163) & 4095] + fConst162 * fVec22[(IOTA0 - iConst160) & 4095];
			float fRec64 = 0.6f * fTemp52;
			float fTemp53 = fRec63[1] + fRec64 + fRec14[1];
			fVec23[IOTA0 & 65535] = fTemp53;
			float fTemp54 = fConst171 * fVec23[(IOTA0 - iConst170) & 65535] + fConst169 * fVec23[(IOTA0 - iConst167) & 65535] - fRec61[1];
			fRec61[0] = fRec61[1] + fSlow6 * fTemp54;
			float fRec62 = fRec61[1] + fSlow5 * fTemp54;
			float fTemp55 = fSlow19 * fRec62;
			float fTemp56 = fTemp0 - 0.6f * fRec67[1];
			fVec24[IOTA0 & 1023] = fTemp56;
			fRec67[0] = fConst178 * fVec24[(IOTA0 - iConst177) & 1023] + fConst176 * fVec24[(IOTA0 - iConst174) & 1023];
			float fRec68 = 0.6f * fTemp56;
			float fTemp57 = fRec67[1] + fRec68 + fRec4[1];
			fVec25[IOTA0 & 16383] = fTemp57;
			float fTemp58 = fConst185 * fVec25[(IOTA0 - iConst184) & 16383] + fConst183 * fVec25[(IOTA0 - iConst181) & 16383] - fRec65[1];
			fRec65[0] = fRec65[1] + fSlow6 * fTemp58;
			float fRec66 = fRec65[1] + fSlow5 * fTemp58;
			float fTemp59 = fSlow20 * fRec66;
			float fTemp60 = fTemp0 - 0.6f * fRec71[1];
			fVec26[IOTA0 & 4095] = fTemp60;
			fRec71[0] = fConst192 * fVec26[(IOTA0 - iConst191) & 4095] + fConst190 * fVec26[(IOTA0 - iConst188) & 4095];
			float fRec72 = 0.6f * fTemp60;
			float fTemp61 = fRec71[1] + fRec72 + fRec12[1];
			fVec27[IOTA0 & 65535] = fTemp61;
			float fTemp62 = fConst199 * fVec27[(IOTA0 - iConst198) & 65535] + fConst197 * fVec27[(IOTA0 - iConst195) & 65535] - fRec69[1];
			fRec69[0] = fRec69[1] + fSlow6 * fTemp62;
			float fRec70 = fRec69[1] + fSlow5 * fTemp62;
			float fTemp63 = fSlow21 * fRec70;
			float fTemp64 = fTemp0 - 0.6f * fRec75[1];
			fVec28[IOTA0 & 2047] = fTemp64;
			fRec75[0] = fConst206 * fVec28[(IOTA0 - iConst205) & 2047] + fConst204 * fVec28[(IOTA0 - iConst202) & 2047];
			float fRec76 = 0.6f * fTemp64;
			float fTemp65 = fRec75[1] + fRec76 + fRec8[1];
			fVec29[IOTA0 & 32767] = fTemp65;
			float fTemp66 = fConst213 * fVec29[(IOTA0 - iConst212) & 32767] + fConst211 * fVec29[(IOTA0 - iConst209) & 32767] - fRec73[1];
			fRec73[0] = fRec73[1] + fSlow6 * fTemp66;
			float fRec74 = fRec73[1] + fSlow5 * fTemp66;
			float fTemp67 = fSlow22 * fRec74;
			float fTemp68 = fTemp0 - 0.6f * fRec79[1];
			fVec30[IOTA0 & 4095] = fTemp68;
			fRec79[0] = fConst220 * fVec30[(IOTA0 - iConst219) & 4095] + fConst218 * fVec30[(IOTA0 - iConst216) & 4095];
			float fRec80 = 0.6f * fTemp68;
			float fTemp69 = fRec79[1] + fRec80 + fRec16[1];
			fVec31[IOTA0 & 65535] = fTemp69;
			float fTemp70 = fConst227 * fVec31[(IOTA0 - iConst226) & 65535] + fConst225 * fVec31[(IOTA0 - iConst223) & 65535] - fRec77[1];
			fRec77[0] = fRec77[1] + fSlow6 * fTemp70;
			float fRec78 = fRec77[1] + fSlow5 * fTemp70;
			float fTemp71 = fSlow23 * fRec78;
			fRec1[0] = 0.25f * (fTemp71 + fTemp67 + fTemp63 + fTemp59 + fTemp55 + fTemp51 + fTemp47 + fTemp43 + fTemp8);
			fRec2[0] = 0.25f * (fTemp43 - (fTemp71 + fTemp67 + fTemp63 + fTemp55 + fTemp8 + fTemp47 + fTemp51 + fTemp59));
			float fTemp72 = fTemp42 + fTemp12 + fTemp34 + fTemp38;
			fRec3[0] = 0.25f * (fTemp55 + fTemp51 + fTemp47 + fTemp30 + fTemp8 - (fTemp71 + fTemp67 + fTemp63 + fTemp72 + fTemp59));
			fRec4[0] = 0.25f * (fTemp71 + fTemp67 + fTemp63 + fTemp30 + fTemp59 - (fTemp55 + fTemp51 + fTemp47 + fTemp72 + fTemp8));
			float fTemp73 = fTemp16 + fTemp29;
			float fTemp74 = fTemp42 + fTemp73 + fTemp38;
			float fTemp75 = fTemp34 + fTemp25 + fTemp12;
			fRec5[0] = 0.25f * (fTemp63 + fTemp59 + fTemp47 + fTemp8 + fTemp75 - (fTemp71 + fTemp67 + fTemp55 + fTemp51 + fTemp74));
			fRec6[0] = 0.25f * (fTemp71 + fTemp67 + fTemp55 + fTemp51 + fTemp75 - (fTemp63 + fTemp59 + fTemp47 + fTemp8 + fTemp74));
			float fTemp76 = fTemp34 + fTemp73 + fTemp12;
			float fTemp77 = fTemp42 + fTemp25 + fTemp38;
			fRec7[0] = 0.25f * (fTemp71 + fTemp67 + fTemp47 + fTemp8 + fTemp77 - (fTemp63 + fTemp59 + fTemp55 + fTemp51 + fTemp76));
			fRec8[0] = 0.25f * (fTemp63 + fTemp59 + fTemp55 + fTemp51 + fTemp77 - (fTemp71 + fTemp67 + fTemp47 + fTemp8 + fTemp76));
			float fTemp78 = fTemp20 + fTemp29;
			float fTemp79 = fTemp42 + fTemp34 + fTemp78;
			float fTemp80 = fTemp24 + fTemp16;
			float fTemp81 = fTemp38 + fTemp12 + fTemp80;
			fRec9[0] = 0.25f * (fTemp67 + fTemp59 + fTemp51 + fTemp8 + fTemp81 - (fTemp71 + fTemp63 + fTemp55 + fTemp47 + fTemp79));
			fRec10[0] = 0.25f * (fTemp71 + fTemp63 + fTemp55 + fTemp47 + fTemp81 - (fTemp67 + fTemp59 + fTemp51 + fTemp8 + fTemp79));
			float fTemp82 = fTemp38 + fTemp12 + fTemp78;
			float fTemp83 = fTemp42 + fTemp34 + fTemp80;
			fRec11[0] = 0.25f * (fTemp71 + fTemp63 + fTemp51 + fTemp8 + fTemp83 - (fTemp67 + fTemp59 + fTemp55 + fTemp47 + fTemp82));
			fRec12[0] = 0.25f * (fTemp67 + fTemp59 + fTemp55 + fTemp47 + fTemp83 - (fTemp71 + fTemp63 + fTemp51 + fTemp8 + fTemp82));
			float fTemp84 = fTemp20 + fTemp16;
			float fTemp85 = fTemp38 + fTemp34 + fTemp84;
			float fTemp86 = fTemp24 + fTemp29;
			float fTemp87 = fTemp42 + fTemp12 + fTemp86;
			fRec13[0] = 0.25f * (fTemp71 + fTemp59 + fTemp55 + fTemp8 + fTemp87 - (fTemp67 + fTemp63 + fTemp51 + fTemp47 + fTemp85));
			fRec14[0] = 0.25f * (fTemp67 + fTemp63 + fTemp51 + fTemp47 + fTemp87 - (fTemp71 + fTemp59 + fTemp55 + fTemp8 + fTemp85));
			float fTemp88 = fTemp42 + fTemp12 + fTemp84;
			float fTemp89 = fTemp38 + fTemp34 + fTemp86;
			fRec15[0] = 0.25f * (fTemp67 + fTemp63 + fTemp55 + fTemp8 + fTemp89 - (fTemp71 + fTemp59 + fTemp51 + fTemp47 + fTemp88));
			fRec16[0] = 0.25f * (fTemp71 + fTemp59 + fTemp51 + fTemp47 + fTemp89 - (fTemp67 + fTemp63 + fTemp55 + fTemp8 + fTemp88));
			output0[i0] = FAUSTFLOAT(fSlow25 * fTemp1 + fSlow24 * ((fRec1[0] + fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0] + fRec11[0] + fRec13[0] + fRec15[0]) / fTemp4));
			output1[i0] = FAUSTFLOAT(fSlow25 * fTemp0 + fSlow24 * ((fRec2[0] + fRec4[0] + fRec6[0] + fRec8[0] + fRec10[0] + fRec12[0] + fRec14[0] + fRec16[0]) / fTemp4));
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			fRec19[1] = fRec19[0];
			fRec17[1] = fRec17[0];
			fRec23[1] = fRec23[0];
			fRec21[1] = fRec21[0];
			fRec27[1] = fRec27[0];
			fRec25[1] = fRec25[0];
			fRec31[1] = fRec31[0];
			fRec29[1] = fRec29[0];
			fRec35[1] = fRec35[0];
			fRec33[1] = fRec33[0];
			fRec39[1] = fRec39[0];
			fRec37[1] = fRec37[0];
			fRec43[1] = fRec43[0];
			fRec41[1] = fRec41[0];
			fRec47[1] = fRec47[0];
			fRec45[1] = fRec45[0];
			fRec51[1] = fRec51[0];
			fRec49[1] = fRec49[0];
			fRec55[1] = fRec55[0];
			fRec53[1] = fRec53[0];
			fRec59[1] = fRec59[0];
			fRec57[1] = fRec57[0];
			fRec63[1] = fRec63[0];
			fRec61[1] = fRec61[0];
			fRec67[1] = fRec67[0];
			fRec65[1] = fRec65[0];
			fRec71[1] = fRec71[0];
			fRec69[1] = fRec69[0];
			fRec75[1] = fRec75[0];
			fRec73[1] = fRec73[0];
			fRec79[1] = fRec79[0];
			fRec77[1] = fRec77[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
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
		}
	}
};
dsp* makeFr_bloomer()    { return new Fr_bloomer(); }

class Fr_resroom : public dsp {
 private:
	int IOTA0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iConst2;
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst6;
	float fRec3[2];
	float fRec2[1024];
	float fConst7;
	float fRec6[2];
	float fRec5[1024];
	float fConst8;
	float fRec9[2];
	float fRec8[1024];
	float fConst9;
	float fRec12[2];
	float fRec11[2048];
	float fConst10;
	float fRec15[2];
	float fRec14[2048];
	float fRec18[2];
	float fRec17[2048];
	float fConst11;
	float fRec21[2];
	float fRec20[4096];
	float fRec24[2];
	float fRec23[4096];
	float fVec0[1024];
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fr_resroom() {}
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
		fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		fConst4 = 0.2f * fConst0;
		fConst5 = fConst1 + -2.0f;
		fConst6 = 3.1415927f / fConst0;
		fConst7 = 0.25f * fConst0;
		fConst8 = 0.26666668f * fConst0;
		fConst9 = 0.33333334f * fConst0;
		fConst10 = 0.4f * fConst0;
		fConst11 = 0.6666667f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.1e+02f);
		fHslider1 = FAUSTFLOAT(0.96f);
		fHslider2 = FAUSTFLOAT(5e+03f);
		fHslider3 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 1024; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec6[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 1024; l3 = l3 + 1) {
			fRec5[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec9[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 1024; l5 = l5 + 1) {
			fRec8[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec12[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2048; l7 = l7 + 1) {
			fRec11[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec15[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2048; l9 = l9 + 1) {
			fRec14[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec18[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2048; l11 = l11 + 1) {
			fRec17[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec21[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 4096; l13 = l13 + 1) {
			fRec20[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec24[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 4096; l15 = l15 + 1) {
			fRec23[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 1024; l16 = l16 + 1) {
			fVec0[l16] = 0.0f;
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
	virtual Fr_resroom* clone() {
		return new Fr_resroom();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Root", &fHslider0, FAUSTFLOAT(1.1e+02f), FAUSTFLOAT(55.0f), FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(0.385f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(5e+03f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.2f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(0.96f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.995f), FAUSTFLOAT(0.000195f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::max<float>(0.0f, std::min<float>(fConst4 / fSlow0, fConst5));
		int iSlow2 = int(std::min<float>(fConst3, fSlow1));
		int iSlow3 = std::min<int>(iConst2, std::max<int>(0, iSlow2 + 1)) + 1;
		float fSlow4 = std::floor(fSlow1);
		float fSlow5 = fSlow1 - fSlow4;
		int iSlow6 = std::min<int>(iConst2, std::max<int>(0, iSlow2)) + 1;
		float fSlow7 = fSlow4 + (1.0f - fSlow1);
		float fSlow8 = float(fHslider1);
		float fSlow9 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * float(fHslider2), 1.5676547f)));
		float fSlow10 = fSlow9 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow9 + 1.0f));
		float fSlow11 = 2.0f * fSlow10;
		float fSlow12 = std::max<float>(0.0f, std::min<float>(fConst7 / fSlow0, fConst5));
		int iSlow13 = int(std::min<float>(fConst3, fSlow12));
		int iSlow14 = std::min<int>(iConst2, std::max<int>(0, iSlow13 + 1)) + 1;
		float fSlow15 = std::floor(fSlow12);
		float fSlow16 = fSlow12 - fSlow15;
		int iSlow17 = std::min<int>(iConst2, std::max<int>(0, iSlow13)) + 1;
		float fSlow18 = fSlow15 + (1.0f - fSlow12);
		float fSlow19 = std::max<float>(0.0f, std::min<float>(fConst8 / fSlow0, fConst5));
		int iSlow20 = int(std::min<float>(fConst3, fSlow19));
		int iSlow21 = std::min<int>(iConst2, std::max<int>(0, iSlow20 + 1)) + 1;
		float fSlow22 = std::floor(fSlow19);
		float fSlow23 = fSlow19 - fSlow22;
		int iSlow24 = std::min<int>(iConst2, std::max<int>(0, iSlow20)) + 1;
		float fSlow25 = fSlow22 + (1.0f - fSlow19);
		float fSlow26 = std::max<float>(0.0f, std::min<float>(fConst9 / fSlow0, fConst5));
		int iSlow27 = int(std::min<float>(fConst3, fSlow26));
		int iSlow28 = std::min<int>(iConst2, std::max<int>(0, iSlow27 + 1)) + 1;
		float fSlow29 = std::floor(fSlow26);
		float fSlow30 = fSlow26 - fSlow29;
		int iSlow31 = std::min<int>(iConst2, std::max<int>(0, iSlow27)) + 1;
		float fSlow32 = fSlow29 + (1.0f - fSlow26);
		float fSlow33 = std::max<float>(0.0f, std::min<float>(fConst10 / fSlow0, fConst5));
		int iSlow34 = int(std::min<float>(fConst3, fSlow33));
		int iSlow35 = std::min<int>(iConst2, std::max<int>(0, iSlow34 + 1)) + 1;
		float fSlow36 = std::floor(fSlow33);
		float fSlow37 = fSlow33 - fSlow36;
		int iSlow38 = std::min<int>(iConst2, std::max<int>(0, iSlow34)) + 1;
		float fSlow39 = fSlow36 + (1.0f - fSlow33);
		float fSlow40 = std::max<float>(0.0f, std::min<float>(fConst1 / fSlow0, fConst5));
		int iSlow41 = int(std::min<float>(fConst3, fSlow40));
		int iSlow42 = std::min<int>(iConst2, std::max<int>(0, iSlow41 + 1)) + 1;
		float fSlow43 = std::floor(fSlow40);
		float fSlow44 = fSlow40 - fSlow43;
		int iSlow45 = std::min<int>(iConst2, std::max<int>(0, iSlow41)) + 1;
		float fSlow46 = fSlow43 + (1.0f - fSlow40);
		float fSlow47 = std::max<float>(0.0f, std::min<float>(fConst11 / fSlow0, fConst5));
		int iSlow48 = int(std::min<float>(fConst3, fSlow47));
		int iSlow49 = std::min<int>(iConst2, std::max<int>(0, iSlow48 + 1)) + 1;
		float fSlow50 = std::floor(fSlow47);
		float fSlow51 = fSlow47 - fSlow50;
		int iSlow52 = std::min<int>(iConst2, std::max<int>(0, iSlow48)) + 1;
		float fSlow53 = fSlow50 + (1.0f - fSlow47);
		float fSlow54 = std::max<float>(0.0f, std::min<float>(fConst0 / fSlow0, fConst5));
		int iSlow55 = int(std::min<float>(fConst3, fSlow54));
		int iSlow56 = std::min<int>(iConst2, std::max<int>(0, iSlow55 + 1)) + 1;
		float fSlow57 = std::floor(fSlow54);
		float fSlow58 = fSlow54 - fSlow57;
		int iSlow59 = std::min<int>(iConst2, std::max<int>(0, iSlow55)) + 1;
		float fSlow60 = fSlow57 + (1.0f - fSlow54);
		float fSlow61 = float(fHslider3);
		float fSlow62 = 1.0f - fSlow61;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = 0.5f * (fTemp1 + fTemp0);
			float fTemp3 = fTemp2 + fSlow8 * (fSlow7 * fRec2[(IOTA0 - iSlow6) & 1023] + fSlow5 * fRec2[(IOTA0 - iSlow3) & 1023]) - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow11 * fTemp3;
			float fRec4 = fRec3[1] + fSlow10 * fTemp3;
			fRec2[IOTA0 & 1023] = fRec4;
			float fTemp4 = fTemp2 + fSlow8 * (fSlow18 * fRec5[(IOTA0 - iSlow17) & 1023] + fSlow16 * fRec5[(IOTA0 - iSlow14) & 1023]) - fRec6[1];
			fRec6[0] = fRec6[1] + fSlow11 * fTemp4;
			float fRec7 = fRec6[1] + fSlow10 * fTemp4;
			fRec5[IOTA0 & 1023] = fRec7;
			float fTemp5 = fTemp2 + fSlow8 * (fSlow25 * fRec8[(IOTA0 - iSlow24) & 1023] + fSlow23 * fRec8[(IOTA0 - iSlow21) & 1023]) - fRec9[1];
			fRec9[0] = fRec9[1] + fSlow11 * fTemp5;
			float fRec10 = fRec9[1] + fSlow10 * fTemp5;
			fRec8[IOTA0 & 1023] = fRec10;
			float fTemp6 = fTemp2 + fSlow8 * (fSlow32 * fRec11[(IOTA0 - iSlow31) & 2047] + fSlow30 * fRec11[(IOTA0 - iSlow28) & 2047]) - fRec12[1];
			fRec12[0] = fRec12[1] + fSlow11 * fTemp6;
			float fRec13 = fRec12[1] + fSlow10 * fTemp6;
			fRec11[IOTA0 & 2047] = fRec13;
			float fTemp7 = fTemp2 + fSlow8 * (fSlow39 * fRec14[(IOTA0 - iSlow38) & 2047] + fSlow37 * fRec14[(IOTA0 - iSlow35) & 2047]) - fRec15[1];
			fRec15[0] = fRec15[1] + fSlow11 * fTemp7;
			float fRec16 = fRec15[1] + fSlow10 * fTemp7;
			fRec14[IOTA0 & 2047] = fRec16;
			float fTemp8 = fTemp2 + fSlow8 * (fSlow46 * fRec17[(IOTA0 - iSlow45) & 2047] + fSlow44 * fRec17[(IOTA0 - iSlow42) & 2047]) - fRec18[1];
			fRec18[0] = fRec18[1] + fSlow11 * fTemp8;
			float fRec19 = fRec18[1] + fSlow10 * fTemp8;
			fRec17[IOTA0 & 2047] = fRec19;
			float fTemp9 = fTemp2 + fSlow8 * (fSlow53 * fRec20[(IOTA0 - iSlow52) & 4095] + fSlow51 * fRec20[(IOTA0 - iSlow49) & 4095]) - fRec21[1];
			fRec21[0] = fRec21[1] + fSlow11 * fTemp9;
			float fRec22 = fRec21[1] + fSlow10 * fTemp9;
			fRec20[IOTA0 & 4095] = fRec22;
			float fTemp10 = fSlow8 * (fSlow60 * fRec23[(IOTA0 - iSlow59) & 4095] + fSlow58 * fRec23[(IOTA0 - iSlow56) & 4095]) + fTemp2 - fRec24[1];
			fRec24[0] = fRec24[1] + fSlow11 * fTemp10;
			float fRec25 = fRec24[1] + fSlow10 * fTemp10;
			fRec23[IOTA0 & 4095] = fRec25;
			float fTemp11 = 0.09f * (fRec23[IOTA0 & 4095] + fRec20[IOTA0 & 4095] + fRec17[IOTA0 & 2047] + fRec14[IOTA0 & 2047] + fRec11[IOTA0 & 2047] + fRec8[IOTA0 & 1023] + fRec5[IOTA0 & 1023] + fRec2[IOTA0 & 1023]) - 0.6f * fRec0[1];
			fVec0[IOTA0 & 1023] = fTemp11;
			fRec0[0] = fVec0[(IOTA0 - 876) & 1023];
			float fRec1 = 0.6f * fTemp11;
			float fTemp12 = fSlow61 * (fRec1 + fRec0[1]);
			output0[i0] = FAUSTFLOAT(fSlow62 * fTemp1 + fTemp12);
			output1[i0] = FAUSTFLOAT(fTemp12 + fSlow62 * fTemp0);
			IOTA0 = IOTA0 + 1;
			fRec3[1] = fRec3[0];
			fRec6[1] = fRec6[0];
			fRec9[1] = fRec9[0];
			fRec12[1] = fRec12[0];
			fRec15[1] = fRec15[0];
			fRec18[1] = fRec18[0];
			fRec21[1] = fRec21[0];
			fRec24[1] = fRec24[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFr_resroom()    { return new Fr_resroom(); }

static float Fr_nonlin_faustpower2_f(float value) {
	return value * value;
}
class Fr_nonlin : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	int IOTA0;
	float fVec0[131072];
	int iConst5;
	float fConst6;
	FAUSTFLOAT fHslider2;
	float fConst7;
	float fConst8;
	float fConst9;
	float fConst10;
	float fConst11;
	float fConst12;
	float fConst13;
	float fConst14;
	float fConst15;
	float fConst16;
	float fConst17;
	float fConst18;
	float fConst19;
	float fConst20;
	float fConst21;
	float fConst22;
	float fConst23;
	float fConst24;
	float fConst25;
	float fConst26;
	float fConst27;
	float fConst28;
	float fConst29;
	float fConst30;
	float fConst31;
	float fConst32;
	float fConst33;
	float fConst34;
	float fConst35;
	float fConst36;
	float fConst37;
	float fConst38;
	int iConst41;
	float fConst43;
	int iConst44;
	float fConst45;
	float fConst46;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider3;
	float fVec1[131072];
	float fRec3[2];
	float fRec4[2];
 public:
	Fr_nonlin() {}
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
		fConst2 = 2.0f * fConst0;
		fConst3 = 0.5f / fConst0;
		float fConst4 = 0.5f * fConst0;
		iConst5 = int(fConst4) + 1;
		fConst6 = float(iConst5);
		fConst7 = 0.9340375f * fConst0;
		fConst8 = fConst4 + -2.0f;
		fConst9 = 0.832025f * fConst0;
		fConst10 = 0.7536f * fConst0;
		fConst11 = 0.6828375f * fConst0;
		fConst12 = 0.580825f * fConst0;
		fConst13 = 0.4788125f * fConst0;
		fConst14 = 0.4316375f * fConst0;
		fConst15 = 0.329625f * fConst0;
		fConst16 = 0.2276125f * fConst0;
		fConst17 = 0.1804375f * fConst0;
		fConst18 = 0.078425f * fConst0;
		fConst19 = 0.2512f * fConst0;
		fConst20 = 0.5024f * fConst0;
		fConst21 = 0.7300125f * fConst0;
		fConst22 = 0.8556125f * fConst0;
		fConst23 = 0.9812125f * fConst0;
		fConst24 = 0.957625f * fConst0;
		fConst25 = 0.8792f * fConst0;
		fConst26 = 0.8084375f * fConst0;
		fConst27 = 0.706425f * fConst0;
		fConst28 = 0.628f * fConst0;
		fConst29 = 0.6044125f * fConst0;
		fConst30 = 0.5572375f * fConst0;
		fConst31 = 0.455225f * fConst0;
		fConst32 = 0.3768f * fConst0;
		fConst33 = 0.3532125f * fConst0;
		fConst34 = 0.3060375f * fConst0;
		fConst35 = 0.204025f * fConst0;
		fConst36 = 0.1256f * fConst0;
		fConst37 = 0.1020125f * fConst0;
		fConst38 = 0.0548375f * fConst0;
		float fConst39 = std::max<float>(0.0f, std::min<float>(0.0f, fConst8));
		int iConst40 = int(std::min<float>(fConst6, fConst39));
		iConst41 = std::min<int>(iConst5, std::max<int>(0, iConst40 + 1));
		float fConst42 = std::floor(fConst39);
		fConst43 = fConst39 - fConst42;
		iConst44 = std::min<int>(iConst5, std::max<int>(0, iConst40));
		fConst45 = fConst42 + (1.0f - fConst39);
		fConst46 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(8e+03f);
		fHslider1 = FAUSTFLOAT(1.2e+02f);
		fHslider2 = FAUSTFLOAT(0.22f);
		fHslider3 = FAUSTFLOAT(0.45f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 131072; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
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
	virtual Fr_nonlin* clone() {
		return new Fr_nonlin();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider3, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Low cut", &fHslider1, FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(0.77f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("High cut", &fHslider0, FAUSTFLOAT(8e+03f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(14.5f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider2, FAUSTFLOAT(0.22f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.49f), FAUSTFLOAT(0.00044f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fConst2 * fSlow0;
		float fSlow2 = std::sqrt(fConst2 * fSlow0 * std::min<float>(fSlow1, fConst2 * std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider1), 1.5676547f)))));
		float fSlow3 = Fr_nonlin_faustpower2_f(fSlow2);
		float fSlow4 = std::max<float>(std::max<float>(0.0f, fSlow1 - fSlow3 / std::max<float>(fSlow1, 1.1754944e-38f)), 0.0005f * fSlow2);
		float fSlow5 = fSlow4 + fConst3 * fSlow3;
		float fSlow6 = float(fHslider2);
		float fSlow7 = std::max<float>(0.0f, std::min<float>(fConst7 * fSlow6, fConst8));
		int iSlow8 = int(std::min<float>(fConst6, fSlow7));
		int iSlow9 = std::min<int>(iConst5, std::max<int>(0, iSlow8));
		float fSlow10 = std::floor(fSlow7);
		float fSlow11 = fSlow10 + (1.0f - fSlow7);
		float fSlow12 = std::max<float>(0.0f, std::min<float>(fConst9 * fSlow6, fConst8));
		int iSlow13 = int(std::min<float>(fConst6, fSlow12));
		int iSlow14 = std::min<int>(iConst5, std::max<int>(0, iSlow13));
		float fSlow15 = std::floor(fSlow12);
		float fSlow16 = fSlow15 + (1.0f - fSlow12);
		float fSlow17 = std::max<float>(0.0f, std::min<float>(fConst10 * fSlow6, fConst8));
		int iSlow18 = int(std::min<float>(fConst6, fSlow17));
		int iSlow19 = std::min<int>(iConst5, std::max<int>(0, iSlow18));
		float fSlow20 = std::floor(fSlow17);
		float fSlow21 = fSlow20 + (1.0f - fSlow17);
		float fSlow22 = std::max<float>(0.0f, std::min<float>(fConst11 * fSlow6, fConst8));
		int iSlow23 = int(std::min<float>(fConst6, fSlow22));
		int iSlow24 = std::min<int>(iConst5, std::max<int>(0, iSlow23));
		float fSlow25 = std::floor(fSlow22);
		float fSlow26 = fSlow25 + (1.0f - fSlow22);
		float fSlow27 = std::max<float>(0.0f, std::min<float>(fConst12 * fSlow6, fConst8));
		int iSlow28 = int(std::min<float>(fConst6, fSlow27));
		int iSlow29 = std::min<int>(iConst5, std::max<int>(0, iSlow28));
		float fSlow30 = std::floor(fSlow27);
		float fSlow31 = fSlow30 + (1.0f - fSlow27);
		float fSlow32 = std::max<float>(0.0f, std::min<float>(fConst13 * fSlow6, fConst8));
		int iSlow33 = int(std::min<float>(fConst6, fSlow32));
		int iSlow34 = std::min<int>(iConst5, std::max<int>(0, iSlow33));
		float fSlow35 = std::floor(fSlow32);
		float fSlow36 = fSlow35 + (1.0f - fSlow32);
		float fSlow37 = std::max<float>(0.0f, std::min<float>(fConst14 * fSlow6, fConst8));
		int iSlow38 = int(std::min<float>(fConst6, fSlow37));
		int iSlow39 = std::min<int>(iConst5, std::max<int>(0, iSlow38));
		float fSlow40 = std::floor(fSlow37);
		float fSlow41 = fSlow40 + (1.0f - fSlow37);
		float fSlow42 = std::max<float>(0.0f, std::min<float>(fConst15 * fSlow6, fConst8));
		int iSlow43 = int(std::min<float>(fConst6, fSlow42));
		int iSlow44 = std::min<int>(iConst5, std::max<int>(0, iSlow43));
		float fSlow45 = std::floor(fSlow42);
		float fSlow46 = fSlow45 + (1.0f - fSlow42);
		float fSlow47 = std::max<float>(0.0f, std::min<float>(fConst16 * fSlow6, fConst8));
		int iSlow48 = int(std::min<float>(fConst6, fSlow47));
		int iSlow49 = std::min<int>(iConst5, std::max<int>(0, iSlow48));
		float fSlow50 = std::floor(fSlow47);
		float fSlow51 = fSlow50 + (1.0f - fSlow47);
		float fSlow52 = std::max<float>(0.0f, std::min<float>(fConst17 * fSlow6, fConst8));
		int iSlow53 = int(std::min<float>(fConst6, fSlow52));
		int iSlow54 = std::min<int>(iConst5, std::max<int>(0, iSlow53));
		float fSlow55 = std::floor(fSlow52);
		float fSlow56 = fSlow55 + (1.0f - fSlow52);
		float fSlow57 = std::max<float>(0.0f, std::min<float>(fConst18 * fSlow6, fConst8));
		int iSlow58 = int(std::min<float>(fConst6, fSlow57));
		int iSlow59 = std::min<int>(iConst5, std::max<int>(0, iSlow58 + 1));
		float fSlow60 = std::floor(fSlow57);
		float fSlow61 = fSlow57 - fSlow60;
		int iSlow62 = std::min<int>(iConst5, std::max<int>(0, iSlow58));
		float fSlow63 = fSlow60 + (1.0f - fSlow57);
		int iSlow64 = std::min<int>(iConst5, std::max<int>(0, iSlow53 + 1));
		float fSlow65 = fSlow52 - fSlow55;
		int iSlow66 = std::min<int>(iConst5, std::max<int>(0, iSlow48 + 1));
		float fSlow67 = fSlow47 - fSlow50;
		float fSlow68 = std::max<float>(0.0f, std::min<float>(fConst19 * fSlow6, fConst8));
		int iSlow69 = int(std::min<float>(fConst6, fSlow68));
		int iSlow70 = std::min<int>(iConst5, std::max<int>(0, iSlow69));
		float fSlow71 = std::floor(fSlow68);
		float fSlow72 = fSlow71 + (1.0f - fSlow68);
		int iSlow73 = std::min<int>(iConst5, std::max<int>(0, iSlow69 + 1));
		float fSlow74 = fSlow68 - fSlow71;
		int iSlow75 = std::min<int>(iConst5, std::max<int>(0, iSlow43 + 1));
		float fSlow76 = fSlow42 - fSlow45;
		int iSlow77 = std::min<int>(iConst5, std::max<int>(0, iSlow38 + 1));
		float fSlow78 = fSlow37 - fSlow40;
		int iSlow79 = std::min<int>(iConst5, std::max<int>(0, iSlow33 + 1));
		float fSlow80 = fSlow32 - fSlow35;
		float fSlow81 = std::max<float>(0.0f, std::min<float>(fConst20 * fSlow6, fConst8));
		int iSlow82 = int(std::min<float>(fConst6, fSlow81));
		int iSlow83 = std::min<int>(iConst5, std::max<int>(0, iSlow82));
		float fSlow84 = std::floor(fSlow81);
		float fSlow85 = fSlow84 + (1.0f - fSlow81);
		int iSlow86 = std::min<int>(iConst5, std::max<int>(0, iSlow82 + 1));
		float fSlow87 = fSlow81 - fSlow84;
		int iSlow88 = std::min<int>(iConst5, std::max<int>(0, iSlow28 + 1));
		float fSlow89 = fSlow27 - fSlow30;
		int iSlow90 = std::min<int>(iConst5, std::max<int>(0, iSlow23 + 1));
		float fSlow91 = fSlow22 - fSlow25;
		float fSlow92 = std::max<float>(0.0f, std::min<float>(fConst21 * fSlow6, fConst8));
		int iSlow93 = int(std::min<float>(fConst6, fSlow92));
		int iSlow94 = std::min<int>(iConst5, std::max<int>(0, iSlow93));
		float fSlow95 = std::floor(fSlow92);
		float fSlow96 = fSlow95 + (1.0f - fSlow92);
		int iSlow97 = std::min<int>(iConst5, std::max<int>(0, iSlow93 + 1));
		float fSlow98 = fSlow92 - fSlow95;
		int iSlow99 = std::min<int>(iConst5, std::max<int>(0, iSlow18 + 1));
		float fSlow100 = fSlow17 - fSlow20;
		int iSlow101 = std::min<int>(iConst5, std::max<int>(0, iSlow13 + 1));
		float fSlow102 = fSlow12 - fSlow15;
		float fSlow103 = std::max<float>(0.0f, std::min<float>(fConst22 * fSlow6, fConst8));
		int iSlow104 = int(std::min<float>(fConst6, fSlow103));
		int iSlow105 = std::min<int>(iConst5, std::max<int>(0, iSlow104));
		float fSlow106 = std::floor(fSlow103);
		float fSlow107 = fSlow106 + (1.0f - fSlow103);
		int iSlow108 = std::min<int>(iConst5, std::max<int>(0, iSlow104 + 1));
		float fSlow109 = fSlow103 - fSlow106;
		int iSlow110 = std::min<int>(iConst5, std::max<int>(0, iSlow8 + 1));
		float fSlow111 = fSlow7 - fSlow10;
		float fSlow112 = std::max<float>(0.0f, std::min<float>(fConst23 * fSlow6, fConst8));
		int iSlow113 = int(std::min<float>(fConst6, fSlow112));
		int iSlow114 = std::min<int>(iConst5, std::max<int>(0, iSlow113 + 1));
		float fSlow115 = std::floor(fSlow112);
		float fSlow116 = fSlow112 - fSlow115;
		float fSlow117 = std::max<float>(0.0f, std::min<float>(fConst24 * fSlow6, fConst8));
		int iSlow118 = int(std::min<float>(fConst6, fSlow117));
		int iSlow119 = std::min<int>(iConst5, std::max<int>(0, iSlow118));
		float fSlow120 = std::floor(fSlow117);
		float fSlow121 = fSlow120 + (1.0f - fSlow117);
		float fSlow122 = std::max<float>(0.0f, std::min<float>(fConst25 * fSlow6, fConst8));
		int iSlow123 = int(std::min<float>(fConst6, fSlow122));
		int iSlow124 = std::min<int>(iConst5, std::max<int>(0, iSlow123));
		float fSlow125 = std::floor(fSlow122);
		float fSlow126 = fSlow125 + (1.0f - fSlow122);
		float fSlow127 = std::max<float>(0.0f, std::min<float>(fConst26 * fSlow6, fConst8));
		int iSlow128 = int(std::min<float>(fConst6, fSlow127));
		int iSlow129 = std::min<int>(iConst5, std::max<int>(0, iSlow128));
		float fSlow130 = std::floor(fSlow127);
		float fSlow131 = fSlow130 + (1.0f - fSlow127);
		float fSlow132 = std::max<float>(0.0f, std::min<float>(fConst27 * fSlow6, fConst8));
		int iSlow133 = int(std::min<float>(fConst6, fSlow132));
		int iSlow134 = std::min<int>(iConst5, std::max<int>(0, iSlow133));
		float fSlow135 = std::floor(fSlow132);
		float fSlow136 = fSlow135 + (1.0f - fSlow132);
		float fSlow137 = std::max<float>(0.0f, std::min<float>(fConst28 * fSlow6, fConst8));
		int iSlow138 = int(std::min<float>(fConst6, fSlow137));
		int iSlow139 = std::min<int>(iConst5, std::max<int>(0, iSlow138));
		float fSlow140 = std::floor(fSlow137);
		float fSlow141 = fSlow140 + (1.0f - fSlow137);
		float fSlow142 = std::max<float>(0.0f, std::min<float>(fConst29 * fSlow6, fConst8));
		int iSlow143 = int(std::min<float>(fConst6, fSlow142));
		int iSlow144 = std::min<int>(iConst5, std::max<int>(0, iSlow143));
		float fSlow145 = std::floor(fSlow142);
		float fSlow146 = fSlow145 + (1.0f - fSlow142);
		float fSlow147 = std::max<float>(0.0f, std::min<float>(fConst30 * fSlow6, fConst8));
		int iSlow148 = int(std::min<float>(fConst6, fSlow147));
		int iSlow149 = std::min<int>(iConst5, std::max<int>(0, iSlow148));
		float fSlow150 = std::floor(fSlow147);
		float fSlow151 = fSlow150 + (1.0f - fSlow147);
		float fSlow152 = std::max<float>(0.0f, std::min<float>(fConst31 * fSlow6, fConst8));
		int iSlow153 = int(std::min<float>(fConst6, fSlow152));
		int iSlow154 = std::min<int>(iConst5, std::max<int>(0, iSlow153));
		float fSlow155 = std::floor(fSlow152);
		float fSlow156 = fSlow155 + (1.0f - fSlow152);
		float fSlow157 = std::max<float>(0.0f, std::min<float>(fConst32 * fSlow6, fConst8));
		int iSlow158 = int(std::min<float>(fConst6, fSlow157));
		int iSlow159 = std::min<int>(iConst5, std::max<int>(0, iSlow158));
		float fSlow160 = std::floor(fSlow157);
		float fSlow161 = fSlow160 + (1.0f - fSlow157);
		float fSlow162 = std::max<float>(0.0f, std::min<float>(fConst33 * fSlow6, fConst8));
		int iSlow163 = int(std::min<float>(fConst6, fSlow162));
		int iSlow164 = std::min<int>(iConst5, std::max<int>(0, iSlow163));
		float fSlow165 = std::floor(fSlow162);
		float fSlow166 = fSlow165 + (1.0f - fSlow162);
		float fSlow167 = std::max<float>(0.0f, std::min<float>(fConst34 * fSlow6, fConst8));
		int iSlow168 = int(std::min<float>(fConst6, fSlow167));
		int iSlow169 = std::min<int>(iConst5, std::max<int>(0, iSlow168));
		float fSlow170 = std::floor(fSlow167);
		float fSlow171 = fSlow170 + (1.0f - fSlow167);
		float fSlow172 = std::max<float>(0.0f, std::min<float>(fConst35 * fSlow6, fConst8));
		int iSlow173 = int(std::min<float>(fConst6, fSlow172));
		int iSlow174 = std::min<int>(iConst5, std::max<int>(0, iSlow173));
		float fSlow175 = std::floor(fSlow172);
		float fSlow176 = fSlow175 + (1.0f - fSlow172);
		float fSlow177 = std::max<float>(0.0f, std::min<float>(fConst36 * fSlow6, fConst8));
		int iSlow178 = int(std::min<float>(fConst6, fSlow177));
		int iSlow179 = std::min<int>(iConst5, std::max<int>(0, iSlow178));
		float fSlow180 = std::floor(fSlow177);
		float fSlow181 = fSlow180 + (1.0f - fSlow177);
		float fSlow182 = std::max<float>(0.0f, std::min<float>(fConst37 * fSlow6, fConst8));
		int iSlow183 = int(std::min<float>(fConst6, fSlow182));
		int iSlow184 = std::min<int>(iConst5, std::max<int>(0, iSlow183));
		float fSlow185 = std::floor(fSlow182);
		float fSlow186 = fSlow185 + (1.0f - fSlow182);
		float fSlow187 = std::max<float>(0.0f, std::min<float>(fConst38 * fSlow6, fConst8));
		int iSlow188 = int(std::min<float>(fConst6, fSlow187));
		int iSlow189 = std::min<int>(iConst5, std::max<int>(0, iSlow188));
		float fSlow190 = std::floor(fSlow187);
		float fSlow191 = fSlow190 + (1.0f - fSlow187);
		int iSlow192 = std::min<int>(iConst5, std::max<int>(0, iSlow188 + 1));
		float fSlow193 = fSlow187 - fSlow190;
		int iSlow194 = std::min<int>(iConst5, std::max<int>(0, iSlow183 + 1));
		float fSlow195 = fSlow182 - fSlow185;
		int iSlow196 = std::min<int>(iConst5, std::max<int>(0, iSlow178 + 1));
		float fSlow197 = fSlow177 - fSlow180;
		int iSlow198 = std::min<int>(iConst5, std::max<int>(0, iSlow173 + 1));
		float fSlow199 = fSlow172 - fSlow175;
		int iSlow200 = std::min<int>(iConst5, std::max<int>(0, iSlow168 + 1));
		float fSlow201 = fSlow167 - fSlow170;
		int iSlow202 = std::min<int>(iConst5, std::max<int>(0, iSlow163 + 1));
		float fSlow203 = fSlow162 - fSlow165;
		int iSlow204 = std::min<int>(iConst5, std::max<int>(0, iSlow158 + 1));
		float fSlow205 = fSlow157 - fSlow160;
		int iSlow206 = std::min<int>(iConst5, std::max<int>(0, iSlow153 + 1));
		float fSlow207 = fSlow152 - fSlow155;
		int iSlow208 = std::min<int>(iConst5, std::max<int>(0, iSlow148 + 1));
		float fSlow209 = fSlow147 - fSlow150;
		int iSlow210 = std::min<int>(iConst5, std::max<int>(0, iSlow143 + 1));
		float fSlow211 = fSlow142 - fSlow145;
		int iSlow212 = std::min<int>(iConst5, std::max<int>(0, iSlow138 + 1));
		float fSlow213 = fSlow137 - fSlow140;
		int iSlow214 = std::min<int>(iConst5, std::max<int>(0, iSlow133 + 1));
		float fSlow215 = fSlow132 - fSlow135;
		int iSlow216 = std::min<int>(iConst5, std::max<int>(0, iSlow128 + 1));
		float fSlow217 = fSlow127 - fSlow130;
		int iSlow218 = std::min<int>(iConst5, std::max<int>(0, iSlow123 + 1));
		float fSlow219 = fSlow122 - fSlow125;
		int iSlow220 = std::min<int>(iConst5, std::max<int>(0, iSlow118 + 1));
		float fSlow221 = fSlow117 - fSlow120;
		int iSlow222 = std::min<int>(iConst5, std::max<int>(0, iSlow113));
		float fSlow223 = fSlow115 + (1.0f - fSlow112);
		float fSlow224 = 0.22f * fSlow4;
		float fSlow225 = std::max<float>(1.1754944e-38f, std::max<float>(fSlow2, fSlow4));
		float fSlow226 = 1.0f / fSlow225;
		float fSlow227 = fConst3 * fSlow5 + 1.0f;
		float fSlow228 = fSlow225 / fSlow227;
		float fSlow229 = fConst46 * fSlow228;
		float fSlow230 = fConst3 * fSlow228;
		float fSlow231 = fSlow3 / fSlow225;
		float fSlow232 = fConst46 * fSlow231;
		float fSlow233 = float(fHslider3);
		float fSlow234 = 1.0f - fSlow233;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[IOTA0 & 131071] = fTemp0;
			float fTemp1 = fSlow226 * (fSlow224 * (fSlow223 * fVec0[(IOTA0 - iSlow222) & 131071] + fSlow221 * fVec0[(IOTA0 - iSlow220) & 131071] + fSlow219 * fVec0[(IOTA0 - iSlow218) & 131071] + fSlow217 * fVec0[(IOTA0 - iSlow216) & 131071] + fSlow215 * fVec0[(IOTA0 - iSlow214) & 131071] + fSlow213 * fVec0[(IOTA0 - iSlow212) & 131071] + fSlow211 * fVec0[(IOTA0 - iSlow210) & 131071] + fSlow209 * fVec0[(IOTA0 - iSlow208) & 131071] + fSlow207 * fVec0[(IOTA0 - iSlow206) & 131071] + fSlow205 * fVec0[(IOTA0 - iSlow204) & 131071] + fSlow203 * fVec0[(IOTA0 - iSlow202) & 131071] + fSlow201 * fVec0[(IOTA0 - iSlow200) & 131071] + fSlow199 * fVec0[(IOTA0 - iSlow198) & 131071] + fSlow197 * fVec0[(IOTA0 - iSlow196) & 131071] + fSlow195 * fVec0[(IOTA0 - iSlow194) & 131071] + fSlow193 * fVec0[(IOTA0 - iSlow192) & 131071] + fConst45 * fVec0[(IOTA0 - iConst44) & 131071] + fConst43 * fVec0[(IOTA0 - iConst41) & 131071] + fSlow191 * fVec0[(IOTA0 - iSlow189) & 131071] + fSlow186 * fVec0[(IOTA0 - iSlow184) & 131071] + fSlow181 * fVec0[(IOTA0 - iSlow179) & 131071] + fSlow176 * fVec0[(IOTA0 - iSlow174) & 131071] + fSlow171 * fVec0[(IOTA0 - iSlow169) & 131071] + fSlow166 * fVec0[(IOTA0 - iSlow164) & 131071] + fSlow161 * fVec0[(IOTA0 - iSlow159) & 131071] + fSlow156 * fVec0[(IOTA0 - iSlow154) & 131071] + fSlow151 * fVec0[(IOTA0 - iSlow149) & 131071] + fSlow146 * fVec0[(IOTA0 - iSlow144) & 131071] + fSlow141 * fVec0[(IOTA0 - iSlow139) & 131071] + fSlow136 * fVec0[(IOTA0 - iSlow134) & 131071] + fSlow131 * fVec0[(IOTA0 - iSlow129) & 131071] + fSlow126 * fVec0[(IOTA0 - iSlow124) & 131071] + fSlow121 * fVec0[(IOTA0 - iSlow119) & 131071] + fSlow116 * fVec0[(IOTA0 - iSlow114) & 131071] - (fSlow111 * fVec0[(IOTA0 - iSlow110) & 131071] + fSlow109 * fVec0[(IOTA0 - iSlow108) & 131071] + fSlow107 * fVec0[(IOTA0 - iSlow105) & 131071] + fSlow102 * fVec0[(IOTA0 - iSlow101) & 131071] + fSlow100 * fVec0[(IOTA0 - iSlow99) & 131071] + fSlow98 * fVec0[(IOTA0 - iSlow97) & 131071] + fSlow96 * fVec0[(IOTA0 - iSlow94) & 131071] + fSlow91 * fVec0[(IOTA0 - iSlow90) & 131071] + fSlow89 * fVec0[(IOTA0 - iSlow88) & 131071] + fSlow87 * fVec0[(IOTA0 - iSlow86) & 131071] + fSlow85 * fVec0[(IOTA0 - iSlow83) & 131071] + fSlow80 * fVec0[(IOTA0 - iSlow79) & 131071] + fSlow78 * fVec0[(IOTA0 - iSlow77) & 131071] + fSlow76 * fVec0[(IOTA0 - iSlow75) & 131071] + fSlow74 * fVec0[(IOTA0 - iSlow73) & 131071] + fSlow72 * fVec0[(IOTA0 - iSlow70) & 131071] + fSlow67 * fVec0[(IOTA0 - iSlow66) & 131071] + fSlow65 * fVec0[(IOTA0 - iSlow64) & 131071] + fSlow63 * fVec0[(IOTA0 - iSlow62) & 131071] + fSlow61 * fVec0[(IOTA0 - iSlow59) & 131071] + fSlow56 * fVec0[(IOTA0 - iSlow54) & 131071] + fSlow51 * fVec0[(IOTA0 - iSlow49) & 131071] + fSlow46 * fVec0[(IOTA0 - iSlow44) & 131071] + fSlow41 * fVec0[(IOTA0 - iSlow39) & 131071] + fSlow36 * fVec0[(IOTA0 - iSlow34) & 131071] + fSlow31 * fVec0[(IOTA0 - iSlow29) & 131071] + fSlow26 * fVec0[(IOTA0 - iSlow24) & 131071] + fSlow21 * fVec0[(IOTA0 - iSlow19) & 131071] + fSlow16 * fVec0[(IOTA0 - iSlow14) & 131071] + fSlow11 * fVec0[(IOTA0 - iSlow9) & 131071])) - fSlow5 * fRec0[1]) - fRec1[1];
			fRec0[0] = fRec0[1] + fSlow229 * fTemp1;
			float fTemp2 = fRec0[1] + fSlow230 * fTemp1;
			fRec1[0] = fRec1[1] + fSlow232 * fTemp2;
			float fRec2 = fTemp2;
			output0[i0] = FAUSTFLOAT(fSlow234 * fTemp0 + fSlow233 * fRec2);
			float fTemp3 = float(input1[i0]);
			fVec1[IOTA0 & 131071] = fTemp3;
			float fTemp4 = fSlow226 * (fSlow224 * (fSlow116 * fVec1[(IOTA0 - iSlow114) & 131071] + fSlow221 * fVec1[(IOTA0 - iSlow220) & 131071] + fSlow126 * fVec1[(IOTA0 - iSlow124) & 131071] + fSlow217 * fVec1[(IOTA0 - iSlow216) & 131071] + fSlow215 * fVec1[(IOTA0 - iSlow214) & 131071] + fSlow141 * fVec1[(IOTA0 - iSlow139) & 131071] + fSlow211 * fVec1[(IOTA0 - iSlow210) & 131071] + fSlow146 * fVec1[(IOTA0 - iSlow144) & 131071] + fSlow209 * fVec1[(IOTA0 - iSlow208) & 131071] + fSlow151 * fVec1[(IOTA0 - iSlow149) & 131071] + fSlow207 * fVec1[(IOTA0 - iSlow206) & 131071] + fSlow156 * fVec1[(IOTA0 - iSlow154) & 131071] + fSlow205 * fVec1[(IOTA0 - iSlow204) & 131071] + fSlow161 * fVec1[(IOTA0 - iSlow159) & 131071] + fSlow166 * fVec1[(IOTA0 - iSlow164) & 131071] + fSlow171 * fVec1[(IOTA0 - iSlow169) & 131071] + fSlow199 * fVec1[(IOTA0 - iSlow198) & 131071] + fSlow197 * fVec1[(IOTA0 - iSlow196) & 131071] + fSlow195 * fVec1[(IOTA0 - iSlow194) & 131071] + fSlow193 * fVec1[(IOTA0 - iSlow192) & 131071] + fConst45 * fVec1[(IOTA0 - iConst44) & 131071] + fConst43 * fVec1[(IOTA0 - iConst41) & 131071] + fSlow191 * fVec1[(IOTA0 - iSlow189) & 131071] + fSlow186 * fVec1[(IOTA0 - iSlow184) & 131071] + fSlow181 * fVec1[(IOTA0 - iSlow179) & 131071] + fSlow176 * fVec1[(IOTA0 - iSlow174) & 131071] + fSlow201 * fVec1[(IOTA0 - iSlow200) & 131071] + fSlow203 * fVec1[(IOTA0 - iSlow202) & 131071] + fSlow213 * fVec1[(IOTA0 - iSlow212) & 131071] + fSlow136 * fVec1[(IOTA0 - iSlow134) & 131071] + fSlow131 * fVec1[(IOTA0 - iSlow129) & 131071] + fSlow219 * fVec1[(IOTA0 - iSlow218) & 131071] + fSlow121 * fVec1[(IOTA0 - iSlow119) & 131071] + fSlow223 * fVec1[(IOTA0 - iSlow222) & 131071] - (fSlow111 * fVec1[(IOTA0 - iSlow110) & 131071] + fSlow109 * fVec1[(IOTA0 - iSlow108) & 131071] + fSlow102 * fVec1[(IOTA0 - iSlow101) & 131071] + fSlow16 * fVec1[(IOTA0 - iSlow14) & 131071] + fSlow100 * fVec1[(IOTA0 - iSlow99) & 131071] + fSlow21 * fVec1[(IOTA0 - iSlow19) & 131071] + fSlow98 * fVec1[(IOTA0 - iSlow97) & 131071] + fSlow96 * fVec1[(IOTA0 - iSlow94) & 131071] + fSlow91 * fVec1[(IOTA0 - iSlow90) & 131071] + fSlow26 * fVec1[(IOTA0 - iSlow24) & 131071] + fSlow89 * fVec1[(IOTA0 - iSlow88) & 131071] + fSlow87 * fVec1[(IOTA0 - iSlow86) & 131071] + fSlow85 * fVec1[(IOTA0 - iSlow83) & 131071] + fSlow80 * fVec1[(IOTA0 - iSlow79) & 131071] + fSlow78 * fVec1[(IOTA0 - iSlow77) & 131071] + fSlow76 * fVec1[(IOTA0 - iSlow75) & 131071] + fSlow74 * fVec1[(IOTA0 - iSlow73) & 131071] + fSlow72 * fVec1[(IOTA0 - iSlow70) & 131071] + fSlow51 * fVec1[(IOTA0 - iSlow49) & 131071] + fSlow65 * fVec1[(IOTA0 - iSlow64) & 131071] + fSlow63 * fVec1[(IOTA0 - iSlow62) & 131071] + fSlow61 * fVec1[(IOTA0 - iSlow59) & 131071] + fSlow56 * fVec1[(IOTA0 - iSlow54) & 131071] + fSlow67 * fVec1[(IOTA0 - iSlow66) & 131071] + fSlow46 * fVec1[(IOTA0 - iSlow44) & 131071] + fSlow41 * fVec1[(IOTA0 - iSlow39) & 131071] + fSlow36 * fVec1[(IOTA0 - iSlow34) & 131071] + fSlow31 * fVec1[(IOTA0 - iSlow29) & 131071] + fSlow107 * fVec1[(IOTA0 - iSlow105) & 131071] + fSlow11 * fVec1[(IOTA0 - iSlow9) & 131071])) - fSlow5 * fRec3[1]) - fRec4[1];
			fRec3[0] = fRec3[1] + fSlow229 * fTemp4;
			float fTemp5 = fRec3[1] + fSlow230 * fTemp4;
			fRec4[0] = fRec4[1] + fSlow232 * fTemp5;
			float fRec5 = fTemp5;
			output1[i0] = FAUSTFLOAT(fSlow234 * fTemp3 + fSlow233 * fRec5);
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
		}
	}
};
dsp* makeFr_nonlin()    { return new Fr_nonlin(); }

/* link with : "" */
class Fd_tapeSIG0 {
  private:
	int iVec1[2];
	int iRec4[2];
  public:
	int getNumInputsFd_tapeSIG0() {
		return 0;
	}
	int getNumOutputsFd_tapeSIG0() {
		return 1;
	}
	void instanceInitFd_tapeSIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec4[l2] = 0;
		}
	}
	void fillFd_tapeSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec4[0] = (iVec1[1] + iRec4[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec4[0]));
			iVec1[1] = iVec1[0];
			iRec4[1] = iRec4[0];
		}
	}
};
static Fd_tapeSIG0* newFd_tapeSIG0() { return (Fd_tapeSIG0*)new Fd_tapeSIG0(); }
static void deleteFd_tapeSIG0(Fd_tapeSIG0* dsp) { delete dsp; }
static float Fd_tape_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Fd_tapeSIG0[65536];
class Fd_tape : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	int IOTA0;
	int iConst8;
	int iConst9;
	int iRec5[2];
	int iRec6[2];
	int iConst13;
	int iConst14;
	int iRec7[2];
	int iRec8[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst15;
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider3;
	float fRec0[131072];
	FAUSTFLOAT fHslider4;
 public:
	Fd_tape() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fd_tapeSIG0* sig0 = newFd_tapeSIG0();
		sig0->instanceInitFd_tapeSIG0(sample_rate);
		sig0->fillFd_tapeSIG0(65536, ftbl0Fd_tapeSIG0);
		deleteFd_tapeSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 3.1415927f / fConst0;
		fConst2 = 2.0f * fConst0;
		fConst3 = 2.0f * fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst4 = 0.5f / fConst0;
		float fConst5 = 5.3f / fConst0;
		float fConst6 = 1.0737418e+09f * (fConst5 - std::rint(fConst5));
		float fConst7 = std::floor(fConst6);
		iConst8 = int(16777216.0f * (fConst6 - fConst7));
		iConst9 = int(fConst7);
		float fConst10 = 0.7f / fConst0;
		float fConst11 = 1.0737418e+09f * (fConst10 - std::rint(fConst10));
		float fConst12 = std::floor(fConst11);
		iConst13 = int(16777216.0f * (fConst11 - fConst12));
		iConst14 = int(fConst12);
		fConst15 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4.5e+03f);
		fHslider1 = FAUSTFLOAT(0.3f);
		fHslider2 = FAUSTFLOAT(0.38f);
		fHslider3 = FAUSTFLOAT(0.45f);
		fHslider4 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		IOTA0 = 0;
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec5[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec6[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec7[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec8[l6] = 0;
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
	virtual Fd_tape* clone() {
		return new Fd_tape();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Level", &fHslider4, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider2, FAUSTFLOAT(0.38f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00147f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Wobble", &fHslider1, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(4.5e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.0f));
		ui_interface->declare(&fHslider3, "5", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider3, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow3 = Fd_tape_faustpower2_f(fSlow2);
		float fSlow4 = std::max<float>(std::max<float>(0.0f, fSlow1 - fSlow3 / std::max<float>(fSlow1, 1.1754944e-38f)), 0.0005f * fSlow2);
		float fSlow5 = fSlow4 + fConst4 * fSlow3;
		float fSlow6 = 0.004f * float(fHslider1);
		float fSlow7 = fConst0 * float(fHslider2);
		float fSlow8 = std::max<float>(1.1754944e-38f, std::max<float>(fSlow2, fSlow4));
		float fSlow9 = 1.0f / fSlow8;
		float fSlow10 = fConst4 * fSlow5 + 1.0f;
		float fSlow11 = fSlow8 / fSlow10;
		float fSlow12 = fConst15 * fSlow11;
		float fSlow13 = fConst4 * fSlow11;
		float fSlow14 = fSlow3 / fSlow8;
		float fSlow15 = fConst15 * fSlow14;
		float fSlow16 = 1.4f * float(fHslider3);
		float fSlow17 = std::max<float>(0.0f, std::min<float>(fSlow7, 1.31e+05f));
		int iSlow18 = int(std::min<float>(131073.0f, fSlow17));
		int iSlow19 = std::min<int>(131073, std::max<int>(0, iSlow18 + 1));
		float fSlow20 = std::floor(fSlow17);
		float fSlow21 = fSlow17 - fSlow20;
		int iSlow22 = std::min<int>(131073, std::max<int>(0, iSlow18));
		float fSlow23 = fSlow20 + (1.0f - fSlow17);
		float fSlow24 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iConst8 + iRec6[1];
			iRec5[0] = ((iTemp0) ? 0 : (iConst9 + iRec5[1] + (iTemp1 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = iConst13 + iRec8[1];
			iRec7[0] = ((iTemp0) ? 0 : (iConst14 + iRec7[1] + (iTemp2 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp0) ? 0 : iTemp2 & 16777215);
			float fTemp3 = std::max<float>(0.0f, std::min<float>(fSlow7 * (fSlow6 * (ftbl0Fd_tapeSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec7[0] >> 6)), 65535))] + 0.4f * ftbl0Fd_tapeSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec5[0] >> 6)), 65535))]) + 1.0f), 1.31e+05f));
			int iTemp4 = int(std::min<float>(131073.0f, fTemp3));
			float fTemp5 = std::floor(fTemp3);
			float fTemp6 = fSlow9 * (fSlow4 * (fRec0[(IOTA0 - (std::min<int>(131073, std::max<int>(0, iTemp4)) + 1)) & 131071] * (fTemp5 + (1.0f - fTemp3)) + (fTemp3 - fTemp5) * fRec0[(IOTA0 - (std::min<int>(131073, std::max<int>(0, iTemp4 + 1)) + 1)) & 131071]) - fSlow5 * fRec1[1]) - fRec2[1];
			fRec1[0] = fRec1[1] + fSlow12 * fTemp6;
			float fTemp7 = fRec1[1] + fSlow13 * fTemp6;
			fRec2[0] = fRec2[1] + fSlow15 * fTemp7;
			float fRec3 = fTemp7;
			float fTemp8 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			fRec0[IOTA0 & 131071] = fTemp8 + tanhf(fSlow16 * fRec3);
			float fTemp9 = fTemp8 + fSlow24 * (fSlow23 * fRec0[(IOTA0 - iSlow22) & 131071] + fSlow21 * fRec0[(IOTA0 - iSlow19) & 131071]);
			output0[i0] = FAUSTFLOAT(fTemp9);
			output1[i0] = FAUSTFLOAT(fTemp9);
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFd_tape()    { return new Fd_tape(); }

/* link with : "" */
class Fd_bucket : public dsp {
 private:
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	float fConst3;
	int IOTA0;
	FAUSTFLOAT fHslider1;
	float fRec9[2];
	float fRec6[2];
	float fRec7[2];
	FAUSTFLOAT fHslider2;
	float fRec5[131072];
	float fConst4;
	float fConst5;
	float fRec3[2];
	float fConst6;
	float fConst7;
	float fRec0[2];
	float fConst8;
	float fRec1[2];
	FAUSTFLOAT fHslider3;
	float fRec20[2];
	float fRec17[2];
	float fRec18[2];
	float fRec16[131072];
	float fRec14[2];
	float fRec11[2];
	float fRec12[2];
 public:
	Fd_bucket() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 1.0f;
		fConst3 = 3.1415927f / fConst0;
		fConst4 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst5 = 2.0f * fConst4;
		fConst6 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst7 = 2.0f * fConst6;
		fConst8 = 2.0f * fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.6e+03f);
		fHslider1 = FAUSTFLOAT(0.28f);
		fHslider2 = FAUSTFLOAT(0.45f);
		fHslider3 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec9[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec6[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec7[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fRec5[l3] = 0.0f;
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
			fRec20[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec17[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec18[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 131072; l10 = l10 + 1) {
			fRec16[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec14[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec11[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec12[l13] = 0.0f;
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
	virtual Fd_bucket* clone() {
		return new Fd_bucket();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider1, FAUSTFLOAT(0.28f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00058f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider2, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.98f), FAUSTFLOAT(0.00098f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(2.6e+03f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(6e+03f), FAUSTFLOAT(5.2f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.0f;
		float fSlow2 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider1), 1.31e+05f));
		int iSlow3 = int(std::min<float>(131073.0f, fSlow2));
		int iSlow4 = std::min<int>(131073, std::max<int>(0, iSlow3 + 1));
		int iSlow5 = iSlow4 + 1;
		float fSlow6 = std::floor(fSlow2);
		float fSlow7 = fSlow2 - fSlow6;
		int iSlow8 = std::min<int>(131073, std::max<int>(0, iSlow3));
		int iSlow9 = iSlow8 + 1;
		float fSlow10 = fSlow6 + (1.0f - fSlow2);
		float fSlow11 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 + 1.0f));
		float fSlow12 = 2.0f * fSlow11;
		float fSlow13 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow14 = 2.0f * fSlow13;
		float fSlow15 = 2.0f * fSlow0;
		float fSlow16 = float(fHslider2);
		float fSlow17 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow10 * fRec5[(IOTA0 - iSlow9) & 131071] + fSlow7 * fRec5[(IOTA0 - iSlow5) & 131071] - fRec9[1];
			fRec9[0] = fRec9[1] + fSlow12 * fTemp0;
			float fRec10 = fRec9[1] + fSlow11 * fTemp0;
			float fTemp1 = fRec10 - (fSlow1 * fRec6[1] + fRec7[1]);
			fRec6[0] = fRec6[1] + fSlow14 * fTemp1;
			float fTemp2 = fRec6[1] + fSlow13 * fTemp1;
			fRec7[0] = fRec7[1] + fSlow15 * fTemp2;
			float fRec8 = fRec7[1] + fSlow0 * fTemp2;
			float fTemp3 = float(input0[i0]);
			fRec5[IOTA0 & 131071] = fTemp3 + fSlow16 * tanhf(fRec8);
			float fTemp4 = fSlow10 * fRec5[(IOTA0 - iSlow8) & 131071] + fSlow7 * fRec5[(IOTA0 - iSlow4) & 131071] - fRec3[1];
			fRec3[0] = fRec3[1] + fConst5 * fTemp4;
			float fRec4 = fRec3[1] + fConst4 * fTemp4;
			float fTemp5 = fRec4 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst7 * fTemp5;
			float fTemp6 = fRec0[1] + fConst6 * fTemp5;
			fRec1[0] = fRec1[1] + fConst8 * fTemp6;
			float fRec2 = fRec1[1] + fConst1 * fTemp6;
			output0[i0] = FAUSTFLOAT(fTemp3 + fSlow17 * fRec2);
			float fTemp7 = fSlow10 * fRec16[(IOTA0 - iSlow9) & 131071] + fSlow7 * fRec16[(IOTA0 - iSlow5) & 131071] - fRec20[1];
			fRec20[0] = fRec20[1] + fSlow12 * fTemp7;
			float fRec21 = fRec20[1] + fSlow11 * fTemp7;
			float fTemp8 = fRec21 - (fSlow1 * fRec17[1] + fRec18[1]);
			fRec17[0] = fRec17[1] + fSlow14 * fTemp8;
			float fTemp9 = fRec17[1] + fSlow13 * fTemp8;
			fRec18[0] = fRec18[1] + fSlow15 * fTemp9;
			float fRec19 = fRec18[1] + fSlow0 * fTemp9;
			float fTemp10 = float(input1[i0]);
			fRec16[IOTA0 & 131071] = fTemp10 + fSlow16 * tanhf(fRec19);
			float fTemp11 = fSlow10 * fRec16[(IOTA0 - iSlow8) & 131071] + fSlow7 * fRec16[(IOTA0 - iSlow4) & 131071] - fRec14[1];
			fRec14[0] = fRec14[1] + fConst5 * fTemp11;
			float fRec15 = fRec14[1] + fConst4 * fTemp11;
			float fTemp12 = fRec15 - (fConst2 * fRec11[1] + fRec12[1]);
			fRec11[0] = fRec11[1] + fConst7 * fTemp12;
			float fTemp13 = fRec11[1] + fConst6 * fTemp12;
			fRec12[0] = fRec12[1] + fConst8 * fTemp13;
			float fRec13 = fRec12[1] + fConst1 * fTemp13;
			output1[i0] = FAUSTFLOAT(fTemp10 + fSlow17 * fRec13);
			IOTA0 = IOTA0 + 1;
			fRec9[1] = fRec9[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec20[1] = fRec20[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec14[1] = fRec14[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
		}
	}
};
dsp* makeFd_bucket()    { return new Fd_bucket(); }

class Fd_pingpong : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int IOTA0;
	float fVec0[131072];
	FAUSTFLOAT fHslider2;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider3;
	float fConst1;
	float fRec2[2];
	float fRec3[131072];
	float fRec1[2];
 public:
	Fd_pingpong() {}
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
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.3f);
		fHslider3 = FAUSTFLOAT(7e+03f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 131072; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 131072; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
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
	virtual Fd_pingpong* clone() {
		return new Fd_pingpong();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Level", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider2, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.3f), FAUSTFLOAT(0.00127f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider3, FAUSTFLOAT(7e+03f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(15.2f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 0.5f * float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider2), 1.31e+05f));
		int iSlow3 = int(std::min<float>(131073.0f, fSlow2));
		int iSlow4 = std::min<int>(131073, std::max<int>(0, iSlow3 + 1));
		float fSlow5 = std::floor(fSlow2);
		float fSlow6 = fSlow2 - fSlow5;
		int iSlow7 = std::min<int>(131073, std::max<int>(0, iSlow3));
		float fSlow8 = fSlow5 + (1.0f - fSlow2);
		float fSlow9 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider3), 1.5676547f)));
		float fSlow10 = fSlow9 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow9 + 1.0f));
		float fSlow11 = 2.0f * fSlow10;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = fSlow1 * fRec1[1] + fSlow0 * (fTemp1 + fTemp0);
			fVec0[IOTA0 & 131071] = fTemp2;
			float fTemp3 = fSlow8 * fVec0[(IOTA0 - iSlow7) & 131071] + fSlow6 * fVec0[(IOTA0 - iSlow4) & 131071] - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow11 * fTemp3;
			fRec3[IOTA0 & 131071] = fRec2[1] + fSlow10 * fTemp3;
			float fRec0 = fRec3[IOTA0 & 131071];
			fRec1[0] = fSlow8 * fRec3[(IOTA0 - iSlow7) & 131071] + fSlow6 * fRec3[(IOTA0 - iSlow4) & 131071];
			output0[i0] = FAUSTFLOAT(fTemp1 + fRec0);
			output1[i0] = FAUSTFLOAT(fTemp0 + fRec1[0]);
			IOTA0 = IOTA0 + 1;
			fRec2[1] = fRec2[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFd_pingpong()    { return new Fd_pingpong(); }

class Fd_duck : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	int IOTA0;
	FAUSTFLOAT fHslider2;
	float fConst4;
	float fConst5;
	float fRec2[2];
	FAUSTFLOAT fHslider3;
	float fRec1[131072];
	FAUSTFLOAT fHslider4;
	float fRec4[2];
	float fRec6[2];
	float fRec5[131072];
 public:
	Fd_duck() {}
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
		fConst1 = 1.0f / fConst0;
		fConst2 = std::exp(-(333.33334f / fConst0));
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(18849.557f / fConst0, 1.5676547f)));
		fConst4 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = 2.0f * fConst4;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(12.0f);
		fHslider2 = FAUSTFLOAT(0.35f);
		fHslider3 = FAUSTFLOAT(0.45f);
		fHslider4 = FAUSTFLOAT(0.7f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 131072; l2 = l2 + 1) {
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec4[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 131072; l5 = l5 + 1) {
			fRec5[l5] = 0.0f;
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
	virtual Fd_duck* clone() {
		return new Fd_duck();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00147f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider3, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Return", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00145f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Duck", &fHslider1, FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.04f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Level", &fHslider4, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow4 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider2), 1.31e+05f));
		int iSlow5 = int(std::min<float>(131073.0f, fSlow4));
		int iSlow6 = std::min<int>(131073, std::max<int>(0, iSlow5 + 1));
		int iSlow7 = iSlow6 + 1;
		float fSlow8 = std::floor(fSlow4);
		float fSlow9 = fSlow4 - fSlow8;
		int iSlow10 = std::min<int>(131073, std::max<int>(0, iSlow5));
		int iSlow11 = iSlow10 + 1;
		float fSlow12 = fSlow8 + (1.0f - fSlow4);
		float fSlow13 = float(fHslider3);
		float fSlow14 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? fConst2 : fSlow2);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			float fTemp3 = fSlow12 * fRec1[(IOTA0 - iSlow11) & 131071] + fSlow9 * fRec1[(IOTA0 - iSlow7) & 131071] - fRec2[1];
			fRec2[0] = fRec2[1] + fConst5 * fTemp3;
			float fRec3 = fRec2[1] + fConst4 * fTemp3;
			fRec1[IOTA0 & 131071] = fTemp0 + fSlow13 * fRec3;
			output0[i0] = FAUSTFLOAT(fTemp0 + fSlow14 * ((fSlow12 * fRec1[(IOTA0 - iSlow10) & 131071] + fSlow9 * fRec1[(IOTA0 - iSlow6) & 131071]) / (fSlow3 * fRec0[0] + 1.0f)));
			float fTemp4 = float(input1[i0]);
			float fTemp5 = std::fabs(fTemp4);
			float fTemp6 = ((fTemp5 > fRec4[1]) ? fConst2 : fSlow2);
			fRec4[0] = fTemp5 * (1.0f - fTemp6) + fRec4[1] * fTemp6;
			float fTemp7 = fSlow12 * fRec5[(IOTA0 - iSlow11) & 131071] + fSlow9 * fRec5[(IOTA0 - iSlow7) & 131071] - fRec6[1];
			fRec6[0] = fRec6[1] + fConst5 * fTemp7;
			float fRec7 = fRec6[1] + fConst4 * fTemp7;
			fRec5[IOTA0 & 131071] = fTemp4 + fSlow13 * fRec7;
			output1[i0] = FAUSTFLOAT(fTemp4 + fSlow14 * ((fSlow12 * fRec5[(IOTA0 - iSlow10) & 131071] + fSlow9 * fRec5[(IOTA0 - iSlow6) & 131071]) / (fSlow3 * fRec4[0] + 1.0f)));
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			fRec2[1] = fRec2[0];
			fRec4[1] = fRec4[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFd_duck()    { return new Fd_duck(); }

static float Fd_multi_faustpower5_f(float value) {
	return value * value * value * value * value;
}
static float Fd_multi_faustpower4_f(float value) {
	return value * value * value * value;
}
static float Fd_multi_faustpower3_f(float value) {
	return value * value * value;
}
static float Fd_multi_faustpower2_f(float value) {
	return value * value;
}
class Fd_multi : public dsp {
 private:
	int IOTA0;
	float fVec0[131072];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	FAUSTFLOAT fHslider2;
	float fConst7;
	float fConst8;
	float fConst9;
	float fConst10;
	float fConst11;
	float fConst12;
 public:
	Fd_multi() {}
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
		fConst1 = 0.91410065f * fConst0;
		fConst2 = 0.86578226f * fConst0;
		fConst3 = 0.7902848f * fConst0;
		fConst4 = 0.67232f * fConst0;
		fConst5 = 0.488f * fConst0;
		fConst6 = 0.2f * fConst0;
		fConst7 = 0.9312805f * fConst0;
		fConst8 = 0.8926258f * fConst0;
		fConst9 = 0.8322278f * fConst0;
		fConst10 = 0.737856f * fConst0;
		fConst11 = 0.5904f * fConst0;
		fConst12 = 0.36f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(0.5f);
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
	virtual Fd_multi* clone() {
		return new Fd_multi();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Fade", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.3f), FAUSTFLOAT(1.1f), FAUSTFLOAT(0.0008f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(2.6f), FAUSTFLOAT(0.0025f));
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
		float fSlow4 = std::floor(fSlow1);
		float fSlow5 = fSlow1 - fSlow4;
		int iSlow6 = std::min<int>(131073, std::max<int>(0, iSlow2));
		float fSlow7 = fSlow4 + (1.0f - fSlow1);
		float fSlow8 = float(fHslider1);
		float fSlow9 = Fd_multi_faustpower5_f(fSlow8);
		float fSlow10 = std::max<float>(0.0f, std::min<float>(fConst2 * fSlow0, 1.31e+05f));
		int iSlow11 = int(std::min<float>(131073.0f, fSlow10));
		int iSlow12 = std::min<int>(131073, std::max<int>(0, iSlow11 + 1));
		float fSlow13 = std::floor(fSlow10);
		float fSlow14 = fSlow10 - fSlow13;
		int iSlow15 = std::min<int>(131073, std::max<int>(0, iSlow11));
		float fSlow16 = fSlow13 + (1.0f - fSlow10);
		float fSlow17 = Fd_multi_faustpower4_f(fSlow8);
		float fSlow18 = std::max<float>(0.0f, std::min<float>(fConst3 * fSlow0, 1.31e+05f));
		int iSlow19 = int(std::min<float>(131073.0f, fSlow18));
		int iSlow20 = std::min<int>(131073, std::max<int>(0, iSlow19 + 1));
		float fSlow21 = std::floor(fSlow18);
		float fSlow22 = fSlow18 - fSlow21;
		int iSlow23 = std::min<int>(131073, std::max<int>(0, iSlow19));
		float fSlow24 = fSlow21 + (1.0f - fSlow18);
		float fSlow25 = Fd_multi_faustpower3_f(fSlow8);
		float fSlow26 = std::max<float>(0.0f, std::min<float>(fConst4 * fSlow0, 1.31e+05f));
		int iSlow27 = int(std::min<float>(131073.0f, fSlow26));
		int iSlow28 = std::min<int>(131073, std::max<int>(0, iSlow27 + 1));
		float fSlow29 = std::floor(fSlow26);
		float fSlow30 = fSlow26 - fSlow29;
		int iSlow31 = std::min<int>(131073, std::max<int>(0, iSlow27));
		float fSlow32 = fSlow29 + (1.0f - fSlow26);
		float fSlow33 = Fd_multi_faustpower2_f(fSlow8);
		float fSlow34 = std::max<float>(0.0f, std::min<float>(fConst5 * fSlow0, 1.31e+05f));
		int iSlow35 = int(std::min<float>(131073.0f, fSlow34));
		int iSlow36 = std::min<int>(131073, std::max<int>(0, iSlow35 + 1));
		float fSlow37 = std::floor(fSlow34);
		float fSlow38 = fSlow34 - fSlow37;
		int iSlow39 = std::min<int>(131073, std::max<int>(0, iSlow35));
		float fSlow40 = fSlow37 + (1.0f - fSlow34);
		float fSlow41 = std::max<float>(0.0f, std::min<float>(fConst6 * fSlow0, 1.31e+05f));
		int iSlow42 = int(std::min<float>(131073.0f, fSlow41));
		int iSlow43 = std::min<int>(131073, std::max<int>(0, iSlow42 + 1));
		float fSlow44 = std::floor(fSlow41);
		float fSlow45 = fSlow41 - fSlow44;
		int iSlow46 = std::min<int>(131073, std::max<int>(0, iSlow42));
		float fSlow47 = fSlow44 + (1.0f - fSlow41);
		float fSlow48 = float(fHslider2);
		float fSlow49 = std::max<float>(0.0f, std::min<float>(fConst7 * fSlow0, 1.31e+05f));
		int iSlow50 = int(std::min<float>(131073.0f, fSlow49));
		int iSlow51 = std::min<int>(131073, std::max<int>(0, iSlow50 + 1));
		float fSlow52 = std::floor(fSlow49);
		float fSlow53 = fSlow49 - fSlow52;
		int iSlow54 = std::min<int>(131073, std::max<int>(0, iSlow50));
		float fSlow55 = fSlow52 + (1.0f - fSlow49);
		float fSlow56 = std::max<float>(0.0f, std::min<float>(fConst8 * fSlow0, 1.31e+05f));
		int iSlow57 = int(std::min<float>(131073.0f, fSlow56));
		int iSlow58 = std::min<int>(131073, std::max<int>(0, iSlow57 + 1));
		float fSlow59 = std::floor(fSlow56);
		float fSlow60 = fSlow56 - fSlow59;
		int iSlow61 = std::min<int>(131073, std::max<int>(0, iSlow57));
		float fSlow62 = fSlow59 + (1.0f - fSlow56);
		float fSlow63 = std::max<float>(0.0f, std::min<float>(fConst9 * fSlow0, 1.31e+05f));
		int iSlow64 = int(std::min<float>(131073.0f, fSlow63));
		int iSlow65 = std::min<int>(131073, std::max<int>(0, iSlow64 + 1));
		float fSlow66 = std::floor(fSlow63);
		float fSlow67 = fSlow63 - fSlow66;
		int iSlow68 = std::min<int>(131073, std::max<int>(0, iSlow64));
		float fSlow69 = fSlow66 + (1.0f - fSlow63);
		float fSlow70 = std::max<float>(0.0f, std::min<float>(fConst10 * fSlow0, 1.31e+05f));
		int iSlow71 = int(std::min<float>(131073.0f, fSlow70));
		int iSlow72 = std::min<int>(131073, std::max<int>(0, iSlow71 + 1));
		float fSlow73 = std::floor(fSlow70);
		float fSlow74 = fSlow70 - fSlow73;
		int iSlow75 = std::min<int>(131073, std::max<int>(0, iSlow71));
		float fSlow76 = fSlow73 + (1.0f - fSlow70);
		float fSlow77 = std::max<float>(0.0f, std::min<float>(fConst11 * fSlow0, 1.31e+05f));
		int iSlow78 = int(std::min<float>(131073.0f, fSlow77));
		int iSlow79 = std::min<int>(131073, std::max<int>(0, iSlow78 + 1));
		float fSlow80 = std::floor(fSlow77);
		float fSlow81 = fSlow77 - fSlow80;
		int iSlow82 = std::min<int>(131073, std::max<int>(0, iSlow78));
		float fSlow83 = fSlow80 + (1.0f - fSlow77);
		float fSlow84 = std::max<float>(0.0f, std::min<float>(fConst12 * fSlow0, 1.31e+05f));
		int iSlow85 = int(std::min<float>(131073.0f, fSlow84));
		int iSlow86 = std::min<int>(131073, std::max<int>(0, iSlow85 + 1));
		float fSlow87 = std::floor(fSlow84);
		float fSlow88 = fSlow84 - fSlow87;
		int iSlow89 = std::min<int>(131073, std::max<int>(0, iSlow85));
		float fSlow90 = fSlow87 + (1.0f - fSlow84);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 131071] = fTemp0;
			output0[i0] = FAUSTFLOAT(0.5f * (fTemp0 + fSlow48 * (fSlow47 * fVec0[(IOTA0 - iSlow46) & 131071] + fSlow45 * fVec0[(IOTA0 - iSlow43) & 131071] + fSlow8 * (fSlow40 * fVec0[(IOTA0 - iSlow39) & 131071] + fSlow38 * fVec0[(IOTA0 - iSlow36) & 131071]) + fSlow33 * (fSlow32 * fVec0[(IOTA0 - iSlow31) & 131071] + fSlow30 * fVec0[(IOTA0 - iSlow28) & 131071]) + fSlow25 * (fSlow24 * fVec0[(IOTA0 - iSlow23) & 131071] + fSlow22 * fVec0[(IOTA0 - iSlow20) & 131071]) + fSlow17 * (fSlow16 * fVec0[(IOTA0 - iSlow15) & 131071] + fSlow14 * fVec0[(IOTA0 - iSlow12) & 131071]) + fSlow9 * (fSlow7 * fVec0[(IOTA0 - iSlow6) & 131071] + fSlow5 * fVec0[(IOTA0 - iSlow3) & 131071]))));
			output1[i0] = FAUSTFLOAT(0.5f * (fTemp0 + fSlow48 * (fSlow90 * fVec0[(IOTA0 - iSlow89) & 131071] + fSlow88 * fVec0[(IOTA0 - iSlow86) & 131071] + fSlow8 * (fSlow83 * fVec0[(IOTA0 - iSlow82) & 131071] + fSlow81 * fVec0[(IOTA0 - iSlow79) & 131071]) + fSlow33 * (fSlow76 * fVec0[(IOTA0 - iSlow75) & 131071] + fSlow74 * fVec0[(IOTA0 - iSlow72) & 131071]) + fSlow25 * (fSlow69 * fVec0[(IOTA0 - iSlow68) & 131071] + fSlow67 * fVec0[(IOTA0 - iSlow65) & 131071]) + fSlow17 * (fSlow62 * fVec0[(IOTA0 - iSlow61) & 131071] + fSlow60 * fVec0[(IOTA0 - iSlow58) & 131071]) + fSlow9 * (fSlow55 * fVec0[(IOTA0 - iSlow54) & 131071] + fSlow53 * fVec0[(IOTA0 - iSlow51) & 131071]))));
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFd_multi()    { return new Fd_multi(); }

class Fd_diffuse : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int IOTA0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	float fVec0[512];
	float fRec7[2];
	float fVec1[1024];
	float fRec5[2];
	float fVec2[1024];
	float fRec3[2];
	float fVec3[1024];
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	float fRec0[131072];
	FAUSTFLOAT fHslider3;
	float fVec4[512];
	float fRec16[2];
	float fVec5[1024];
	float fRec14[2];
	float fVec6[1024];
	float fRec12[2];
	float fVec7[1024];
	float fRec10[2];
	float fRec9[131072];
 public:
	Fd_diffuse() {}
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
		fHslider0 = FAUSTFLOAT(0.65f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(0.55f);
		fHslider3 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 512; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec7[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 1024; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec5[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 1024; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 1024; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec1[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 131072; l8 = l8 + 1) {
			fRec0[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 512; l9 = l9 + 1) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec16[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 1024; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec14[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 1024; l13 = l13 + 1) {
			fVec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec12[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 1024; l15 = l15 + 1) {
			fVec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec10[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 131072; l17 = l17 + 1) {
			fRec9[l17] = 0.0f;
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
	virtual Fd_diffuse* clone() {
		return new Fd_diffuse();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00145f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider2, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Smear", &fHslider0, FAUSTFLOAT(0.65f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.85f), FAUSTFLOAT(0.00085f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider1), 1.31e+05f));
		int iSlow2 = int(std::min<float>(131073.0f, fSlow1));
		int iSlow3 = std::min<int>(131073, std::max<int>(0, iSlow2 + 1));
		int iSlow4 = iSlow3 + 1;
		float fSlow5 = std::floor(fSlow1);
		float fSlow6 = fSlow1 - fSlow5;
		int iSlow7 = std::min<int>(131073, std::max<int>(0, iSlow2));
		int iSlow8 = iSlow7 + 1;
		float fSlow9 = fSlow5 + (1.0f - fSlow1);
		float fSlow10 = float(fHslider2);
		float fSlow11 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow9 * fRec0[(IOTA0 - iSlow8) & 131071] + fSlow6 * fRec0[(IOTA0 - iSlow4) & 131071] - fSlow0 * fRec7[1];
			fVec0[IOTA0 & 511] = fTemp0;
			fRec7[0] = fVec0[(IOTA0 - 330) & 511];
			float fRec8 = fSlow0 * fTemp0;
			float fTemp1 = fRec8 + fRec7[1] - fSlow0 * fRec5[1];
			fVec1[IOTA0 & 1023] = fTemp1;
			fRec5[0] = fVec1[(IOTA0 - 541) & 1023];
			float fRec6 = fSlow0 * fTemp1;
			float fTemp2 = fRec6 + fRec5[1] - fSlow0 * fRec3[1];
			fVec2[IOTA0 & 1023] = fTemp2;
			fRec3[0] = fVec2[(IOTA0 - 752) & 1023];
			float fRec4 = fSlow0 * fTemp2;
			float fTemp3 = fRec4 + fRec3[1] - fSlow0 * fRec1[1];
			fVec3[IOTA0 & 1023] = fTemp3;
			fRec1[0] = fVec3[(IOTA0 - 963) & 1023];
			float fRec2 = fSlow0 * fTemp3;
			float fTemp4 = float(input0[i0]);
			fRec0[IOTA0 & 131071] = fTemp4 + fSlow10 * (fRec2 + fRec1[1]);
			output0[i0] = FAUSTFLOAT(fTemp4 + fSlow11 * (fSlow9 * fRec0[(IOTA0 - iSlow7) & 131071] + fSlow6 * fRec0[(IOTA0 - iSlow3) & 131071]));
			float fTemp5 = fSlow9 * fRec9[(IOTA0 - iSlow8) & 131071] + fSlow6 * fRec9[(IOTA0 - iSlow4) & 131071] - fSlow0 * fRec16[1];
			fVec4[IOTA0 & 511] = fTemp5;
			fRec16[0] = fVec4[(IOTA0 - 330) & 511];
			float fRec17 = fSlow0 * fTemp5;
			float fTemp6 = fRec17 + fRec16[1] - fSlow0 * fRec14[1];
			fVec5[IOTA0 & 1023] = fTemp6;
			fRec14[0] = fVec5[(IOTA0 - 541) & 1023];
			float fRec15 = fSlow0 * fTemp6;
			float fTemp7 = fRec15 + fRec14[1] - fSlow0 * fRec12[1];
			fVec6[IOTA0 & 1023] = fTemp7;
			fRec12[0] = fVec6[(IOTA0 - 752) & 1023];
			float fRec13 = fSlow0 * fTemp7;
			float fTemp8 = fRec13 + fRec12[1] - fSlow0 * fRec10[1];
			fVec7[IOTA0 & 1023] = fTemp8;
			fRec10[0] = fVec7[(IOTA0 - 963) & 1023];
			float fRec11 = fSlow0 * fTemp8;
			float fTemp9 = float(input1[i0]);
			fRec9[IOTA0 & 131071] = fTemp9 + fSlow10 * (fRec11 + fRec10[1]);
			output1[i0] = FAUSTFLOAT(fTemp9 + fSlow11 * (fSlow9 * fRec9[(IOTA0 - iSlow7) & 131071] + fSlow6 * fRec9[(IOTA0 - iSlow3) & 131071]));
			IOTA0 = IOTA0 + 1;
			fRec7[1] = fRec7[0];
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			fRec1[1] = fRec1[0];
			fRec16[1] = fRec16[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
			fRec10[1] = fRec10[0];
		}
	}
};
dsp* makeFd_diffuse()    { return new Fd_diffuse(); }

class Fd_pitchup : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec1[2];
	float fConst2;
	int IOTA0;
	FAUSTFLOAT fHslider1;
	float fVec0[131072];
	FAUSTFLOAT fHslider2;
	float fRec0[131072];
	FAUSTFLOAT fHslider3;
	float fVec1[131072];
	float fRec2[131072];
 public:
	Fd_pitchup() {}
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
		fConst1 = float(int(0.06f * fConst0));
		fConst2 = 1.0f / float(int(0.03f * fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5.0f);
		fHslider1 = FAUSTFLOAT(0.3f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 131072; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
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
	virtual Fd_pitchup* clone() {
		return new Fd_pitchup();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider1, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00145f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "st");
		ui_interface->addHorizontalSlider("Step", &fHslider0, FAUSTFLOAT(5.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(2.0f, 0.083333336f * float(fHslider0));
		float fSlow1 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider1), 1.31e+05f));
		int iSlow2 = int(std::min<float>(131073.0f, fSlow1));
		int iSlow3 = std::min<int>(131073, std::max<int>(0, iSlow2 + 1));
		int iSlow4 = iSlow3 + 1;
		float fSlow5 = std::floor(fSlow1);
		float fSlow6 = fSlow1 - fSlow5;
		int iSlow7 = std::min<int>(131073, std::max<int>(0, iSlow2));
		int iSlow8 = iSlow7 + 1;
		float fSlow9 = fSlow5 + (1.0f - fSlow1);
		float fSlow10 = float(fHslider2);
		float fSlow11 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec1[0] = std::fmod(fConst1 + (fRec1[1] + 1.0f - fSlow0), fConst1);
			float fTemp0 = std::min<float>(fConst2 * fRec1[0], 1.0f);
			float fTemp1 = 1.0f - fTemp0;
			float fTemp2 = fSlow9 * fRec0[(IOTA0 - iSlow8) & 131071] + fSlow6 * fRec0[(IOTA0 - iSlow4) & 131071];
			fVec0[IOTA0 & 131071] = fTemp2;
			float fTemp3 = std::max<float>(0.0f, fConst1 + fRec1[0]);
			int iTemp4 = int(std::min<float>(65537.0f, fTemp3));
			int iTemp5 = std::min<int>(65537, std::max<int>(0, iTemp4 + 1));
			float fTemp6 = std::floor(fTemp3);
			float fTemp7 = fTemp3 - fTemp6;
			float fTemp8 = fTemp6 + (1.0f - fTemp3);
			int iTemp9 = std::min<int>(65537, std::max<int>(0, iTemp4));
			float fTemp10 = std::max<float>(0.0f, fRec1[0]);
			int iTemp11 = int(std::min<float>(65537.0f, fTemp10));
			int iTemp12 = std::min<int>(65537, std::max<int>(0, iTemp11 + 1));
			float fTemp13 = std::floor(fTemp10);
			float fTemp14 = fTemp10 - fTemp13;
			float fTemp15 = fTemp13 + (1.0f - fTemp10);
			int iTemp16 = std::min<int>(65537, std::max<int>(0, iTemp11));
			float fTemp17 = float(input0[i0]);
			fRec0[IOTA0 & 131071] = fTemp17 + fSlow10 * ((fVec0[(IOTA0 - iTemp16) & 131071] * fTemp15 + fTemp14 * fVec0[(IOTA0 - iTemp12) & 131071]) * fTemp0 + (fVec0[(IOTA0 - iTemp9) & 131071] * fTemp8 + fTemp7 * fVec0[(IOTA0 - iTemp5) & 131071]) * fTemp1);
			output0[i0] = FAUSTFLOAT(fTemp17 + fSlow11 * (fSlow9 * fRec0[(IOTA0 - iSlow7) & 131071] + fSlow6 * fRec0[(IOTA0 - iSlow3) & 131071]));
			float fTemp18 = fSlow9 * fRec2[(IOTA0 - iSlow8) & 131071] + fSlow6 * fRec2[(IOTA0 - iSlow4) & 131071];
			fVec1[IOTA0 & 131071] = fTemp18;
			float fTemp19 = float(input1[i0]);
			fRec2[IOTA0 & 131071] = fTemp19 + fSlow10 * (fTemp0 * (fTemp15 * fVec1[(IOTA0 - iTemp16) & 131071] + fTemp14 * fVec1[(IOTA0 - iTemp12) & 131071]) + fTemp1 * (fTemp8 * fVec1[(IOTA0 - iTemp9) & 131071] + fTemp7 * fVec1[(IOTA0 - iTemp5) & 131071]));
			output1[i0] = FAUSTFLOAT(fTemp19 + fSlow11 * (fSlow9 * fRec2[(IOTA0 - iSlow7) & 131071] + fSlow6 * fRec2[(IOTA0 - iSlow3) & 131071]));
			fRec1[1] = fRec1[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFd_pitchup()    { return new Fd_pitchup(); }

class Fd_freqshift : public dsp {
 private:
	int IOTA0;
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec4[3];
	float fRec3[3];
	float fRec2[3];
	float fRec1[3];
	FAUSTFLOAT fHslider1;
	float fConst1;
	float fRec5[2];
	float fRec6[2];
	float fRec10[3];
	float fRec9[3];
	float fRec8[3];
	float fRec7[3];
	float fVec1[2];
	FAUSTFLOAT fHslider2;
	float fRec0[131072];
	FAUSTFLOAT fHslider3;
	float fRec15[3];
	float fRec14[3];
	float fRec13[3];
	float fRec12[3];
	float fRec19[3];
	float fRec18[3];
	float fRec17[3];
	float fRec16[3];
	float fVec2[2];
	float fRec11[131072];
 public:
	Fd_freqshift() {}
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
		fConst1 = 6.2831855f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(12.0f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 3; l1 = l1 + 1) {
			fRec4[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 3; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 3; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 3; l4 = l4 + 1) {
			fRec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 3; l7 = l7 + 1) {
			fRec10[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 3; l8 = l8 + 1) {
			fRec9[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 3; l9 = l9 + 1) {
			fRec8[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 3; l10 = l10 + 1) {
			fRec7[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec1[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 131072; l12 = l12 + 1) {
			fRec0[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 3; l13 = l13 + 1) {
			fRec15[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 3; l14 = l14 + 1) {
			fRec14[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 3; l15 = l15 + 1) {
			fRec13[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 3; l16 = l16 + 1) {
			fRec12[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 3; l17 = l17 + 1) {
			fRec19[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 3; l18 = l18 + 1) {
			fRec18[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 3; l19 = l19 + 1) {
			fRec17[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 3; l20 = l20 + 1) {
			fRec16[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fVec2[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 131072; l22 = l22 + 1) {
			fRec11[l22] = 0.0f;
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
	virtual Fd_freqshift* clone() {
		return new Fd_freqshift();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.01f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.00119f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Slide", &fHslider1, FAUSTFLOAT(12.0f), FAUSTFLOAT(-2e+02f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.4f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow9 = fConst1 * float(fHslider1);
		float fSlow10 = std::cos(fSlow9);
		float fSlow11 = std::sin(fSlow9);
		float fSlow12 = float(fHslider2);
		float fSlow13 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = fSlow8 * fRec0[(IOTA0 - iSlow7) & 131071] + fSlow5 * fRec0[(IOTA0 - iSlow3) & 131071];
			fRec4[0] = fTemp0 + 0.1617585f * fRec4[2];
			fRec3[0] = 0.1617585f * fRec4[0] + 0.73302895f * fRec3[2] - fRec4[2];
			fRec2[0] = 0.73302895f * fRec3[0] + 0.9453497f * fRec2[2] - fRec3[2];
			fRec1[0] = 0.9453497f * fRec2[0] + 0.99059916f * fRec1[2] - fRec2[2];
			fRec5[0] = fSlow11 * fRec6[1] + fSlow10 * fRec5[1];
			fRec6[0] = float(1 - iVec0[1]) + fSlow10 * fRec6[1] - fSlow11 * fRec5[1];
			fRec10[0] = fTemp0 + 0.47940087f * fRec10[2];
			fRec9[0] = 0.47940087f * fRec10[0] + 0.8762185f * fRec9[2] - fRec10[2];
			fRec8[0] = 0.8762185f * fRec9[0] + 0.9765976f * fRec8[2] - fRec9[2];
			fRec7[0] = 0.9765976f * fRec8[0] + 0.9974992f * fRec7[2] - fRec8[2];
			fVec1[0] = 0.9974992f * fRec7[0] - fRec7[2];
			float fTemp1 = float(input0[i0]);
			fRec0[IOTA0 & 131071] = fTemp1 + fSlow12 * (fRec5[0] * fVec1[1] - fRec6[0] * (0.99059916f * fRec1[0] - fRec1[2]));
			output0[i0] = FAUSTFLOAT(fTemp1 + fSlow13 * (fSlow8 * fRec0[(IOTA0 - iSlow6) & 131071] + fSlow5 * fRec0[(IOTA0 - iSlow2) & 131071]));
			float fTemp2 = fSlow8 * fRec11[(IOTA0 - iSlow7) & 131071] + fSlow5 * fRec11[(IOTA0 - iSlow3) & 131071];
			fRec15[0] = fTemp2 + 0.1617585f * fRec15[2];
			fRec14[0] = 0.1617585f * fRec15[0] + 0.73302895f * fRec14[2] - fRec15[2];
			fRec13[0] = 0.73302895f * fRec14[0] + 0.9453497f * fRec13[2] - fRec14[2];
			fRec12[0] = 0.9453497f * fRec13[0] + 0.99059916f * fRec12[2] - fRec13[2];
			fRec19[0] = fTemp2 + 0.47940087f * fRec19[2];
			fRec18[0] = 0.47940087f * fRec19[0] + 0.8762185f * fRec18[2] - fRec19[2];
			fRec17[0] = 0.8762185f * fRec18[0] + 0.9765976f * fRec17[2] - fRec18[2];
			fRec16[0] = 0.9765976f * fRec17[0] + 0.9974992f * fRec16[2] - fRec17[2];
			fVec2[0] = 0.9974992f * fRec16[0] - fRec16[2];
			float fTemp3 = float(input1[i0]);
			fRec11[IOTA0 & 131071] = fTemp3 + fSlow12 * (fRec5[0] * fVec2[1] - fRec6[0] * (0.99059916f * fRec12[0] - fRec12[2]));
			output1[i0] = FAUSTFLOAT(fTemp3 + fSlow13 * (fSlow8 * fRec11[(IOTA0 - iSlow6) & 131071] + fSlow5 * fRec11[(IOTA0 - iSlow2) & 131071]));
			IOTA0 = IOTA0 + 1;
			iVec0[1] = iVec0[0];
			fRec4[2] = fRec4[1];
			fRec4[1] = fRec4[0];
			fRec3[2] = fRec3[1];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec10[2] = fRec10[1];
			fRec10[1] = fRec10[0];
			fRec9[2] = fRec9[1];
			fRec9[1] = fRec9[0];
			fRec8[2] = fRec8[1];
			fRec8[1] = fRec8[0];
			fRec7[2] = fRec7[1];
			fRec7[1] = fRec7[0];
			fVec1[1] = fVec1[0];
			fRec15[2] = fRec15[1];
			fRec15[1] = fRec15[0];
			fRec14[2] = fRec14[1];
			fRec14[1] = fRec14[0];
			fRec13[2] = fRec13[1];
			fRec13[1] = fRec13[0];
			fRec12[2] = fRec12[1];
			fRec12[1] = fRec12[0];
			fRec19[2] = fRec19[1];
			fRec19[1] = fRec19[0];
			fRec18[2] = fRec18[1];
			fRec18[1] = fRec18[0];
			fRec17[2] = fRec17[1];
			fRec17[1] = fRec17[0];
			fRec16[2] = fRec16[1];
			fRec16[1] = fRec16[0];
			fVec2[1] = fVec2[0];
		}
	}
};
dsp* makeFd_freqshift()    { return new Fd_freqshift(); }

class Fd_filterSIG0 {
  private:
	int iVec1[2];
	int iRec4[2];
  public:
	int getNumInputsFd_filterSIG0() {
		return 0;
	}
	int getNumOutputsFd_filterSIG0() {
		return 1;
	}
	void instanceInitFd_filterSIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec4[l2] = 0;
		}
	}
	void fillFd_filterSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec4[0] = (iVec1[1] + iRec4[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec4[0]));
			iVec1[1] = iVec1[0];
			iRec4[1] = iRec4[0];
		}
	}
};
static Fd_filterSIG0* newFd_filterSIG0() { return (Fd_filterSIG0*)new Fd_filterSIG0(); }
static void deleteFd_filterSIG0(Fd_filterSIG0* dsp) { delete dsp; }
static float ftbl0Fd_filterSIG0[65536];
class Fd_filter : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fHslider1;
	float fConst2;
	FAUSTFLOAT fHslider2;
	int IOTA0;
	FAUSTFLOAT fHslider3;
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider4;
	float fRec0[131072];
	FAUSTFLOAT fHslider5;
	float fRec8[2];
	float fRec9[2];
	float fRec7[131072];
 public:
	Fd_filter() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fd_filterSIG0* sig0 = newFd_filterSIG0();
		sig0->instanceInitFd_filterSIG0(sample_rate);
		sig0->fillFd_filterSIG0(65536, ftbl0Fd_filterSIG0);
		deleteFd_filterSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 1884.9556f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(1.5f);
		fHslider2 = FAUSTFLOAT(1.5f);
		fHslider3 = FAUSTFLOAT(0.33f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec5[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec6[l4] = 0;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 131072; l7 = l7 + 1) {
			fRec0[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec8[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec9[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 131072; l10 = l10 + 1) {
			fRec7[l10] = 0.0f;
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
	virtual Fd_filter* clone() {
		return new Fd_filter();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider3, FAUSTFLOAT(0.33f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00147f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.93f), FAUSTFLOAT(0.00093f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.02f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00498f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Sweep", &fHslider1, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider2, "5", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider2, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.5f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0075f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->addHorizontalSlider("Level", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow5 = float(fHslider1);
		float fSlow6 = 1.0f / float(fHslider2);
		float fSlow7 = std::max<float>(std::fabs(fSlow6), 1.0f);
		float fSlow8 = 1.0f / fSlow7;
		float fSlow9 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider3), 1.31e+05f));
		int iSlow10 = int(std::min<float>(131073.0f, fSlow9));
		int iSlow11 = std::min<int>(131073, std::max<int>(0, iSlow10 + 1));
		int iSlow12 = iSlow11 + 1;
		float fSlow13 = std::floor(fSlow9);
		float fSlow14 = fSlow9 - fSlow13;
		int iSlow15 = std::min<int>(131073, std::max<int>(0, iSlow10));
		int iSlow16 = iSlow15 + 1;
		float fSlow17 = fSlow13 + (1.0f - fSlow9);
		float fSlow18 = float(fHslider4);
		float fSlow19 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec6[1];
			iRec5[0] = ((iTemp0) ? 0 : (iSlow4 + iRec5[1] + (iTemp1 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * std::pow(2.0f, fSlow5 * ftbl0Fd_filterSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec5[0] >> 6)), 65535))]), 1.5676547f)));
			float fTemp3 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp2 * (fSlow6 + fTemp2) + 1.0f));
			float fTemp4 = fRec1[1] + fSlow7 * fTemp2 * (fSlow17 * fRec0[(IOTA0 - iSlow16) & 131071] + fSlow14 * fRec0[(IOTA0 - iSlow12) & 131071] - fSlow8 * (fSlow6 * fRec1[1] + fSlow8 * (fSlow7 * fTemp2 * fRec1[1] + fRec2[1]))) * fTemp3;
			fRec1[0] = 2.0f * fTemp4 - fRec1[1];
			fRec2[0] = 2.0f * (fRec2[1] + fSlow7 * fTemp2 * fTemp4) - fRec2[1];
			float fRec3 = fSlow8 * fTemp4;
			float fTemp5 = float(input0[i0]);
			fRec0[IOTA0 & 131071] = fTemp5 + fSlow18 * fRec3;
			output0[i0] = FAUSTFLOAT(fTemp5 + fSlow19 * (fSlow17 * fRec0[(IOTA0 - iSlow15) & 131071] + fSlow14 * fRec0[(IOTA0 - iSlow11) & 131071]));
			float fTemp6 = fRec8[1] + fSlow7 * fTemp2 * fTemp3 * (fSlow17 * fRec7[(IOTA0 - iSlow16) & 131071] + fSlow14 * fRec7[(IOTA0 - iSlow12) & 131071] - fSlow8 * (fSlow6 * fRec8[1] + fSlow8 * (fSlow7 * fTemp2 * fRec8[1] + fRec9[1])));
			fRec8[0] = 2.0f * fTemp6 - fRec8[1];
			fRec9[0] = 2.0f * (fRec9[1] + fSlow7 * fTemp2 * fTemp6) - fRec9[1];
			float fRec10 = fSlow8 * fTemp6;
			float fTemp7 = float(input1[i0]);
			fRec7[IOTA0 & 131071] = fTemp7 + fSlow18 * fRec10;
			output1[i0] = FAUSTFLOAT(fTemp7 + fSlow19 * (fSlow17 * fRec7[(IOTA0 - iSlow15) & 131071] + fSlow14 * fRec7[(IOTA0 - iSlow11) & 131071]));
			iVec0[1] = iVec0[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFd_filter()    { return new Fd_filter(); }

class Fd_crushed : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec2[2];
	int iRec3[2];
	float fVec1[2];
	int IOTA0;
	FAUSTFLOAT fHslider1;
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fRec0[131072];
	FAUSTFLOAT fHslider4;
	float fRec5[2];
	float fRec4[131072];
 public:
	Fd_crushed() {}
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
		fConst1 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(9e+03f);
		fHslider1 = FAUSTFLOAT(0.3f);
		fHslider2 = FAUSTFLOAT(8.0f);
		fHslider3 = FAUSTFLOAT(0.55f);
		fHslider4 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec2[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec3[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		IOTA0 = 0;
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 131072; l5 = l5 + 1) {
			fRec0[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 131072; l7 = l7 + 1) {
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
	virtual Fd_crushed* clone() {
		return new Fd_crushed();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider1, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00147f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider3, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.93f), FAUSTFLOAT(0.00093f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider0, FAUSTFLOAT(9e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(2.4e+04f), FAUSTFLOAT(23.0f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Bits", &fHslider2, FAUSTFLOAT(8.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.011f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Level", &fHslider4, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow5 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider1), 1.31e+05f));
		int iSlow6 = int(std::min<float>(131073.0f, fSlow5));
		int iSlow7 = std::min<int>(131073, std::max<int>(0, iSlow6 + 1));
		int iSlow8 = iSlow7 + 1;
		float fSlow9 = std::floor(fSlow5);
		float fSlow10 = fSlow5 - fSlow9;
		int iSlow11 = std::min<int>(131073, std::max<int>(0, iSlow6));
		int iSlow12 = iSlow11 + 1;
		float fSlow13 = fSlow9 + (1.0f - fSlow5);
		float fSlow14 = std::pow(2.0f, float(fHslider2) + -1.0f);
		float fSlow15 = float(fHslider3) / fSlow14;
		float fSlow16 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec3[1];
			iRec2[0] = ((iTemp0) ? 0 : (iSlow4 + iRec2[1] + (iTemp1 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec2[0] >> 6);
			fVec1[0] = fTemp2;
			int iTemp3 = float((5.9604645e-08f * (fTemp2 - fVec1[1])) < 0.0f) > 0.5f;
			fRec1[0] = ((iTemp3) ? fSlow13 * fRec0[(IOTA0 - iSlow12) & 131071] + fSlow10 * fRec0[(IOTA0 - iSlow8) & 131071] : fRec1[1]);
			float fTemp4 = float(input0[i0]);
			fRec0[IOTA0 & 131071] = fTemp4 + fSlow15 * std::floor(fSlow14 * fRec1[0] + 0.5f);
			output0[i0] = FAUSTFLOAT(fTemp4 + fSlow16 * (fSlow13 * fRec0[(IOTA0 - iSlow11) & 131071] + fSlow10 * fRec0[(IOTA0 - iSlow7) & 131071]));
			fRec5[0] = ((iTemp3) ? fSlow13 * fRec4[(IOTA0 - iSlow12) & 131071] + fSlow10 * fRec4[(IOTA0 - iSlow8) & 131071] : fRec5[1]);
			float fTemp5 = float(input1[i0]);
			fRec4[IOTA0 & 131071] = fTemp5 + fSlow15 * std::floor(fSlow14 * fRec5[0] + 0.5f);
			output1[i0] = FAUSTFLOAT(fTemp5 + fSlow16 * (fSlow13 * fRec4[(IOTA0 - iSlow11) & 131071] + fSlow10 * fRec4[(IOTA0 - iSlow7) & 131071]));
			iVec0[1] = iVec0[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			fVec1[1] = fVec1[0];
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFd_crushed()    { return new Fd_crushed(); }

class Fd_swell : public dsp {
 private:
	int IOTA0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst2;
	float fConst3;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	float fConst4;
	float fConst5;
	float fRec3[2];
	float fConst6;
	FAUSTFLOAT fHslider2;
	float fConst7;
	float fRec4[2];
	float fRec0[131072];
	FAUSTFLOAT fHslider3;
	float fRec6[2];
	float fRec8[2];
	float fRec9[2];
	float fRec5[131072];
 public:
	Fd_swell() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(15707.963f / fConst0, 1.5676547f)));
		fConst2 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst2;
		fConst4 = std::exp(-(1e+01f / fConst0));
		fConst5 = std::exp(-(1e+03f / fConst0));
		fConst6 = std::exp(-(2e+01f / fConst0));
		fConst7 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.45f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(0.3f);
		fHslider3 = FAUSTFLOAT(0.7f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec3[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec4[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fRec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec8[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec9[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 131072; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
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
	virtual Fd_swell* clone() {
		return new Fd_swell();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider0, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00145f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.93f), FAUSTFLOAT(0.00093f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Swell", &fHslider2, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00148f));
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
		int iSlow11 = std::fabs(fSlow10) < 1.1920929e-07f;
		float fSlow12 = ((iSlow11) ? 0.0f : std::exp(-(fConst7 / ((iSlow11) ? 1.0f : fSlow10))));
		float fSlow13 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow8 * fRec0[(IOTA0 - iSlow7) & 131071] + fSlow5 * fRec0[(IOTA0 - iSlow3) & 131071] - fRec1[1];
			fRec1[0] = fRec1[1] + fConst3 * fTemp0;
			float fRec2 = fRec1[1] + fConst2 * fTemp0;
			float fTemp1 = float(input0[i0]);
			float fTemp2 = std::fabs(fTemp1);
			float fTemp3 = ((fTemp2 > fRec3[1]) ? fConst5 : fConst4);
			fRec3[0] = fTemp2 * (1.0f - fTemp3) + fRec3[1] * fTemp3;
			float fTemp4 = ((fTemp2 > fRec4[1]) ? fSlow12 : fConst6);
			fRec4[0] = fTemp2 * (1.0f - fTemp4) + fRec4[1] * fTemp4;
			float fTemp5 = fTemp1 * std::min<float>(1.0f, 1.4f * (fRec4[0] / (fRec3[0] + 0.0005f)));
			fRec0[IOTA0 & 131071] = fTemp5 + fSlow9 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp5 + fSlow13 * (fSlow8 * fRec0[(IOTA0 - iSlow6) & 131071] + fSlow5 * fRec0[(IOTA0 - iSlow2) & 131071]));
			float fTemp6 = fSlow8 * fRec5[(IOTA0 - iSlow7) & 131071] + fSlow5 * fRec5[(IOTA0 - iSlow3) & 131071] - fRec6[1];
			fRec6[0] = fRec6[1] + fConst3 * fTemp6;
			float fRec7 = fRec6[1] + fConst2 * fTemp6;
			float fTemp7 = float(input1[i0]);
			float fTemp8 = std::fabs(fTemp7);
			float fTemp9 = ((fTemp8 > fRec8[1]) ? fConst5 : fConst4);
			fRec8[0] = fTemp8 * (1.0f - fTemp9) + fRec8[1] * fTemp9;
			float fTemp10 = ((fTemp8 > fRec9[1]) ? fSlow12 : fConst6);
			fRec9[0] = fTemp8 * (1.0f - fTemp10) + fRec9[1] * fTemp10;
			float fTemp11 = fTemp7 * std::min<float>(1.0f, 1.4f * (fRec9[0] / (fRec8[0] + 0.0005f)));
			fRec5[IOTA0 & 131071] = fTemp11 + fSlow9 * fRec7;
			output1[i0] = FAUSTFLOAT(fTemp11 + fSlow13 * (fSlow8 * fRec5[(IOTA0 - iSlow6) & 131071] + fSlow5 * fRec5[(IOTA0 - iSlow2) & 131071]));
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec6[1] = fRec6[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFd_swell()    { return new Fd_swell(); }

class Fd_resonator : public dsp {
 private:
	int IOTA0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	float fConst1;
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	float fRec0[8192];
	FAUSTFLOAT fHslider3;
	float fRec4[2];
	float fRec3[8192];
 public:
	Fd_resonator() {}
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
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(6e+03f);
		fHslider2 = FAUSTFLOAT(0.93f);
		fHslider3 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 8192; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec4[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 8192; l3 = l3 + 1) {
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
	virtual Fd_resonator* clone() {
		return new Fd_resonator();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Pitch", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.96f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(0.93f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.995f), FAUSTFLOAT(0.000995f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(6e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.5e+04f), FAUSTFLOAT(14.5f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::max<float>(0.0f, std::min<float>(fConst0 / float(fHslider0), 1.31e+05f));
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
		float fSlow12 = float(fHslider2);
		float fSlow13 = float(fHslider3);
		float fSlow14 = 0.4f * fSlow13;
		float fSlow15 = 1.0f - fSlow13;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow8 * fRec0[(IOTA0 - iSlow7) & 8191] + fSlow5 * fRec0[(IOTA0 - iSlow3) & 8191] - fRec1[1];
			fRec1[0] = fRec1[1] + fSlow11 * fTemp0;
			float fRec2 = fRec1[1] + fSlow10 * fTemp0;
			float fTemp1 = float(input0[i0]);
			fRec0[IOTA0 & 8191] = fTemp1 + fSlow12 * fRec2;
			output0[i0] = FAUSTFLOAT(fSlow15 * fTemp1 + fSlow14 * (fSlow8 * fRec0[(IOTA0 - iSlow6) & 8191] + fSlow5 * fRec0[(IOTA0 - iSlow2) & 8191]));
			float fTemp2 = fSlow8 * fRec3[(IOTA0 - iSlow7) & 8191] + fSlow5 * fRec3[(IOTA0 - iSlow3) & 8191] - fRec4[1];
			fRec4[0] = fRec4[1] + fSlow11 * fTemp2;
			float fRec5 = fRec4[1] + fSlow10 * fTemp2;
			float fTemp3 = float(input1[i0]);
			fRec3[IOTA0 & 8191] = fTemp3 + fSlow12 * fRec5;
			output1[i0] = FAUSTFLOAT(fSlow15 * fTemp3 + fSlow14 * (fSlow8 * fRec3[(IOTA0 - iSlow6) & 8191] + fSlow5 * fRec3[(IOTA0 - iSlow2) & 8191]));
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
			fRec4[1] = fRec4[0];
		}
	}
};
dsp* makeFd_resonator()    { return new Fd_resonator(); }

static float Fd_slapwide_faustpower2_f(float value) {
	return value * value;
}
class Fd_slapwide : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	int IOTA0;
	float fVec0[65536];
	int iConst6;
	float fConst7;
	FAUSTFLOAT fHslider1;
	float fConst8;
	FAUSTFLOAT fHslider2;
	float fConst9;
	float fRec0[2];
	float fRec1[2];
	float fVec1[65536];
	FAUSTFLOAT fHslider3;
	float fRec3[2];
	float fRec4[2];
 public:
	Fd_slapwide() {}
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
		fConst2 = 2.0f * fConst0;
		fConst3 = 2.0f * fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst4 = 0.5f / fConst0;
		float fConst5 = 0.5f * fConst0;
		iConst6 = int(fConst5) + 1;
		fConst7 = float(iConst6);
		fConst8 = fConst5 + -2.0f;
		fConst9 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5e+03f);
		fHslider1 = FAUSTFLOAT(0.092f);
		fHslider2 = FAUSTFLOAT(0.55f);
		fHslider3 = FAUSTFLOAT(0.117f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 65536; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 65536; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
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
	virtual Fd_slapwide* clone() {
		return new Fd_slapwide();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Left", &fHslider1, FAUSTFLOAT(0.092f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.00018f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Right", &fHslider3, FAUSTFLOAT(0.117f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.00018f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(5e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.0f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow3 = Fd_slapwide_faustpower2_f(fSlow2);
		float fSlow4 = std::max<float>(std::max<float>(0.0f, fSlow1 - fSlow3 / std::max<float>(fSlow1, 1.1754944e-38f)), 0.0005f * fSlow2);
		float fSlow5 = fSlow4 + fConst4 * fSlow3;
		float fSlow6 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider1), fConst8));
		int iSlow7 = int(std::min<float>(fConst7, fSlow6));
		int iSlow8 = std::min<int>(iConst6, std::max<int>(0, iSlow7 + 1));
		float fSlow9 = std::floor(fSlow6);
		float fSlow10 = fSlow6 - fSlow9;
		int iSlow11 = std::min<int>(iConst6, std::max<int>(0, iSlow7));
		float fSlow12 = fSlow9 + (1.0f - fSlow6);
		float fSlow13 = float(fHslider2) * fSlow4;
		float fSlow14 = std::max<float>(1.1754944e-38f, std::max<float>(fSlow2, fSlow4));
		float fSlow15 = 1.0f / fSlow14;
		float fSlow16 = fConst4 * fSlow5 + 1.0f;
		float fSlow17 = fSlow14 / fSlow16;
		float fSlow18 = fConst9 * fSlow17;
		float fSlow19 = fConst4 * fSlow17;
		float fSlow20 = fSlow3 / fSlow14;
		float fSlow21 = fConst9 * fSlow20;
		float fSlow22 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider3), fConst8));
		int iSlow23 = int(std::min<float>(fConst7, fSlow22));
		int iSlow24 = std::min<int>(iConst6, std::max<int>(0, iSlow23 + 1));
		float fSlow25 = std::floor(fSlow22);
		float fSlow26 = fSlow22 - fSlow25;
		int iSlow27 = std::min<int>(iConst6, std::max<int>(0, iSlow23));
		float fSlow28 = fSlow25 + (1.0f - fSlow22);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[IOTA0 & 65535] = fTemp0;
			float fTemp1 = fSlow15 * (fSlow13 * (fSlow12 * fVec0[(IOTA0 - iSlow11) & 65535] + fSlow10 * fVec0[(IOTA0 - iSlow8) & 65535]) - fSlow5 * fRec0[1]) - fRec1[1];
			fRec0[0] = fRec0[1] + fSlow18 * fTemp1;
			float fTemp2 = fRec0[1] + fSlow19 * fTemp1;
			fRec1[0] = fRec1[1] + fSlow21 * fTemp2;
			float fRec2 = fTemp2;
			output0[i0] = FAUSTFLOAT(fTemp0 + fRec2);
			float fTemp3 = float(input1[i0]);
			fVec1[IOTA0 & 65535] = fTemp3;
			float fTemp4 = fSlow15 * (fSlow13 * (fSlow28 * fVec1[(IOTA0 - iSlow27) & 65535] + fSlow26 * fVec1[(IOTA0 - iSlow24) & 65535]) - fSlow5 * fRec3[1]) - fRec4[1];
			fRec3[0] = fRec3[1] + fSlow18 * fTemp4;
			float fTemp5 = fRec3[1] + fSlow19 * fTemp4;
			fRec4[0] = fRec4[1] + fSlow21 * fTemp5;
			float fRec5 = fTemp5;
			output1[i0] = FAUSTFLOAT(fTemp3 + fRec5);
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
		}
	}
};
dsp* makeFd_slapwide()    { return new Fd_slapwide(); }
