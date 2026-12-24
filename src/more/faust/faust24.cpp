// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

/* link with : "" */
class Fs_octdrive : public dsp {
 private:
	float fConst0;
	int fSampleRate;
	float fConst2;
	float fRec5[2];
	float fConst3;
	int IOTA0;
	float fVec0[131072];
	float fConst5;
	float fConst6;
	float fRec3[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fVec1[2];
	float fConst7;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	float fConst8;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_octdrive() {}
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
		fConst0 = tanhf(0.15f);
		float fConst1 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst2 = float(int(0.06f * fConst1));
		fConst3 = 1.0f / float(int(0.03f * fConst1));
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(2199.1147f / fConst1, 1.5676547f)));
		fConst5 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst6 = 2.0f * fConst5;
		fConst7 = std::pow(0.995f, 4.41e+04f / fConst1);
		fConst8 = 3.1415927f / fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.7f);
		fHslider1 = FAUSTFLOAT(2e+01f);
		fHslider2 = FAUSTFLOAT(3.2e+03f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec5[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec2[l4] = 0.0f;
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
	virtual Fs_octdrive* clone() {
		return new Fs_octdrive();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Octave", &fHslider0, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider1, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(46.0f), FAUSTFLOAT(0.046f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(3.2e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.5f));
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
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst8 * float(fHslider2), 1.5676547f)));
		float fSlow3 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 + 1.0f));
		float fSlow4 = 2.0f * fSlow3;
		float fSlow5 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec5[0] = std::fmod(fConst2 + fRec5[1] + 0.5f, fConst2);
			float fTemp0 = std::min<float>(fConst3 * fRec5[0], 1.0f);
			float fTemp1 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 131071] = fTemp1;
			float fTemp2 = std::max<float>(0.0f, fConst2 + fRec5[0]);
			int iTemp3 = int(std::min<float>(65537.0f, fTemp2));
			float fTemp4 = std::floor(fTemp2);
			float fTemp5 = std::max<float>(0.0f, fRec5[0]);
			int iTemp6 = int(std::min<float>(65537.0f, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			float fTemp8 = 0.5f * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6))) & 131071] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6 + 1))) & 131071]) * fTemp0 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3))) & 131071] * (fTemp4 + (1.0f - fTemp2)) + (fTemp2 - fTemp4) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3 + 1))) & 131071]) * (1.0f - fTemp0)) - fRec3[1];
			fRec3[0] = fRec3[1] + fConst6 * fTemp8;
			float fRec4 = fRec3[1] + fConst5 * fTemp8;
			float fTemp9 = tanhf(fSlow1 * (0.5f * fTemp1 + fSlow0 * fRec4) + 0.15f);
			fVec1[0] = fTemp9 - fConst0;
			fRec2[0] = fConst7 * fRec2[1] + fTemp9 - fVec1[1] - fConst0;
			float fTemp10 = 1.5819767f * float((fRec2[0] > 0.0f) - (fRec2[0] < 0.0f)) * (1.0f - std::exp(-(std::fabs(fRec2[0])))) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow4 * fTemp10;
			float fRec1 = fRec0[1] + fSlow3 * fTemp10;
			float fTemp11 = fSlow5 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp11);
			output1[i0] = FAUSTFLOAT(fTemp11);
			fRec5[1] = fRec5[0];
			IOTA0 = IOTA0 + 1;
			fRec3[1] = fRec3[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_octdrive()    { return new Fs_octdrive(); }

class Fs_ringdriveSIG0 {
  private:
	int iVec1[2];
	int iRec2[2];
  public:
	int getNumInputsFs_ringdriveSIG0() {
		return 0;
	}
	int getNumOutputsFs_ringdriveSIG0() {
		return 1;
	}
	void instanceInitFs_ringdriveSIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec2[l2] = 0;
		}
	}
	void fillFs_ringdriveSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec2[0] = (iVec1[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec1[1] = iVec1[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fs_ringdriveSIG0* newFs_ringdriveSIG0() { return (Fs_ringdriveSIG0*)new Fs_ringdriveSIG0(); }
static void deleteFs_ringdriveSIG0(Fs_ringdriveSIG0* dsp) { delete dsp; }
static float ftbl0Fs_ringdriveSIG0[65536];
class Fs_ringdrive : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst3;
	float fConst4;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_ringdrive() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fs_ringdriveSIG0* sig0 = newFs_ringdriveSIG0();
		sig0->instanceInitFs_ringdriveSIG0(sample_rate);
		sig0->fillFs_ringdriveSIG0(65536, ftbl0Fs_ringdriveSIG0);
		deleteFs_ringdriveSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		float fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(18849.557f / fConst0, 1.5676547f)));
		fConst3 = fConst2 * std::min<float>(3.4028235e+38f, 1.0f / (fConst2 + 1.0f));
		fConst4 = 2.0f * fConst3;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(6.2e+02f);
		fHslider1 = FAUSTFLOAT(0.45f);
		fHslider2 = FAUSTFLOAT(22.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec3[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec4[l4] = 0;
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
	virtual Fs_ringdrive* clone() {
		return new Fs_ringdrive();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider2, FAUSTFLOAT(22.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(6.2e+02f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(3.96f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Metal", &fHslider1, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow6 = 1.3681144f * fSlow5;
		float fSlow7 = 1.0523957f * (1.0f - fSlow5);
		float fSlow8 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow9 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -7.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow4 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = fSlow8 * (float(input0[i0]) + float(input1[i0]));
			float fTemp3 = float((fTemp2 > 0.0f) - (fTemp2 < 0.0f)) * (1.0f - std::exp(-(3.0f * std::fabs(fTemp2)))) * (fSlow7 + fSlow6 * ftbl0Fs_ringdriveSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))]) - fRec0[1];
			fRec0[0] = fRec0[1] + fConst4 * fTemp3;
			float fRec1 = fRec0[1] + fConst3 * fTemp3;
			float fTemp4 = fSlow9 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			iVec0[1] = iVec0[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_ringdrive()    { return new Fs_ringdrive(); }

/* link with : "" */
static float Fs_micdrive_faustpower2_f(float value) {
	return value * value;
}
static float Fs_micdrive_faustpower4_f(float value) {
	return value * value * value * value;
}
class Fs_micdrive : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fConst4;
	float fConst5;
	float fConst6;
	float fConst7;
	float fConst21;
	float fConst23;
	float fConst24;
	float fConst25;
	float fConst27;
	float fConst28;
	float fConst29;
	float fConst30;
	float fConst31;
	float fRec11[2];
	float fRec12[2];
	float fRec8[2];
	float fRec9[2];
	float fRec5[2];
	float fRec6[2];
	float fConst32;
	FAUSTFLOAT fHslider1;
	float fVec0[2];
	float fConst33;
	float fRec4[2];
	float fConst34;
	float fConst35;
	float fRec3[2];
	FAUSTFLOAT fHslider2;
	float fConst36;
	float fConst37;
	float fRec0[2];
	float fConst38;
	float fRec1[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_micdrive() {}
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
		fConst2 = fConst1 + 1.4142135f;
		fConst3 = tanhf(0.35f);
		fConst4 = 0.499f * fConst0;
		fConst5 = 6.2831855f / fConst0;
		fConst6 = 4398.2295f / fConst0;
		fConst7 = 3.1415927f / fConst0;
		float fConst8 = fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(11309.733f / fConst0, 1.5676547f)));
		float fConst9 = 2.0f * fConst8;
		float fConst10 = std::sqrt(2.0f * fConst8 * std::min<float>(fConst9, 2.0f * fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(879.64594f / fConst0, 1.5676547f)))));
		float fConst11 = std::max<float>(std::max<float>(0.0f, fConst9 - Fs_micdrive_faustpower2_f(fConst10) / std::max<float>(fConst9, 1.1754944e-38f)), 0.0005f * fConst10);
		float fConst12 = std::max<float>(1.1754944e-38f, std::max<float>(fConst11, fConst10));
		float fConst13 = std::min<float>(1.0f, fConst11 / fConst12);
		float fConst14 = Fs_micdrive_faustpower2_f(fConst13);
		float fConst15 = 2.220446e-16f * fConst14 + 4.0f * Fs_micdrive_faustpower2_f(std::min<float>(1.0f, fConst10 / fConst12));
		int iConst16 = -fConst15 < 0.0f;
		float fConst17 = std::max<float>(1.1754944e-38f, std::sqrt(0.5f * (std::sqrt(Fs_micdrive_faustpower2_f(fConst15) + Fs_micdrive_faustpower4_f(fConst13)) + std::fabs(-fConst15))));
		float fConst18 = ((iConst16) ? 0.5f * (std::fabs(-fConst14) / fConst17) : fConst17);
		float fConst19 = ((iConst16) ? ((-fConst14 < 0.0f) ? -fConst17 : fConst17) : -(0.5f * (fConst14 / fConst17)));
		float fConst20 = float((((fConst13 * (0.70710677f * fConst19 - 0.70710677f * fConst18)) < 0.0f) ? -1 : 1));
		fConst21 = std::max<float>(1.1754944e-38f, fConst12 * std::max<float>(1.1754944e-38f, std::sqrt(0.25f * (Fs_micdrive_faustpower2_f(fConst18 * fConst20 - 0.70710677f * fConst13) + Fs_micdrive_faustpower2_f(0.70710677f * fConst13 + fConst19 * fConst20)))));
		float fConst22 = Fs_micdrive_faustpower2_f(std::min<float>(1.0f, fConst10 / fConst21));
		fConst23 = fConst21 * fConst22;
		fConst24 = 0.5f / fConst0;
		fConst25 = std::min<float>(3.4028235e+38f, fConst11 / fConst21);
		float fConst26 = 1.4142135f * (fConst25 / (fConst22 + 1.0f));
		fConst27 = fConst26 + fConst24 * fConst23;
		fConst28 = fConst24 * fConst23 * fConst27 + 1.0f;
		fConst29 = fConst24 * fConst21 + fConst26;
		fConst30 = fConst24 * fConst21 * fConst29 + 1.0f;
		fConst31 = 1.0f / fConst0;
		fConst32 = 12395.8955f / fConst0;
		fConst33 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst34 = std::exp(-(7.142857f / fConst0));
		fConst35 = std::exp(-(2.5e+02f / fConst0));
		fConst36 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst37 = 2.0f * fConst36;
		fConst38 = 2.0f * fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.5e+03f);
		fHslider1 = FAUSTFLOAT(24.0f);
		fHslider2 = FAUSTFLOAT(2.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec11[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec12[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec8[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec9[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec6[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec3[l8] = 0.0f;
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
	virtual Fs_micdrive* clone() {
		return new Fs_micdrive();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Honk", &fHslider0, FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(3e+03f), FAUSTFLOAT(2.4f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider1, FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Squash", &fHslider2, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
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
		float fSlow0 = std::max<float>(0.001f, std::min<float>(float(fHslider0), fConst4));
		float fSlow1 = std::sin(fConst5 * fSlow0);
		float fSlow2 = fConst6 / fSlow1;
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst7 * fSlow0, 1.5676547f)));
		float fSlow4 = std::max<float>(std::fabs(fSlow2), 1.0f);
		float fSlow5 = fSlow4 * fSlow3;
		float fSlow6 = 1.0f / fSlow4;
		float fSlow7 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 * (fSlow2 + fSlow3) + 1.0f));
		float fSlow8 = fSlow5 * fSlow7;
		float fSlow9 = fConst32 / fSlow1;
		float fSlow10 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow11 = float(fHslider2);
		float fSlow12 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -5.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) * fConst25 - (fConst29 * fRec11[1] + fRec12[1]);
			float fTemp1 = fConst21 * fTemp0 / fConst30;
			fRec11[0] = fRec11[1] + fConst31 * fTemp1;
			float fTemp2 = fRec11[1] + fConst24 * fTemp1;
			float fTemp3 = fConst21 * fTemp2;
			fRec12[0] = fRec12[1] + fConst31 * fTemp3;
			float fRec13 = fRec12[1] + fConst24 * fTemp3;
			float fTemp4 = fRec13 * fConst25 - (fConst27 * fRec8[1] + fRec9[1]);
			float fTemp5 = fConst23 * fTemp4 / fConst28;
			fRec8[0] = fRec8[1] + fConst31 * fTemp5;
			float fTemp6 = fRec8[1] + fConst24 * fTemp5;
			float fTemp7 = fConst23 * fTemp6;
			fRec9[0] = fRec9[1] + fConst31 * fTemp7;
			float fRec10 = fTemp4 / fConst28;
			float fTemp8 = fRec10 - fSlow6 * (fSlow6 * (fSlow5 * fRec5[1] + fRec6[1]) + fSlow2 * fRec5[1]);
			float fTemp9 = fRec5[1] + fSlow8 * fTemp8;
			fRec5[0] = 2.0f * fTemp9 - fRec5[1];
			float fTemp10 = fRec6[1] + fSlow5 * fTemp9;
			fRec6[0] = 2.0f * fTemp10 - fRec6[1];
			float fRec7 = fSlow7 * fTemp8 + fSlow6 * (fSlow6 * fTemp10 + fSlow9 * fTemp9);
			float fTemp11 = tanhf(fSlow10 * fRec7 + 0.35f);
			fVec0[0] = fTemp11 - fConst3;
			fRec4[0] = fConst33 * fRec4[1] + fTemp11 - fVec0[1] - fConst3;
			float fTemp12 = std::fabs(fRec4[0]);
			float fTemp13 = ((fTemp12 > fRec3[1]) ? fConst35 : fConst34);
			fRec3[0] = fTemp12 * (1.0f - fTemp13) + fRec3[1] * fTemp13;
			float fTemp14 = 2.0f * (fRec4[0] / (fSlow11 * fRec3[0] + 1.0f));
			float fTemp15 = fTemp14 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst37 * fTemp15;
			float fTemp16 = fRec0[1] + fConst36 * fTemp15;
			fRec1[0] = fRec1[1] + fConst38 * fTemp16;
			float fRec2 = fRec1[1] + fConst1 * fTemp16;
			float fTemp17 = fSlow12 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp17);
			output1[i0] = FAUSTFLOAT(fTemp17);
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fVec0[1] = fVec0[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFs_micdrive()    { return new Fs_micdrive(); }

class Fm_swirlSIG0 {
  private:
	int iVec1[2];
	int iRec7[2];
  public:
	int getNumInputsFm_swirlSIG0() {
		return 0;
	}
	int getNumOutputsFm_swirlSIG0() {
		return 1;
	}
	void instanceInitFm_swirlSIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec1[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec7[l3] = 0;
		}
	}
	void fillFm_swirlSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec7[0] = (iVec1[1] + iRec7[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec7[0]));
			iVec1[1] = iVec1[0];
			iRec7[1] = iRec7[0];
		}
	}
};
static Fm_swirlSIG0* newFm_swirlSIG0() { return (Fm_swirlSIG0*)new Fm_swirlSIG0(); }
static void deleteFm_swirlSIG0(Fm_swirlSIG0* dsp) { delete dsp; }
static float ftbl0Fm_swirlSIG0[65536];
class Fm_swirl : public dsp {
 private:
	int iVec0[2];
	float fRec6[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider1;
	float fRec5[2];
	float fRec4[2];
	float fRec3[2];
	float fRec2[2];
	float fRec1[2];
	float fRec0[2];
	int IOTA0;
	float fVec2[2048];
	int iConst3;
	float fConst4;
	FAUSTFLOAT fHslider2;
	float fConst5;
 public:
	Fm_swirl() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_swirlSIG0* sig0 = newFm_swirlSIG0();
		sig0->instanceInitFm_swirlSIG0(sample_rate);
		sig0->fillFm_swirlSIG0(65536, ftbl0Fm_swirlSIG0);
		deleteFm_swirlSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		float fConst2 = 0.5f * fConst0;
		iConst3 = int(fConst2) + 1;
		fConst4 = float(iConst3);
		fConst5 = fConst2 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.8f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec6[l1] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec8[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec9[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec2[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec1[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec0[l11] = 0.0f;
		}
		IOTA0 = 0;
		for (int l12 = 0; l12 < 2048; l12 = l12 + 1) {
			fVec2[l12] = 0.0f;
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
	virtual Fm_swirl* clone() {
		return new Fm_swirl();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Pull", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.05f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00795f));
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
		float fSlow5 = 0.375f * float(fHslider1);
		float fSlow6 = 0.003f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			iVec0[0] = 1;
			fRec6[0] = fTemp0 + 0.3f * fRec6[1];
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow3 + iRec9[1];
			iRec8[0] = ((iTemp1) ? 0 : (iSlow4 + iRec8[1] + (iTemp2 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = ftbl0Fm_swirlSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec8[0] >> 6)), 65535))];
			float fTemp4 = 0.96f - fSlow5 * (fTemp3 + 1.0f);
			fRec5[0] = fRec6[1] + fTemp4 * (fRec5[1] - fRec6[0]);
			fRec4[0] = fRec5[1] + fTemp4 * (fRec4[1] - fRec5[0]);
			fRec3[0] = fRec4[1] + fTemp4 * (fRec3[1] - fRec4[0]);
			fRec2[0] = fRec3[1] + fTemp4 * (fRec2[1] - fRec3[0]);
			fRec1[0] = fRec2[1] + fTemp4 * (fRec1[1] - fRec2[0]);
			fRec0[0] = fRec1[1] + fTemp4 * (fRec0[1] - fRec1[0]);
			float fTemp5 = fRec0[0] + fTemp0;
			fVec2[IOTA0 & 2047] = fTemp5;
			float fTemp6 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * fTemp3 + 0.004f), fConst5));
			int iTemp7 = int(std::min<float>(fConst4, fTemp6));
			float fTemp8 = std::floor(fTemp6);
			float fTemp9 = 0.6f * (fVec2[(IOTA0 - std::min<int>(iConst3, std::max<int>(0, iTemp7))) & 2047] * (fTemp8 + (1.0f - fTemp6)) + (fTemp6 - fTemp8) * fVec2[(IOTA0 - std::min<int>(iConst3, std::max<int>(0, iTemp7 + 1))) & 2047]);
			output0[i0] = FAUSTFLOAT(fTemp9);
			output1[i0] = FAUSTFLOAT(fTemp9);
			iVec0[1] = iVec0[0];
			fRec6[1] = fRec6[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec2[1] = fRec2[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFm_swirl()    { return new Fm_swirl(); }

class Fm_phasewith : public dsp {
 private:
	float fVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec6[2];
	FAUSTFLOAT fHslider1;
	float fRec5[2];
	float fRec4[2];
	float fRec3[2];
	float fRec2[2];
	float fRec1[2];
	float fRec0[2];
 public:
	Fm_phasewith() {}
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
		fConst2 = std::exp(-(2.5e+02f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(5.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec6[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec5[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec4[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec1[l6] = 0.0f;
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
	virtual Fm_phasewith* clone() {
		return new Fm_phasewith();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Fall", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00147f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Sensitivity", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(25.0f), FAUSTFLOAT(0.025f));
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
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			fVec0[0] = fTemp0;
			float fTemp1 = 0.5f * fTemp0;
			float fTemp2 = std::fabs(fTemp1);
			float fTemp3 = ((fTemp2 > fRec6[1]) ? fConst2 : fSlow2);
			fRec6[0] = fTemp2 * (1.0f - fTemp3) + fRec6[1] * fTemp3;
			float fTemp4 = 0.95f - 0.85f * std::min<float>(1.0f, fSlow3 * fRec6[0]);
			fRec5[0] = fTemp4 * fRec5[1] - 0.5f * (fTemp0 * fTemp4 - fVec0[1]);
			fRec4[0] = fRec5[1] + fTemp4 * (fRec4[1] - fRec5[0]);
			fRec3[0] = fRec4[1] + fTemp4 * (fRec3[1] - fRec4[0]);
			fRec2[0] = fRec3[1] + fTemp4 * (fRec2[1] - fRec3[0]);
			fRec1[0] = fRec2[1] + fTemp4 * (fRec1[1] - fRec2[0]);
			fRec0[0] = fRec1[1] + fTemp4 * (fRec0[1] - fRec1[0]);
			float fTemp5 = 0.7f * (fRec0[0] + fTemp1);
			output0[i0] = FAUSTFLOAT(fTemp5);
			output1[i0] = FAUSTFLOAT(fTemp5);
			fVec0[1] = fVec0[0];
			fRec6[1] = fRec6[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec2[1] = fRec2[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFm_phasewith()    { return new Fm_phasewith(); }

class Fm_stringboxSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFm_stringboxSIG0() {
		return 0;
	}
	int getNumOutputsFm_stringboxSIG0() {
		return 1;
	}
	void instanceInitFm_stringboxSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFm_stringboxSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fm_stringboxSIG0* newFm_stringboxSIG0() { return (Fm_stringboxSIG0*)new Fm_stringboxSIG0(); }
static void deleteFm_stringboxSIG0(Fm_stringboxSIG0* dsp) { delete dsp; }
class Fm_stringboxSIG1 {
  private:
	int iVec2[2];
	int iRec5[2];
  public:
	int getNumInputsFm_stringboxSIG1() {
		return 0;
	}
	int getNumOutputsFm_stringboxSIG1() {
		return 1;
	}
	void instanceInitFm_stringboxSIG1(int sample_rate) {
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iVec2[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec5[l8] = 0;
		}
	}
	void fillFm_stringboxSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec2[0] = 1;
			iRec5[0] = (iVec2[1] + iRec5[1]) % 65536;
			table[i2] = std::cos(9.58738e-05f * float(iRec5[0]));
			iVec2[1] = iVec2[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fm_stringboxSIG1* newFm_stringboxSIG1() { return (Fm_stringboxSIG1*)new Fm_stringboxSIG1(); }
static void deleteFm_stringboxSIG1(Fm_stringboxSIG1* dsp) { delete dsp; }
static float ftbl0Fm_stringboxSIG0[65536];
static float ftbl1Fm_stringboxSIG1[65536];
class Fm_stringbox : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider2;
	float fConst3;
	int IOTA0;
	float fVec3[4096];
	int iConst4;
	float fConst5;
 public:
	Fm_stringbox() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_stringboxSIG0* sig0 = newFm_stringboxSIG0();
		sig0->instanceInitFm_stringboxSIG0(sample_rate);
		sig0->fillFm_stringboxSIG0(65536, ftbl0Fm_stringboxSIG0);
		Fm_stringboxSIG1* sig1 = newFm_stringboxSIG1();
		sig1->instanceInitFm_stringboxSIG1(sample_rate);
		sig1->fillFm_stringboxSIG1(65536, ftbl1Fm_stringboxSIG1);
		deleteFm_stringboxSIG0(sig0);
		deleteFm_stringboxSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		float fConst2 = 0.5f * fConst0;
		fConst3 = fConst2 + -2.0f;
		iConst4 = int(fConst2) + 1;
		fConst5 = float(iConst4);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(6.0f);
		fHslider2 = FAUSTFLOAT(0.7f);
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
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec3[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec4[l6] = 0;
		}
		IOTA0 = 0;
		for (int l9 = 0; l9 < 4096; l9 = l9 + 1) {
			fVec3[l9] = 0.0f;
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
	virtual Fm_stringbox* clone() {
		return new Fm_stringbox();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider2, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Slow", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.1f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0029f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Fast", &fHslider1, FAUSTFLOAT(6.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.007f));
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
		float fSlow5 = fConst1 * float(fHslider1);
		float fSlow6 = 1.0737418e+09f * (fSlow5 - std::rint(fSlow5));
		float fSlow7 = std::floor(fSlow6);
		int iSlow8 = int(16777216.0f * (fSlow6 - fSlow7));
		int iSlow9 = int(fSlow7);
		float fSlow10 = 0.003f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535));
			float fTemp3 = ftbl0Fm_stringboxSIG0[iTemp2];
			int iTemp4 = iSlow8 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow9 + iRec3[1] + (iTemp4 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp4 & 16777215);
			int iTemp5 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535));
			float fTemp6 = ftbl0Fm_stringboxSIG0[iTemp5];
			float fTemp7 = ftbl1Fm_stringboxSIG1[iTemp5];
			float fTemp8 = 0.22f * (0.8682146f * fTemp7 - 0.4961889f * fTemp6);
			float fTemp9 = ftbl1Fm_stringboxSIG1[iTemp2];
			float fTemp10 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow10 * (0.8682146f * fTemp9 + fTemp8 - 0.4961889f * fTemp3) + 0.007f), fConst3));
			float fTemp11 = std::floor(fTemp10);
			float fTemp12 = float(input0[i0]) + float(input1[i0]);
			fVec3[IOTA0 & 4095] = fTemp12;
			int iTemp13 = int(std::min<float>(fConst5, fTemp10));
			float fTemp14 = 0.22f * fTemp6;
			float fTemp15 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow10 * (fTemp3 + fTemp14) + 0.007f), fConst3));
			int iTemp16 = int(std::min<float>(fConst5, fTemp15));
			float fTemp17 = std::floor(fTemp15);
			float fTemp18 = 0.22f * (0.50759315f * fTemp6 + 0.8615969f * fTemp7);
			float fTemp19 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.007f - fSlow10 * (0.50759315f * fTemp3 + 0.8615969f * fTemp9 + fTemp18)), fConst3));
			float fTemp20 = std::floor(fTemp19);
			int iTemp21 = int(std::min<float>(fConst5, fTemp19));
			output0[i0] = FAUSTFLOAT(0.25f * ((fTemp19 - fTemp20) * fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp21 + 1))) & 4095] + fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp21))) & 4095] * (fTemp20 + (1.0f - fTemp19)) + (fTemp10 - fTemp11) * fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp13 + 1))) & 4095] + fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp16))) & 4095] * (fTemp17 + (1.0f - fTemp15)) + (fTemp15 - fTemp17) * fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp16 + 1))) & 4095] + fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp13))) & 4095] * (fTemp11 + (1.0f - fTemp10))));
			float fTemp22 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow10 * (fTemp8 + 0.52404433f * fTemp9 - 0.851691f * fTemp3) + 0.007f), fConst3));
			float fTemp23 = std::floor(fTemp22);
			int iTemp24 = int(std::min<float>(fConst5, fTemp22));
			float fTemp25 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow10 * (fTemp14 + 0.87758255f * fTemp3 + 0.47942555f * fTemp9) + 0.007f), fConst3));
			int iTemp26 = int(std::min<float>(fConst5, fTemp25));
			float fTemp27 = std::floor(fTemp25);
			float fTemp28 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.007f - fSlow10 * (fTemp18 + 0.03238332f * fTemp3 + 0.99947554f * fTemp9)), fConst3));
			float fTemp29 = std::floor(fTemp28);
			int iTemp30 = int(std::min<float>(fConst5, fTemp28));
			output1[i0] = FAUSTFLOAT(0.25f * ((fTemp28 - fTemp29) * fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp30 + 1))) & 4095] + fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp30))) & 4095] * (fTemp29 + (1.0f - fTemp28)) + (fTemp22 - fTemp23) * fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp24 + 1))) & 4095] + fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp26))) & 4095] * (fTemp27 + (1.0f - fTemp25)) + (fTemp25 - fTemp27) * fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp26 + 1))) & 4095] + fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp24))) & 4095] * (fTemp23 + (1.0f - fTemp22))));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFm_stringbox()    { return new Fm_stringbox(); }

class Fm_tapeflutterSIG0 {
  private:
	int iVec2[2];
	int iRec9[2];
  public:
	int getNumInputsFm_tapeflutterSIG0() {
		return 0;
	}
	int getNumOutputsFm_tapeflutterSIG0() {
		return 1;
	}
	void instanceInitFm_tapeflutterSIG0(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec2[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec9[l9] = 0;
		}
	}
	void fillFm_tapeflutterSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec9[0] = (iVec2[1] + iRec9[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec9[0]));
			iVec2[1] = iVec2[0];
			iRec9[1] = iRec9[0];
		}
	}
};
static Fm_tapeflutterSIG0* newFm_tapeflutterSIG0() { return (Fm_tapeflutterSIG0*)new Fm_tapeflutterSIG0(); }
static void deleteFm_tapeflutterSIG0(Fm_tapeflutterSIG0* dsp) { delete dsp; }
static float ftbl0Fm_tapeflutterSIG0[65536];
static float Fm_tapeflutter_faustpower3_f(float value) {
	return value * value * value;
}
class Fm_tapeflutter : public dsp {
 private:
	int iVec0[2];
	int IOTA0;
	float fVec1[131072];
	int fSampleRate;
	float fConst0;
	int iConst2;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst7;
	float fConst8;
	float fRec6[2];
	float fRec7[2];
	int iRec8[2];
	float fRec5[2];
	float fConst9;
	float fConst10;
	float fRec2[2];
	float fConst11;
	float fRec3[2];
	FAUSTFLOAT fHslider0;
	float fConst12;
	int iRec10[2];
	int iRec11[2];
	FAUSTFLOAT fHslider1;
	float fConst13;
	FAUSTFLOAT fHslider2;
	float fConst14;
	float fRec0[2];
	float fVec3[131072];
	float fRec12[2];
 public:
	Fm_tapeflutter() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_tapeflutterSIG0* sig0 = newFm_tapeflutterSIG0();
		sig0->instanceInitFm_tapeflutterSIG0(sample_rate);
		sig0->fillFm_tapeflutterSIG0(65536, ftbl0Fm_tapeflutterSIG0);
		deleteFm_tapeflutterSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(25.132742f / fConst0, 1.5676547f)));
		fConst5 = fConst4 + 1.4142135f;
		float fConst6 = 50.265484f / fConst0;
		fConst7 = std::cos(fConst6);
		fConst8 = std::sin(fConst6);
		fConst9 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * fConst5 + 1.0f));
		fConst10 = 2.0f * fConst9;
		fConst11 = 2.0f * fConst4;
		fConst12 = 1.0f / fConst0;
		fConst13 = fConst1 + -2.0f;
		fConst14 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.1f);
		fHslider1 = FAUSTFLOAT(0.3f);
		fHslider2 = FAUSTFLOAT(7e+03f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec6[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec7[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec8[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec3[l7] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec10[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec11[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec0[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 131072; l13 = l13 + 1) {
			fVec3[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec12[l14] = 0.0f;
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
	virtual Fm_tapeflutter* clone() {
		return new Fm_tapeflutter();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Slack", &fHslider1, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Turn", &fHslider0, FAUSTFLOAT(1.1f), FAUSTFLOAT(0.2f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0058f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(7e+03f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(12.5f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst12 * float(fHslider0);
		float fSlow1 = 1.0737418e+09f * (fSlow0 - std::rint(fSlow0));
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(16777216.0f * (fSlow1 - fSlow2));
		int iSlow4 = int(fSlow2);
		float fSlow5 = 0.008f * float(fHslider1);
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst14 * float(fHslider2), 1.5676547f)));
		float fSlow7 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 + 1.0f));
		float fSlow8 = 2.0f * fSlow7;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = float(input0[i0]);
			fVec1[IOTA0 & 131071] = fTemp0;
			fRec6[0] = fConst8 * fRec7[1] + fConst7 * fRec6[1];
			int iTemp1 = 1 - iVec0[1];
			fRec7[0] = float(iTemp1) + fConst7 * fRec7[1] - fConst8 * fRec6[1];
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			fRec5[0] = (((fRec6[1] <= 0.0f) & (fRec6[0] > 0.0f)) ? 4.656613e-10f * float(iRec8[0]) : fRec5[1]);
			float fTemp2 = fRec5[0] - (fConst5 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fConst10 * fTemp2;
			float fTemp3 = fRec2[1] + fConst9 * fTemp2;
			fRec3[0] = fRec3[1] + fConst11 * fTemp3;
			float fRec4 = fRec3[1] + fConst4 * fTemp3;
			int iTemp4 = iSlow3 + iRec11[1];
			iRec10[0] = ((iTemp1) ? 0 : (iSlow4 + iRec10[1] + (iTemp4 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp1) ? 0 : iTemp4 & 16777215);
			float fTemp5 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * (Fm_tapeflutter_faustpower3_f(ftbl0Fm_tapeflutterSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec10[0] >> 6)), 65535))]) + 0.25f * fRec4) + 0.01f), fConst13));
			int iTemp6 = int(std::min<float>(fConst3, fTemp5));
			int iTemp7 = std::min<int>(iConst2, std::max<int>(0, iTemp6 + 1));
			float fTemp8 = std::floor(fTemp5);
			float fTemp9 = fTemp5 - fTemp8;
			float fTemp10 = fTemp8 + (1.0f - fTemp5);
			int iTemp11 = std::min<int>(iConst2, std::max<int>(0, iTemp6));
			float fTemp12 = fVec1[(IOTA0 - iTemp11) & 131071] * fTemp10 + fTemp9 * fVec1[(IOTA0 - iTemp7) & 131071] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow8 * fTemp12;
			float fRec1 = fRec0[1] + fSlow7 * fTemp12;
			output0[i0] = FAUSTFLOAT(fRec1);
			float fTemp13 = float(input1[i0]);
			fVec3[IOTA0 & 131071] = fTemp13;
			float fTemp14 = fTemp10 * fVec3[(IOTA0 - iTemp11) & 131071] + fTemp9 * fVec3[(IOTA0 - iTemp7) & 131071] - fRec12[1];
			fRec12[0] = fRec12[1] + fSlow8 * fTemp14;
			float fRec13 = fRec12[1] + fSlow7 * fTemp14;
			output1[i0] = FAUSTFLOAT(fRec13);
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			iRec8[1] = iRec8[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			fRec0[1] = fRec0[0];
			fRec12[1] = fRec12[0];
		}
	}
};
dsp* makeFm_tapeflutter()    { return new Fm_tapeflutter(); }

class Fm_gatesynth : public dsp {
 private:
	FAUSTFLOAT fEntry0;
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	int iRec0[2];
	int iRec1[2];
	int iVec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider1;
 public:
	Fm_gatesynth() {}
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
		fEntry0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.0f);
		fHslider1 = FAUSTFLOAT(1.0f);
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
			iVec1[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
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
	virtual Fm_gatesynth* clone() {
		return new Fm_gatesynth();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Gallop':0;'Fives':1;'Sevens':2;'Clave':3}");
		ui_interface->addNumEntry("Pattern", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0058f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fEntry0);
		int iSlow1 = fSlow0 >= 2.0f;
		int iSlow2 = fSlow0 >= 1.0f;
		float fSlow3 = fConst0 * float(fHslider0);
		float fSlow4 = 1.0737418e+09f * (fSlow3 - std::rint(fSlow3));
		float fSlow5 = std::floor(fSlow4);
		int iSlow6 = int(16777216.0f * (fSlow4 - fSlow5));
		int iSlow7 = int(fSlow5);
		int iSlow8 = fSlow0 >= 3.0f;
		float fSlow9 = float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow6 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow7 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec0[0] >> 6);
			int iTemp3 = ((iSlow1) ? ((iSlow8) ? int(73.0f / float(int(std::pow(float(2), float(int(4.7683716e-07f * fTemp2)))))) & 1 : int(85.0f / float(int(std::pow(float(2), float(int(4.172325e-07f * fTemp2)))))) & 1) : ((iSlow2) ? int(21.0f / float(int(std::pow(float(2), float(int(2.9802322e-07f * fTemp2)))))) & 1 : int(13.0f / float(int(std::pow(float(2), float(int(2.3841858e-07f * fTemp2)))))) & 1));
			iVec1[0] = iTemp3;
			fRec2[0] = 0.992f * (fRec2[1] + std::min<float>(3.4028235e+38f, float(iVec1[1] - iTemp3)));
			float fTemp4 = 1.0f - fSlow9 * (1.0f - (fRec2[0] + float(iTemp3)));
			output0[i0] = FAUSTFLOAT(float(input0[i0]) * fTemp4);
			output1[i0] = FAUSTFLOAT(float(input1[i0]) * fTemp4);
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			iVec1[1] = iVec1[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFm_gatesynth()    { return new Fm_gatesynth(); }

class Fw_comb : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int IOTA0;
	int fSampleRate;
	float fConst0;
	int iConst2;
	float fConst3;
	FAUSTFLOAT fHslider1;
	float fConst4;
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fRec1[2];
	FAUSTFLOAT fHslider3;
	float fRec0[4096];
 public:
	Fw_comb() {}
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
		float fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		fConst4 = fConst1 + -2.0f;
		fConst5 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(1.8e+02f);
		fHslider2 = FAUSTFLOAT(4.5e+03f);
		fHslider3 = FAUSTFLOAT(0.88f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 4096; l1 = l1 + 1) {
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
	virtual Fw_comb* clone() {
		return new Fw_comb();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Pipe", &fHslider1, FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.15f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(4.5e+03f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.4f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(0.88f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.985f), FAUSTFLOAT(0.000985f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 0.5f * (1.0f - fSlow0);
		float fSlow2 = std::max<float>(0.0f, std::min<float>(fConst0 / float(fHslider1), fConst4));
		int iSlow3 = int(std::min<float>(fConst3, fSlow2));
		int iSlow4 = std::min<int>(iConst2, std::max<int>(0, iSlow3 + 1)) + 1;
		float fSlow5 = std::floor(fSlow2);
		float fSlow6 = fSlow2 - fSlow5;
		int iSlow7 = std::min<int>(iConst2, std::max<int>(0, iSlow3)) + 1;
		float fSlow8 = fSlow5 + (1.0f - fSlow2);
		float fSlow9 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider2), 1.5676547f)));
		float fSlow10 = fSlow9 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow9 + 1.0f));
		float fSlow11 = 2.0f * fSlow10;
		float fSlow12 = fSlow0 * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = fSlow8 * fRec0[(IOTA0 - iSlow7) & 4095] + fSlow6 * fRec0[(IOTA0 - iSlow4) & 4095] - fRec1[1];
			fRec1[0] = fRec1[1] + fSlow11 * fTemp1;
			float fRec2 = fRec1[1] + fSlow10 * fTemp1;
			fRec0[IOTA0 & 4095] = 0.5f * (fTemp0 + fSlow12 * fRec2);
			float fTemp2 = fRec0[IOTA0 & 4095] + fSlow1 * fTemp0;
			output0[i0] = FAUSTFLOAT(fTemp2);
			output1[i0] = FAUSTFLOAT(fTemp2);
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFw_comb()    { return new Fw_comb(); }

class Fw_eq6 : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider1;
	float fConst6;
	float fConst7;
	FAUSTFLOAT fHslider2;
	float fConst9;
	float fConst10;
	FAUSTFLOAT fHslider3;
	float fConst12;
	float fConst13;
	FAUSTFLOAT fHslider4;
	float fConst15;
	float fConst16;
	FAUSTFLOAT fHslider5;
	float fConst18;
	float fConst19;
	float fRec15[2];
	float fRec16[2];
	float fRec12[2];
	float fRec13[2];
	float fRec9[2];
	float fRec10[2];
	float fRec6[2];
	float fRec7[2];
	float fRec3[2];
	float fRec4[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider6;
 public:
	Fw_eq6() {}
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
		float fConst2 = std::max<float>(0.001f, std::min<float>(3.2e+03f, fConst1)) / fConst0;
		fConst3 = 16084.954f / (fConst0 * std::sin(6.2831855f * fConst2));
		fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst2, 1.5676547f)));
		float fConst5 = std::max<float>(0.001f, std::min<float>(1.6e+03f, fConst1)) / fConst0;
		fConst6 = 8042.477f / (fConst0 * std::sin(6.2831855f * fConst5));
		fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst8 = std::max<float>(0.001f, std::min<float>(8e+02f, fConst1)) / fConst0;
		fConst9 = 4021.2385f / (fConst0 * std::sin(6.2831855f * fConst8));
		fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst8, 1.5676547f)));
		float fConst11 = std::max<float>(0.001f, std::min<float>(4e+02f, fConst1)) / fConst0;
		fConst12 = 2010.6193f / (fConst0 * std::sin(6.2831855f * fConst11));
		fConst13 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst11, 1.5676547f)));
		float fConst14 = std::max<float>(0.001f, std::min<float>(2e+02f, fConst1)) / fConst0;
		fConst15 = 1005.30963f / (fConst0 * std::sin(6.2831855f * fConst14));
		fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst14, 1.5676547f)));
		float fConst17 = std::max<float>(0.001f, std::min<float>(1e+02f, fConst1)) / fConst0;
		fConst18 = 502.65482f / (fConst0 * std::sin(6.2831855f * fConst17));
		fConst19 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst17, 1.5676547f)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4.0f);
		fHslider1 = FAUSTFLOAT(5.0f);
		fHslider2 = FAUSTFLOAT(3.0f);
		fHslider3 = FAUSTFLOAT(-3.0f);
		fHslider4 = FAUSTFLOAT(0.0f);
		fHslider5 = FAUSTFLOAT(0.0f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec15[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec16[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec12[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec13[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec9[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec10[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec0[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec1[l11] = 0.0f;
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
	virtual Fw_eq6* clone() {
		return new Fw_eq6();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider5, "1", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 100", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(-18.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 200", &fHslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(-18.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 400", &fHslider3, FAUSTFLOAT(-3.0f), FAUSTFLOAT(-18.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 800", &fHslider2, FAUSTFLOAT(3.0f), FAUSTFLOAT(-18.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider1, "5", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 1k6", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(-18.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider0, "6", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 3k2", &fHslider0, FAUSTFLOAT(4.0f), FAUSTFLOAT(-18.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.036f));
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
		float fSlow2 = fConst3 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0));
		float fSlow3 = ((iSlow1) ? fConst3 : fSlow2);
		float fSlow4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * (fConst4 + fSlow3) + 1.0f));
		float fSlow5 = std::max<float>(std::fabs(fSlow3), 1.0f);
		float fSlow6 = float(fHslider1);
		int iSlow7 = fSlow6 > 0.0f;
		float fSlow8 = fConst6 * std::pow(1e+01f, 0.05f * std::fabs(fSlow6));
		float fSlow9 = ((iSlow7) ? fConst6 : fSlow8);
		float fSlow10 = std::min<float>(3.4028235e+38f, 1.0f / (fConst7 * (fConst7 + fSlow9) + 1.0f));
		float fSlow11 = std::max<float>(std::fabs(fSlow9), 1.0f);
		float fSlow12 = float(fHslider2);
		int iSlow13 = fSlow12 > 0.0f;
		float fSlow14 = fConst9 * std::pow(1e+01f, 0.05f * std::fabs(fSlow12));
		float fSlow15 = ((iSlow13) ? fConst9 : fSlow14);
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / (fConst10 * (fConst10 + fSlow15) + 1.0f));
		float fSlow17 = std::max<float>(std::fabs(fSlow15), 1.0f);
		float fSlow18 = float(fHslider3);
		int iSlow19 = fSlow18 > 0.0f;
		float fSlow20 = fConst12 * std::pow(1e+01f, 0.05f * std::fabs(fSlow18));
		float fSlow21 = ((iSlow19) ? fConst12 : fSlow20);
		float fSlow22 = std::min<float>(3.4028235e+38f, 1.0f / (fConst13 * (fConst13 + fSlow21) + 1.0f));
		float fSlow23 = std::max<float>(std::fabs(fSlow21), 1.0f);
		float fSlow24 = float(fHslider4);
		int iSlow25 = fSlow24 > 0.0f;
		float fSlow26 = fConst15 * std::pow(1e+01f, 0.05f * std::fabs(fSlow24));
		float fSlow27 = ((iSlow25) ? fConst15 : fSlow26);
		float fSlow28 = std::min<float>(3.4028235e+38f, 1.0f / (fConst16 * (fConst16 + fSlow27) + 1.0f));
		float fSlow29 = std::max<float>(std::fabs(fSlow27), 1.0f);
		float fSlow30 = float(fHslider5);
		int iSlow31 = fSlow30 > 0.0f;
		float fSlow32 = fConst18 * std::pow(1e+01f, 0.05f * std::fabs(fSlow30));
		float fSlow33 = ((iSlow31) ? fConst18 : fSlow32);
		float fSlow34 = std::min<float>(3.4028235e+38f, 1.0f / (fConst19 * (fConst19 + fSlow33) + 1.0f));
		float fSlow35 = std::max<float>(std::fabs(fSlow33), 1.0f);
		float fSlow36 = ((iSlow31) ? fSlow32 : fConst18);
		float fSlow37 = ((iSlow25) ? fSlow26 : fConst15);
		float fSlow38 = ((iSlow19) ? fSlow20 : fConst12);
		float fSlow39 = ((iSlow13) ? fSlow14 : fConst9);
		float fSlow40 = ((iSlow7) ? fSlow8 : fConst6);
		float fSlow41 = ((iSlow1) ? fSlow2 : fConst3);
		float fSlow42 = std::pow(1e+01f, 0.05f * (float(fHslider6) + -2.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - (fSlow33 * fRec15[1] + (fConst19 * fSlow35 * fRec15[1] + fRec16[1]) / fSlow35) / fSlow35;
			float fTemp1 = fRec15[1] + fConst19 * fSlow35 * fTemp0 * fSlow34;
			fRec15[0] = 2.0f * fTemp1 - fRec15[1];
			float fTemp2 = fRec16[1] + fConst19 * fSlow35 * fTemp1;
			fRec16[0] = 2.0f * fTemp2 - fRec16[1];
			float fRec17 = fTemp0 * fSlow34 + (fTemp1 * fSlow36 + fTemp2 / fSlow35) / fSlow35;
			float fTemp3 = fRec17 - (fSlow27 * fRec12[1] + (fConst16 * fSlow29 * fRec12[1] + fRec13[1]) / fSlow29) / fSlow29;
			float fTemp4 = fRec12[1] + fConst16 * fSlow29 * fTemp3 * fSlow28;
			fRec12[0] = 2.0f * fTemp4 - fRec12[1];
			float fTemp5 = fRec13[1] + fConst16 * fSlow29 * fTemp4;
			fRec13[0] = 2.0f * fTemp5 - fRec13[1];
			float fRec14 = fTemp3 * fSlow28 + (fTemp4 * fSlow37 + fTemp5 / fSlow29) / fSlow29;
			float fTemp6 = fRec14 - (fSlow21 * fRec9[1] + (fConst13 * fSlow23 * fRec9[1] + fRec10[1]) / fSlow23) / fSlow23;
			float fTemp7 = fRec9[1] + fConst13 * fSlow23 * fTemp6 * fSlow22;
			fRec9[0] = 2.0f * fTemp7 - fRec9[1];
			float fTemp8 = fRec10[1] + fConst13 * fSlow23 * fTemp7;
			fRec10[0] = 2.0f * fTemp8 - fRec10[1];
			float fRec11 = fTemp6 * fSlow22 + (fTemp7 * fSlow38 + fTemp8 / fSlow23) / fSlow23;
			float fTemp9 = fRec11 - (fSlow15 * fRec6[1] + (fConst10 * fSlow17 * fRec6[1] + fRec7[1]) / fSlow17) / fSlow17;
			float fTemp10 = fRec6[1] + fConst10 * fSlow17 * fTemp9 * fSlow16;
			fRec6[0] = 2.0f * fTemp10 - fRec6[1];
			float fTemp11 = fRec7[1] + fConst10 * fSlow17 * fTemp10;
			fRec7[0] = 2.0f * fTemp11 - fRec7[1];
			float fRec8 = fTemp9 * fSlow16 + (fTemp10 * fSlow39 + fTemp11 / fSlow17) / fSlow17;
			float fTemp12 = fRec8 - (fSlow9 * fRec3[1] + (fConst7 * fSlow11 * fRec3[1] + fRec4[1]) / fSlow11) / fSlow11;
			float fTemp13 = fRec3[1] + fConst7 * fSlow11 * fTemp12 * fSlow10;
			fRec3[0] = 2.0f * fTemp13 - fRec3[1];
			float fTemp14 = fRec4[1] + fConst7 * fSlow11 * fTemp13;
			fRec4[0] = 2.0f * fTemp14 - fRec4[1];
			float fRec5 = fTemp12 * fSlow10 + (fTemp13 * fSlow40 + fTemp14 / fSlow11) / fSlow11;
			float fTemp15 = fRec5 - (fSlow3 * fRec0[1] + (fConst4 * fSlow5 * fRec0[1] + fRec1[1]) / fSlow5) / fSlow5;
			float fTemp16 = fRec0[1] + fConst4 * fSlow5 * fTemp15 * fSlow4;
			fRec0[0] = 2.0f * fTemp16 - fRec0[1];
			float fTemp17 = fRec1[1] + fConst4 * fSlow5 * fTemp16;
			fRec1[0] = 2.0f * fTemp17 - fRec1[1];
			float fRec2 = fTemp15 * fSlow4 + (fTemp16 * fSlow41 + fTemp17 / fSlow5) / fSlow5;
			float fTemp18 = fSlow42 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp18);
			output1[i0] = FAUSTFLOAT(fTemp18);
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
dsp* makeFw_eq6()    { return new Fw_eq6(); }

class Fw_eqbass : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider1;
	float fConst6;
	float fConst7;
	FAUSTFLOAT fHslider2;
	float fConst9;
	float fConst10;
	FAUSTFLOAT fHslider3;
	float fConst12;
	float fConst13;
	FAUSTFLOAT fHslider4;
	float fConst15;
	float fConst16;
	FAUSTFLOAT fHslider5;
	float fConst18;
	float fConst19;
	float fRec17[2];
	float fRec18[2];
	float fRec14[2];
	float fRec15[2];
	float fRec11[2];
	float fRec12[2];
	float fRec8[2];
	float fRec9[2];
	float fRec5[2];
	float fRec6[2];
	float fRec2[2];
	float fRec3[2];
	float fConst21;
	float fConst22;
	float fConst23;
	float fRec0[2];
	FAUSTFLOAT fHslider6;
	float fRec20[2];
	FAUSTFLOAT fHslider7;
 public:
	Fw_eqbass() {}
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
		float fConst2 = std::max<float>(0.001f, std::min<float>(4.5e+03f, fConst1)) / fConst0;
		fConst3 = 22619.467f / (fConst0 * std::sin(6.2831855f * fConst2));
		fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst2, 1.5676547f)));
		float fConst5 = std::max<float>(0.001f, std::min<float>(8e+02f, fConst1)) / fConst0;
		fConst6 = 4021.2385f / (fConst0 * std::sin(6.2831855f * fConst5));
		fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst8 = std::max<float>(0.001f, std::min<float>(5.6e+02f, fConst1)) / fConst0;
		fConst9 = 2513.2742f / (fConst0 * std::sin(6.2831855f * fConst8));
		fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst8, 1.5676547f)));
		float fConst11 = std::max<float>(0.001f, std::min<float>(4e+02f, fConst1)) / fConst0;
		fConst12 = 2010.6193f / (fConst0 * std::sin(6.2831855f * fConst11));
		fConst13 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst11, 1.5676547f)));
		float fConst14 = std::max<float>(0.001f, std::min<float>(1.2e+02f, fConst1)) / fConst0;
		fConst15 = 603.1858f / (fConst0 * std::sin(6.2831855f * fConst14));
		fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst14, 1.5676547f)));
		float fConst17 = std::max<float>(0.001f, std::min<float>(5e+01f, fConst1)) / fConst0;
		fConst18 = 251.32741f / (fConst0 * std::sin(6.2831855f * fConst17));
		fConst19 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst17, 1.5676547f)));
		float fConst20 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst21 = std::min<float>(3.4028235e+38f, 1.0f / (fConst20 + 1.0f));
		fConst22 = fConst20 * fConst21;
		fConst23 = 2.0f * fConst22;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4.0f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(-5.0f);
		fHslider4 = FAUSTFLOAT(2.0f);
		fHslider5 = FAUSTFLOAT(5.0f);
		fHslider6 = FAUSTFLOAT(0.0f);
		fHslider7 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec17[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec18[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec14[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec15[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec11[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec12[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec8[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec9[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec5[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec6[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec2[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec3[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec0[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec20[l13] = 0.0f;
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
	virtual Fw_eqbass* clone() {
		return new Fw_eqbass();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider5, "1", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 50", &fHslider5, FAUSTFLOAT(5.0f), FAUSTFLOAT(-18.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 120", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(-18.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 400", &fHslider3, FAUSTFLOAT(-5.0f), FAUSTFLOAT(-18.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 500", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-18.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider1, "5", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 800", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(-18.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider0, "6", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 4k5", &fHslider0, FAUSTFLOAT(4.0f), FAUSTFLOAT(-18.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider6, "7", "");
		ui_interface->declare(&fHslider6, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 10k", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(-18.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.036f));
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
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = fConst3 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0));
		float fSlow3 = ((iSlow1) ? fConst3 : fSlow2);
		float fSlow4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * (fConst4 + fSlow3) + 1.0f));
		float fSlow5 = std::max<float>(std::fabs(fSlow3), 1.0f);
		float fSlow6 = float(fHslider1);
		int iSlow7 = fSlow6 > 0.0f;
		float fSlow8 = fConst6 * std::pow(1e+01f, 0.05f * std::fabs(fSlow6));
		float fSlow9 = ((iSlow7) ? fConst6 : fSlow8);
		float fSlow10 = std::min<float>(3.4028235e+38f, 1.0f / (fConst7 * (fConst7 + fSlow9) + 1.0f));
		float fSlow11 = std::max<float>(std::fabs(fSlow9), 1.0f);
		float fSlow12 = float(fHslider2);
		int iSlow13 = fSlow12 > 0.0f;
		float fSlow14 = fConst9 * std::pow(1e+01f, 0.05f * std::fabs(fSlow12));
		float fSlow15 = ((iSlow13) ? fConst9 : fSlow14);
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / (fConst10 * (fConst10 + fSlow15) + 1.0f));
		float fSlow17 = std::max<float>(std::fabs(fSlow15), 1.0f);
		float fSlow18 = float(fHslider3);
		int iSlow19 = fSlow18 > 0.0f;
		float fSlow20 = fConst12 * std::pow(1e+01f, 0.05f * std::fabs(fSlow18));
		float fSlow21 = ((iSlow19) ? fConst12 : fSlow20);
		float fSlow22 = std::min<float>(3.4028235e+38f, 1.0f / (fConst13 * (fConst13 + fSlow21) + 1.0f));
		float fSlow23 = std::max<float>(std::fabs(fSlow21), 1.0f);
		float fSlow24 = float(fHslider4);
		int iSlow25 = fSlow24 > 0.0f;
		float fSlow26 = fConst15 * std::pow(1e+01f, 0.05f * std::fabs(fSlow24));
		float fSlow27 = ((iSlow25) ? fConst15 : fSlow26);
		float fSlow28 = std::min<float>(3.4028235e+38f, 1.0f / (fConst16 * (fConst16 + fSlow27) + 1.0f));
		float fSlow29 = std::max<float>(std::fabs(fSlow27), 1.0f);
		float fSlow30 = float(fHslider5);
		int iSlow31 = fSlow30 > 0.0f;
		float fSlow32 = fConst18 * std::pow(1e+01f, 0.05f * std::fabs(fSlow30));
		float fSlow33 = ((iSlow31) ? fConst18 : fSlow32);
		float fSlow34 = std::min<float>(3.4028235e+38f, 1.0f / (fConst19 * (fConst19 + fSlow33) + 1.0f));
		float fSlow35 = std::max<float>(std::fabs(fSlow33), 1.0f);
		float fSlow36 = ((iSlow31) ? fSlow32 : fConst18);
		float fSlow37 = ((iSlow25) ? fSlow26 : fConst15);
		float fSlow38 = ((iSlow19) ? fSlow20 : fConst12);
		float fSlow39 = ((iSlow13) ? fSlow14 : fConst9);
		float fSlow40 = ((iSlow7) ? fSlow8 : fConst6);
		float fSlow41 = ((iSlow1) ? fSlow2 : fConst3);
		float fSlow42 = std::pow(1e+01f, 0.05f * float(fHslider6));
		float fSlow43 = std::pow(1e+01f, 0.05f * (float(fHslider7) + -2.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - (fSlow33 * fRec17[1] + (fConst19 * fSlow35 * fRec17[1] + fRec18[1]) / fSlow35) / fSlow35;
			float fTemp1 = fRec17[1] + fConst19 * fSlow35 * fTemp0 * fSlow34;
			fRec17[0] = 2.0f * fTemp1 - fRec17[1];
			float fTemp2 = fRec18[1] + fConst19 * fSlow35 * fTemp1;
			fRec18[0] = 2.0f * fTemp2 - fRec18[1];
			float fRec19 = fTemp0 * fSlow34 + (fTemp1 * fSlow36 + fTemp2 / fSlow35) / fSlow35;
			float fTemp3 = fRec19 - (fSlow27 * fRec14[1] + (fConst16 * fSlow29 * fRec14[1] + fRec15[1]) / fSlow29) / fSlow29;
			float fTemp4 = fRec14[1] + fConst16 * fSlow29 * fTemp3 * fSlow28;
			fRec14[0] = 2.0f * fTemp4 - fRec14[1];
			float fTemp5 = fRec15[1] + fConst16 * fSlow29 * fTemp4;
			fRec15[0] = 2.0f * fTemp5 - fRec15[1];
			float fRec16 = fTemp3 * fSlow28 + (fTemp4 * fSlow37 + fTemp5 / fSlow29) / fSlow29;
			float fTemp6 = fRec16 - (fSlow21 * fRec11[1] + (fConst13 * fSlow23 * fRec11[1] + fRec12[1]) / fSlow23) / fSlow23;
			float fTemp7 = fRec11[1] + fConst13 * fSlow23 * fTemp6 * fSlow22;
			fRec11[0] = 2.0f * fTemp7 - fRec11[1];
			float fTemp8 = fRec12[1] + fConst13 * fSlow23 * fTemp7;
			fRec12[0] = 2.0f * fTemp8 - fRec12[1];
			float fRec13 = fTemp6 * fSlow22 + (fTemp7 * fSlow38 + fTemp8 / fSlow23) / fSlow23;
			float fTemp9 = fRec13 - (fSlow15 * fRec8[1] + (fConst10 * fSlow17 * fRec8[1] + fRec9[1]) / fSlow17) / fSlow17;
			float fTemp10 = fRec8[1] + fConst10 * fSlow17 * fTemp9 * fSlow16;
			fRec8[0] = 2.0f * fTemp10 - fRec8[1];
			float fTemp11 = fRec9[1] + fConst10 * fSlow17 * fTemp10;
			fRec9[0] = 2.0f * fTemp11 - fRec9[1];
			float fRec10 = fTemp9 * fSlow16 + (fTemp10 * fSlow39 + fTemp11 / fSlow17) / fSlow17;
			float fTemp12 = fRec10 - (fSlow9 * fRec5[1] + (fConst7 * fSlow11 * fRec5[1] + fRec6[1]) / fSlow11) / fSlow11;
			float fTemp13 = fRec5[1] + fConst7 * fSlow11 * fTemp12 * fSlow10;
			fRec5[0] = 2.0f * fTemp13 - fRec5[1];
			float fTemp14 = fRec6[1] + fConst7 * fSlow11 * fTemp13;
			fRec6[0] = 2.0f * fTemp14 - fRec6[1];
			float fRec7 = fTemp12 * fSlow10 + (fTemp13 * fSlow40 + fTemp14 / fSlow11) / fSlow11;
			float fTemp15 = fRec7 - (fSlow3 * fRec2[1] + (fConst4 * fSlow5 * fRec2[1] + fRec3[1]) / fSlow5) / fSlow5;
			float fTemp16 = fRec2[1] + fConst4 * fSlow5 * fTemp15 * fSlow4;
			fRec2[0] = 2.0f * fTemp16 - fRec2[1];
			float fTemp17 = fRec3[1] + fConst4 * fSlow5 * fTemp16;
			fRec3[0] = 2.0f * fTemp17 - fRec3[1];
			float fRec4 = fTemp15 * fSlow4 + (fTemp16 * fSlow41 + fTemp17 / fSlow5) / fSlow5;
			float fTemp18 = fRec4 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst23 * fTemp18;
			float fRec1 = fConst21 * fTemp18;
			float fTemp19 = fRec4 - fRec20[1];
			fRec20[0] = fRec20[1] + fConst23 * fTemp19;
			float fRec21 = fRec20[1] + fConst22 * fTemp19;
			float fTemp20 = fSlow43 * (fRec21 + fSlow42 * fRec1);
			output0[i0] = FAUSTFLOAT(fTemp20);
			output1[i0] = FAUSTFLOAT(fTemp20);
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec20[1] = fRec20[0];
		}
	}
};
dsp* makeFw_eqbass()    { return new Fw_eqbass(); }

class Fw_cabsim : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst2;
	float fConst3;
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider3;
	float fConst6;
	float fRec15[2];
	float fRec16[2];
	float fRec12[2];
	float fRec13[2];
	float fConst7;
	float fRec9[2];
	float fRec10[2];
	float fConst8;
	float fRec6[2];
	float fRec7[2];
	float fRec3[2];
	float fRec4[2];
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[64];
	int iConst11;
	float fConst13;
	int iConst14;
	float fConst15;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
 public:
	Fw_cabsim() {}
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
		fConst2 = 0.499f * fConst0;
		fConst3 = 6.2831855f / fConst0;
		fConst4 = 3.7699113f / fConst0;
		fConst5 = 1.3312852f / fConst0;
		fConst6 = 2.3561945f / fConst0;
		fConst7 = 9.958178f / fConst0;
		fConst8 = 0.9424778f / fConst0;
		float fConst9 = std::max<float>(0.0f, 0.0003f * fConst0);
		int iConst10 = int(std::min<float>(257.0f, fConst9));
		iConst11 = std::min<int>(257, std::max<int>(0, iConst10 + 1));
		float fConst12 = std::floor(fConst9);
		fConst13 = fConst9 - fConst12;
		iConst14 = std::min<int>(257, std::max<int>(0, iConst10));
		fConst15 = fConst12 + (1.0f - fConst9);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4.8e+03f);
		fHslider1 = FAUSTFLOAT(5.0f);
		fHslider2 = FAUSTFLOAT(2.7e+03f);
		fHslider3 = FAUSTFLOAT(95.0f);
		fHslider4 = FAUSTFLOAT(0.4f);
		fHslider5 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec15[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec16[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec12[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec13[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec9[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec10[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec0[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec1[l11] = 0.0f;
		}
		IOTA0 = 0;
		for (int l12 = 0; l12 < 64; l12 = l12 + 1) {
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
	virtual Fw_cabsim* clone() {
		return new Fw_cabsim();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Box", &fHslider3, FAUSTFLOAT(95.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.15f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Bite", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.018f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Aim", &fHslider2, FAUSTFLOAT(2.7e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(5e+03f), FAUSTFLOAT(3.8f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Top", &fHslider0, FAUSTFLOAT(4.8e+03f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(7.0f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Second mic", &fHslider4, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 0.76536685f;
		float fSlow2 = fSlow0 + 1.847759f;
		float fSlow3 = float(fHslider1);
		int iSlow4 = fSlow3 > 0.0f;
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::max<float>(0.001f, std::min<float>(fSlow5, fConst2));
		float fSlow7 = std::sin(fConst3 * fSlow6);
		float fSlow8 = fConst4 * (fSlow5 * std::pow(1e+01f, 0.05f * std::fabs(fSlow3)) / fSlow7);
		float fSlow9 = fConst4 * (fSlow5 / fSlow7);
		float fSlow10 = ((iSlow4) ? fSlow9 : fSlow8);
		float fSlow11 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow6, 1.5676547f)));
		float fSlow12 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow11 * (fSlow11 + fSlow10) + 1.0f));
		float fSlow13 = std::max<float>(std::fabs(fSlow10), 1.0f);
		float fSlow14 = std::max<float>(0.001f, std::min<float>(0.18f * fSlow5, fConst2));
		float fSlow15 = fSlow5 / std::sin(fConst3 * fSlow14);
		float fSlow16 = fConst5 * fSlow15;
		float fSlow17 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow14, 1.5676547f)));
		float fSlow18 = std::max<float>(std::fabs(fSlow16), 1.0f);
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 1.0f / fSlow18;
		float fSlow21 = float(fHslider3);
		float fSlow22 = std::max<float>(0.001f, std::min<float>(1.25f * fSlow21, fConst2));
		float fSlow23 = fSlow21 / std::sin(fConst3 * fSlow22);
		float fSlow24 = fConst3 * fSlow23;
		float fSlow25 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow22, 1.5676547f)));
		float fSlow26 = std::max<float>(std::fabs(fSlow24), 1.0f);
		float fSlow27 = fSlow26 * fSlow25;
		float fSlow28 = 1.0f / fSlow26;
		float fSlow29 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * fSlow21, 1.5676547f)));
		float fSlow30 = fSlow29 + 1.4142135f;
		float fSlow31 = fSlow29 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow29 * fSlow30 + 1.0f));
		float fSlow32 = 2.0f * fSlow31;
		float fSlow33 = 2.0f * fSlow29;
		float fSlow34 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow25 * (fSlow24 + fSlow25) + 1.0f));
		float fSlow35 = fSlow27 * fSlow34;
		float fSlow36 = fConst7 * fSlow23;
		float fSlow37 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow17 * (fSlow16 + fSlow17) + 1.0f));
		float fSlow38 = fSlow19 * fSlow37;
		float fSlow39 = fConst8 * fSlow15;
		float fSlow40 = ((iSlow4) ? fSlow8 : fSlow9);
		float fSlow41 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow2 + 1.0f));
		float fSlow42 = 2.0f * fSlow41;
		float fSlow43 = 2.0f * fSlow0;
		float fSlow44 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow45 = 2.0f * fSlow44;
		float fSlow46 = float(fHslider4);
		float fSlow47 = std::pow(1e+01f, 0.05f * float(fHslider5)) / (fSlow46 + 1.0f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = fTemp0 - (fSlow30 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fSlow32 * fTemp1;
			float fTemp2 = fRec15[1] + fSlow31 * fTemp1;
			fRec16[0] = fRec16[1] + fSlow33 * fTemp2;
			float fRec17 = fTemp2;
			float fRec18 = fRec16[1] + fSlow29 * fTemp2;
			float fTemp3 = fTemp0 - (fRec18 + 1.4142135f * fRec17 + fSlow28 * (fSlow28 * (fSlow27 * fRec12[1] + fRec13[1]) + fSlow24 * fRec12[1]));
			float fTemp4 = fRec12[1] + fSlow35 * fTemp3;
			fRec12[0] = 2.0f * fTemp4 - fRec12[1];
			float fTemp5 = fRec13[1] + fSlow27 * fTemp4;
			fRec13[0] = 2.0f * fTemp5 - fRec13[1];
			float fRec14 = fSlow34 * fTemp3 + fSlow28 * (fSlow28 * fTemp5 + fSlow36 * fTemp4);
			float fTemp6 = fRec14 - fSlow20 * (fSlow20 * (fSlow19 * fRec9[1] + fRec10[1]) + fSlow16 * fRec9[1]);
			float fTemp7 = fRec9[1] + fSlow38 * fTemp6;
			fRec9[0] = 2.0f * fTemp7 - fRec9[1];
			float fTemp8 = fRec10[1] + fSlow19 * fTemp7;
			fRec10[0] = 2.0f * fTemp8 - fRec10[1];
			float fRec11 = fSlow37 * fTemp6 + fSlow20 * (fSlow20 * fTemp8 + fSlow39 * fTemp7);
			float fTemp9 = fRec11 - (fSlow10 * fRec6[1] + (fSlow11 * fSlow13 * fRec6[1] + fRec7[1]) / fSlow13) / fSlow13;
			float fTemp10 = fRec6[1] + fSlow11 * fSlow13 * fTemp9 * fSlow12;
			fRec6[0] = 2.0f * fTemp10 - fRec6[1];
			float fTemp11 = fRec7[1] + fSlow11 * fSlow13 * fTemp10;
			fRec7[0] = 2.0f * fTemp11 - fRec7[1];
			float fRec8 = fTemp9 * fSlow12 + (fTemp10 * fSlow40 + fTemp11 / fSlow13) / fSlow13;
			float fTemp12 = fRec8 - (fSlow2 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow42 * fTemp12;
			float fTemp13 = fRec3[1] + fSlow41 * fTemp12;
			fRec4[0] = fRec4[1] + fSlow43 * fTemp13;
			float fRec5 = fRec4[1] + fSlow0 * fTemp13;
			float fTemp14 = fRec5 - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow45 * fTemp14;
			float fTemp15 = fRec0[1] + fSlow44 * fTemp14;
			fRec1[0] = fRec1[1] + fSlow43 * fTemp15;
			fRec2[IOTA0 & 63] = fRec1[1] + fSlow0 * fTemp15;
			float fTemp16 = fSlow47 * (fRec2[IOTA0 & 63] + fSlow46 * (fConst15 * fRec2[(IOTA0 - iConst14) & 63] + fConst13 * fRec2[(IOTA0 - iConst11) & 63]));
			output0[i0] = FAUSTFLOAT(fTemp16);
			output1[i0] = FAUSTFLOAT(fTemp16);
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
dsp* makeFw_cabsim()    { return new Fw_cabsim(); }

static float Ft_grain_faustpower2_f(float value) {
	return value * value;
}
class Ft_grain : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec0[2];
	int iRec1[2];
	float fVec1[2];
	int IOTA0;
	float fVec2[131072];
	int iRec3[2];
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	float fVec3[2];
	float fRec9[2];
	float fVec4[2];
	float fRec10[2];
	FAUSTFLOAT fHslider2;
	float fVec5[2];
	float fRec11[2];
	float fVec6[2];
	float fRec12[2];
	float fVec7[2];
	float fRec13[2];
 public:
	Ft_grain() {}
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
		fHslider0 = FAUSTFLOAT(0.12f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(0.7f);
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
		IOTA0 = 0;
		for (int l4 = 0; l4 < 131072; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec3[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec9[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec10[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec11[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fVec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec12[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fVec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec13[l16] = 0.0f;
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
	virtual Ft_grain* clone() {
		return new Ft_grain();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0012f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Piece", &fHslider0, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.00048f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Reach", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00195f));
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
		float fSlow6 = 0.5f * float(fHslider1);
		float fSlow7 = 0.5f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow5 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec0[0] >> 6);
			float fTemp3 = fTemp2 + (0.6666667f - std::floor(fTemp2 + 0.6666667f));
			fVec1[0] = fTemp3;
			float fTemp4 = float(input1[i0]);
			float fTemp5 = float(input0[i0]);
			float fTemp6 = fTemp5 + fTemp4;
			fVec2[IOTA0 & 131071] = fTemp6;
			int iTemp7 = 1103515245 * (iRec3[1] + 12345);
			int iTemp8 = 1103515245 * (iTemp7 + 12345);
			int iTemp9 = 1103515245 * (iTemp8 + 12345);
			int iTemp10 = 1103515245 * (iTemp9 + 12345);
			int iTemp11 = 1103515245 * (iTemp10 + 12345);
			iRec3[0] = 1103515245 * (iTemp11 + 12345);
			int iRec4 = iTemp11;
			int iRec5 = iTemp10;
			int iRec6 = iTemp9;
			int iRec7 = iTemp8;
			int iRec8 = iTemp7;
			fRec2[0] = ((fTemp3 < fVec1[1]) ? 4.656613e-10f * float(iRec5) : fRec2[1]);
			float fTemp12 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (fRec2[0] + 1.0f) + fSlow0 * fTemp3 + 0.03f), 1.31e+05f));
			int iTemp13 = int(std::min<float>(131073.0f, fTemp12));
			float fTemp14 = std::floor(fTemp12);
			float fTemp15 = fTemp2 + (0.33333334f - std::floor(fTemp2 + 0.33333334f));
			fVec3[0] = fTemp15;
			fRec9[0] = ((fTemp15 < fVec3[1]) ? 4.656613e-10f * float(iRec4) : fRec9[1]);
			float fTemp16 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (fRec9[0] + 1.0f) + fSlow0 * fTemp15 + 0.03f), 1.31e+05f));
			int iTemp17 = int(std::min<float>(131073.0f, fTemp16));
			float fTemp18 = std::floor(fTemp16);
			float fTemp19 = fTemp2 - std::floor(fTemp2);
			fVec4[0] = fTemp19;
			fRec10[0] = ((fTemp19 < fVec4[1]) ? 4.656613e-10f * float(iRec3[0]) : fRec10[1]);
			float fTemp20 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (fRec10[0] + 1.0f) + fSlow0 * fTemp19 + 0.03f), 1.31e+05f));
			int iTemp21 = int(std::min<float>(131073.0f, fTemp20));
			float fTemp22 = std::floor(fTemp20);
			output0[i0] = FAUSTFLOAT(fTemp5 + fSlow7 * ((fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp21))) & 131071] * (fTemp22 + (1.0f - fTemp20)) + (fTemp20 - fTemp22) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp21 + 1))) & 131071]) * Ft_grain_faustpower2_f(std::sin(3.1415927f * fTemp19)) + (fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp17))) & 131071] * (fTemp18 + (1.0f - fTemp16)) + (fTemp16 - fTemp18) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp17 + 1))) & 131071]) * Ft_grain_faustpower2_f(std::sin(3.1415927f * fTemp15)) + (fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp13))) & 131071] * (fTemp14 + (1.0f - fTemp12)) + (fTemp12 - fTemp14) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp13 + 1))) & 131071]) * Ft_grain_faustpower2_f(std::sin(3.1415927f * fTemp3))));
			float fTemp23 = fTemp2 + (0.8333333f - std::floor(fTemp2 + 0.8333333f));
			fVec5[0] = fTemp23;
			fRec11[0] = ((fTemp23 < fVec5[1]) ? 4.656613e-10f * float(iRec8) : fRec11[1]);
			float fTemp24 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (fRec11[0] + 1.0f) + fSlow0 * fTemp23 + 0.03f), 1.31e+05f));
			int iTemp25 = int(std::min<float>(131073.0f, fTemp24));
			float fTemp26 = std::floor(fTemp24);
			float fTemp27 = fTemp2 + (0.5f - std::floor(fTemp2 + 0.5f));
			fVec6[0] = fTemp27;
			fRec12[0] = ((fTemp27 < fVec6[1]) ? 4.656613e-10f * float(iRec7) : fRec12[1]);
			float fTemp28 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (fRec12[0] + 1.0f) + fSlow0 * fTemp27 + 0.03f), 1.31e+05f));
			int iTemp29 = int(std::min<float>(131073.0f, fTemp28));
			float fTemp30 = std::floor(fTemp28);
			float fTemp31 = fTemp2 + (0.16666667f - std::floor(fTemp2 + 0.16666667f));
			fVec7[0] = fTemp31;
			fRec13[0] = ((fTemp31 < fVec7[1]) ? 4.656613e-10f * float(iRec6) : fRec13[1]);
			float fTemp32 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (fRec13[0] + 1.0f) + fSlow0 * fTemp31 + 0.03f), 1.31e+05f));
			int iTemp33 = int(std::min<float>(131073.0f, fTemp32));
			float fTemp34 = std::floor(fTemp32);
			output1[i0] = FAUSTFLOAT(fTemp4 + fSlow7 * ((fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp33))) & 131071] * (fTemp34 + (1.0f - fTemp32)) + (fTemp32 - fTemp34) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp33 + 1))) & 131071]) * Ft_grain_faustpower2_f(std::sin(3.1415927f * fTemp31)) + (fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp29))) & 131071] * (fTemp30 + (1.0f - fTemp28)) + (fTemp28 - fTemp30) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp29 + 1))) & 131071]) * Ft_grain_faustpower2_f(std::sin(3.1415927f * fTemp27)) + (fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp25))) & 131071] * (fTemp26 + (1.0f - fTemp24)) + (fTemp24 - fTemp26) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp25 + 1))) & 131071]) * Ft_grain_faustpower2_f(std::sin(3.1415927f * fTemp23))));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			fVec1[1] = fVec1[0];
			IOTA0 = IOTA0 + 1;
			iRec3[1] = iRec3[0];
			fRec2[1] = fRec2[0];
			fVec3[1] = fVec3[0];
			fRec9[1] = fRec9[0];
			fVec4[1] = fVec4[0];
			fRec10[1] = fRec10[0];
			fVec5[1] = fVec5[0];
			fRec11[1] = fRec11[0];
			fVec6[1] = fVec6[0];
			fRec12[1] = fRec12[0];
			fVec7[1] = fVec7[0];
			fRec13[1] = fRec13[0];
		}
	}
};
dsp* makeFt_grain()    { return new Ft_grain(); }

class Ft_verbecho : public dsp {
 private:
	int IOTA0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst2;
	float fConst3;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	float fRec0[131072];
	FAUSTFLOAT fHslider2;
	float fRec16[2];
	float fRec15[131072];
	float fVec0[512];
	int iConst6;
	float fConst8;
	int iConst9;
	float fConst10;
	float fRec13[2];
	float fVec1[8192];
	int iConst13;
	float fConst15;
	int iConst16;
	float fConst17;
	float fConst19;
	float fConst20;
	float fRec11[2];
	FAUSTFLOAT fHslider3;
	float fVec2[1024];
	int iConst23;
	float fConst25;
	int iConst26;
	float fConst27;
	float fRec20[2];
	float fVec3[16384];
	int iConst30;
	float fConst32;
	int iConst33;
	float fConst34;
	float fRec18[2];
	float fVec4[1024];
	int iConst37;
	float fConst39;
	int iConst40;
	float fConst41;
	float fRec24[2];
	float fVec5[16384];
	int iConst44;
	float fConst46;
	int iConst47;
	float fConst48;
	float fRec22[2];
	float fVec6[256];
	int iConst51;
	float fConst53;
	int iConst54;
	float fConst55;
	float fRec28[2];
	float fVec7[8192];
	int iConst58;
	float fConst60;
	int iConst61;
	float fConst62;
	float fRec26[2];
	float fVec8[2048];
	int iConst65;
	float fConst67;
	int iConst68;
	float fConst69;
	float fRec32[2];
	float fVec9[32768];
	int iConst72;
	float fConst74;
	int iConst75;
	float fConst76;
	float fRec30[2];
	float fVec10[2048];
	int iConst79;
	float fConst81;
	int iConst82;
	float fConst83;
	float fRec36[2];
	float fVec11[16384];
	int iConst86;
	float fConst88;
	int iConst89;
	float fConst90;
	float fRec34[2];
	float fVec12[1024];
	int iConst93;
	float fConst95;
	int iConst96;
	float fConst97;
	float fRec40[2];
	float fVec13[16384];
	int iConst100;
	float fConst102;
	int iConst103;
	float fConst104;
	float fRec38[2];
	float fVec14[2048];
	int iConst107;
	float fConst109;
	int iConst110;
	float fConst111;
	float fRec44[2];
	float fVec15[32768];
	int iConst114;
	float fConst116;
	int iConst117;
	float fConst118;
	float fRec42[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	FAUSTFLOAT fHslider4;
 public:
	Ft_verbecho() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(13194.689f / fConst0, 1.5676547f)));
		fConst2 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst2;
		float fConst4 = std::max<float>(0.0f, 0.001875f * fConst0 + -1.0f);
		int iConst5 = int(std::min<float>(4097.0f, fConst4));
		iConst6 = std::min<int>(4097, std::max<int>(0, iConst5 + 1));
		float fConst7 = std::floor(fConst4);
		fConst8 = fConst4 - fConst7;
		iConst9 = std::min<int>(4097, std::max<int>(0, iConst5));
		fConst10 = fConst7 + (1.0f - fConst4);
		float fConst11 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.040970363f * fConst0));
		int iConst12 = int(std::min<float>(65537.0f, fConst11));
		iConst13 = std::min<int>(65537, std::max<int>(0, iConst12 + 1));
		float fConst14 = std::floor(fConst11);
		fConst15 = fConst11 - fConst14;
		iConst16 = std::min<int>(65537, std::max<int>(0, iConst12));
		fConst17 = fConst14 + (1.0f - fConst11);
		float fConst18 = std::tan(std::max<float>(0.0f, std::min<float>(12566.371f / fConst0, 1.5676547f)));
		fConst19 = fConst18 * std::min<float>(3.4028235e+38f, 1.0f / (fConst18 + 1.0f));
		fConst20 = 2.0f * fConst19;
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
		fHslider0 = FAUSTFLOAT(0.45f);
		fHslider1 = FAUSTFLOAT(0.55f);
		fHslider2 = FAUSTFLOAT(0.4f);
		fHslider3 = FAUSTFLOAT(4.0f);
		fHslider4 = FAUSTFLOAT(0.45f);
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
			fRec16[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fRec15[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 512; l4 = l4 + 1) {
			fVec0[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec13[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 8192; l6 = l6 + 1) {
			fVec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec11[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 1024; l8 = l8 + 1) {
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec20[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 16384; l10 = l10 + 1) {
			fVec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec18[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 1024; l12 = l12 + 1) {
			fVec4[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec24[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 16384; l14 = l14 + 1) {
			fVec5[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec22[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 256; l16 = l16 + 1) {
			fVec6[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec28[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 8192; l18 = l18 + 1) {
			fVec7[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec26[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2048; l20 = l20 + 1) {
			fVec8[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec32[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 32768; l22 = l22 + 1) {
			fVec9[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec30[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2048; l24 = l24 + 1) {
			fVec10[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec36[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 16384; l26 = l26 + 1) {
			fVec11[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec34[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 1024; l28 = l28 + 1) {
			fVec12[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec40[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 16384; l30 = l30 + 1) {
			fVec13[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec38[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2048; l32 = l32 + 1) {
			fVec14[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec44[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 32768; l34 = l34 + 1) {
			fVec15[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec42[l35] = 0.0f;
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
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec10[l43] = 0.0f;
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
	virtual Ft_verbecho* clone() {
		return new Ft_verbecho();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider0, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.4f), FAUSTFLOAT(0.00135f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider1, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Echo", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Hall", &fHslider3, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0115f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Reverb", &fHslider4, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0012f));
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
		float fSlow11 = float(fHslider3);
		float fSlow12 = std::pow(0.001f, 0.040970363f / fSlow11);
		float fSlow13 = std::pow(0.001f, 0.047395986f / fSlow11);
		float fSlow14 = std::pow(0.001f, 0.06533649f / fSlow11);
		float fSlow15 = std::pow(0.001f, 0.03438f / fSlow11);
		float fSlow16 = std::pow(0.001f, 0.090063505f / fSlow11);
		float fSlow17 = std::pow(0.001f, 0.07557988f / fSlow11);
		float fSlow18 = std::pow(0.001f, 0.05647418f / fSlow11);
		float fSlow19 = std::pow(0.001f, 0.10419183f / fSlow11);
		float fSlow20 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow8 * fRec0[(IOTA0 - iSlow7) & 131071] + fSlow5 * fRec0[(IOTA0 - iSlow3) & 131071] - fRec1[1];
			fRec1[0] = fRec1[1] + fConst3 * fTemp0;
			float fRec2 = fRec1[1] + fConst2 * fTemp0;
			float fTemp1 = float(input0[i0]);
			fRec0[IOTA0 & 131071] = fTemp1 + fSlow9 * fRec2;
			float fTemp2 = fSlow8 * fRec0[(IOTA0 - iSlow6) & 131071] + fSlow5 * fRec0[(IOTA0 - iSlow2) & 131071];
			float fTemp3 = fSlow8 * fRec15[(IOTA0 - iSlow7) & 131071] + fSlow5 * fRec15[(IOTA0 - iSlow3) & 131071] - fRec16[1];
			fRec16[0] = fRec16[1] + fConst3 * fTemp3;
			float fRec17 = fRec16[1] + fConst2 * fTemp3;
			float fTemp4 = float(input1[i0]);
			fRec15[IOTA0 & 131071] = fTemp4 + fSlow9 * fRec17;
			float fTemp5 = fSlow8 * fRec15[(IOTA0 - iSlow6) & 131071] + fSlow5 * fRec15[(IOTA0 - iSlow2) & 131071];
			float fTemp6 = fTemp5 - 0.6f * fRec13[1];
			fVec0[IOTA0 & 511] = fTemp6;
			fRec13[0] = fConst10 * fVec0[(IOTA0 - iConst9) & 511] + fConst8 * fVec0[(IOTA0 - iConst6) & 511];
			float fRec14 = 0.6f * fTemp6;
			float fTemp7 = fRec13[1] + fRec14 + fRec4[1];
			fVec1[IOTA0 & 8191] = fTemp7;
			float fTemp8 = fConst17 * fVec1[(IOTA0 - iConst16) & 8191] + fConst15 * fVec1[(IOTA0 - iConst13) & 8191] - fRec11[1];
			fRec11[0] = fRec11[1] + fConst20 * fTemp8;
			float fRec12 = fRec11[1] + fConst19 * fTemp8;
			float fTemp9 = fSlow12 * fRec12;
			float fTemp10 = fTemp2 - 0.6f * fRec20[1];
			fVec2[IOTA0 & 1023] = fTemp10;
			fRec20[0] = fConst27 * fVec2[(IOTA0 - iConst26) & 1023] + fConst25 * fVec2[(IOTA0 - iConst23) & 1023];
			float fRec21 = 0.6f * fTemp10;
			float fTemp11 = fRec20[1] + fRec21 + fRec5[1];
			fVec3[IOTA0 & 16383] = fTemp11;
			float fTemp12 = fConst34 * fVec3[(IOTA0 - iConst33) & 16383] + fConst32 * fVec3[(IOTA0 - iConst30) & 16383] - fRec18[1];
			fRec18[0] = fRec18[1] + fConst20 * fTemp12;
			float fRec19 = fRec18[1] + fConst19 * fTemp12;
			float fTemp13 = fSlow13 * fRec19;
			float fTemp14 = fTemp2 - 0.6f * fRec24[1];
			fVec4[IOTA0 & 1023] = fTemp14;
			fRec24[0] = fConst41 * fVec4[(IOTA0 - iConst40) & 1023] + fConst39 * fVec4[(IOTA0 - iConst37) & 1023];
			float fRec25 = 0.6f * fTemp14;
			float fTemp15 = fRec24[1] + fRec25 + fRec7[1];
			fVec5[IOTA0 & 16383] = fTemp15;
			float fTemp16 = fConst48 * fVec5[(IOTA0 - iConst47) & 16383] + fConst46 * fVec5[(IOTA0 - iConst44) & 16383] - fRec22[1];
			fRec22[0] = fRec22[1] + fConst20 * fTemp16;
			float fRec23 = fRec22[1] + fConst19 * fTemp16;
			float fTemp17 = fSlow14 * fRec23;
			float fTemp18 = fTemp2 - 0.6f * fRec28[1];
			fVec6[IOTA0 & 255] = fTemp18;
			fRec28[0] = fConst55 * fVec6[(IOTA0 - iConst54) & 255] + fConst53 * fVec6[(IOTA0 - iConst51) & 255];
			float fRec29 = 0.6f * fTemp18;
			float fTemp19 = fRec28[1] + fRec29 + fRec3[1];
			fVec7[IOTA0 & 8191] = fTemp19;
			float fTemp20 = fConst62 * fVec7[(IOTA0 - iConst61) & 8191] + fConst60 * fVec7[(IOTA0 - iConst58) & 8191] - fRec26[1];
			fRec26[0] = fRec26[1] + fConst20 * fTemp20;
			float fRec27 = fRec26[1] + fConst19 * fTemp20;
			float fTemp21 = fSlow15 * fRec27;
			float fTemp22 = fTemp21 + fTemp17;
			float fTemp23 = fTemp2 - 0.6f * fRec32[1];
			fVec8[IOTA0 & 2047] = fTemp23;
			fRec32[0] = fConst69 * fVec8[(IOTA0 - iConst68) & 2047] + fConst67 * fVec8[(IOTA0 - iConst65) & 2047];
			float fRec33 = 0.6f * fTemp23;
			float fTemp24 = fRec32[1] + fRec33 + fRec9[1];
			fVec9[IOTA0 & 32767] = fTemp24;
			float fTemp25 = fConst76 * fVec9[(IOTA0 - iConst75) & 32767] + fConst74 * fVec9[(IOTA0 - iConst72) & 32767] - fRec30[1];
			fRec30[0] = fRec30[1] + fConst20 * fTemp25;
			float fRec31 = fRec30[1] + fConst19 * fTemp25;
			float fTemp26 = fSlow16 * fRec31;
			float fTemp27 = fTemp26 + fTemp22 + fTemp13;
			float fTemp28 = fTemp5 - 0.6f * fRec36[1];
			fVec10[IOTA0 & 2047] = fTemp28;
			fRec36[0] = fConst83 * fVec10[(IOTA0 - iConst82) & 2047] + fConst81 * fVec10[(IOTA0 - iConst79) & 2047];
			float fRec37 = 0.6f * fTemp28;
			float fTemp29 = fRec36[1] + fRec37 + fRec8[1];
			fVec11[IOTA0 & 16383] = fTemp29;
			float fTemp30 = fConst90 * fVec11[(IOTA0 - iConst89) & 16383] + fConst88 * fVec11[(IOTA0 - iConst86) & 16383] - fRec34[1];
			fRec34[0] = fRec34[1] + fConst20 * fTemp30;
			float fRec35 = fRec34[1] + fConst19 * fTemp30;
			float fTemp31 = fSlow17 * fRec35;
			float fTemp32 = fTemp5 - 0.6f * fRec40[1];
			fVec12[IOTA0 & 1023] = fTemp32;
			fRec40[0] = fConst97 * fVec12[(IOTA0 - iConst96) & 1023] + fConst95 * fVec12[(IOTA0 - iConst93) & 1023];
			float fRec41 = 0.6f * fTemp32;
			float fTemp33 = fRec40[1] + fRec41 + fRec6[1];
			fVec13[IOTA0 & 16383] = fTemp33;
			float fTemp34 = fConst104 * fVec13[(IOTA0 - iConst103) & 16383] + fConst102 * fVec13[(IOTA0 - iConst100) & 16383] - fRec38[1];
			fRec38[0] = fRec38[1] + fConst20 * fTemp34;
			float fRec39 = fRec38[1] + fConst19 * fTemp34;
			float fTemp35 = fSlow18 * fRec39;
			float fTemp36 = fTemp5 - 0.6f * fRec44[1];
			fVec14[IOTA0 & 2047] = fTemp36;
			fRec44[0] = fConst111 * fVec14[(IOTA0 - iConst110) & 2047] + fConst109 * fVec14[(IOTA0 - iConst107) & 2047];
			float fRec45 = 0.6f * fTemp36;
			float fTemp37 = fRec44[1] + fRec45 + fRec10[1];
			fVec15[IOTA0 & 32767] = fTemp37;
			float fTemp38 = fConst118 * fVec15[(IOTA0 - iConst117) & 32767] + fConst116 * fVec15[(IOTA0 - iConst114) & 32767] - fRec42[1];
			fRec42[0] = fRec42[1] + fConst20 * fTemp38;
			float fRec43 = fRec42[1] + fConst19 * fTemp38;
			float fTemp39 = fSlow19 * fRec43;
			fRec3[0] = 0.35355338f * (fTemp39 + fTemp35 + fTemp31 + fTemp27 + fTemp9);
			fRec4[0] = 0.35355338f * (fTemp27 - (fTemp39 + fTemp9 + fTemp31 + fTemp35));
			float fTemp40 = fTemp13 + fTemp26;
			fRec5[0] = 0.35355338f * (fTemp31 + fTemp22 + fTemp9 - (fTemp39 + fTemp40 + fTemp35));
			fRec6[0] = 0.35355338f * (fTemp39 + fTemp22 + fTemp35 - (fTemp31 + fTemp40 + fTemp9));
			float fTemp41 = fTemp17 + fTemp26;
			float fTemp42 = fTemp21 + fTemp13;
			fRec7[0] = 0.35355338f * (fTemp35 + fTemp9 + fTemp42 - (fTemp39 + fTemp31 + fTemp41));
			fRec8[0] = 0.35355338f * (fTemp39 + fTemp31 + fTemp42 - (fTemp35 + fTemp9 + fTemp41));
			float fTemp43 = fTemp17 + fTemp13;
			float fTemp44 = fTemp21 + fTemp26;
			fRec9[0] = 0.35355338f * (fTemp39 + fTemp9 + fTemp44 - (fTemp35 + fTemp31 + fTemp43));
			fRec10[0] = 0.35355338f * (fTemp35 + fTemp31 + fTemp44 - (fTemp39 + fTemp9 + fTemp43));
			output0[i0] = FAUSTFLOAT(fSlow20 * (fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0]) + fTemp1 + fSlow10 * fTemp2);
			output1[i0] = FAUSTFLOAT(fSlow20 * (fRec4[0] + fRec6[0] + fRec8[0] + fRec10[0]) + fTemp4 + fSlow10 * fTemp5);
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
			fRec16[1] = fRec16[0];
			fRec13[1] = fRec13[0];
			fRec11[1] = fRec11[0];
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
			fRec44[1] = fRec44[0];
			fRec42[1] = fRec42[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
		}
	}
};
dsp* makeFt_verbecho()    { return new Ft_verbecho(); }

class Fo_chordal : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	float fConst2;
	int IOTA0;
	float fVec0[131072];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fRec1[2];
	FAUSTFLOAT fHslider3;
 public:
	Fo_chordal() {}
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
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(7.0f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(4.0f);
		fHslider3 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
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
	virtual Fo_chordal* clone() {
		return new Fo_chordal();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Third", &fHslider2, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(11.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Third level", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Fifth", &fHslider0, FAUSTFLOAT(7.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Fifth level", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(2.0f, 0.083333336f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = std::pow(2.0f, 0.083333336f * float(fHslider2));
		float fSlow3 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = std::fmod(fConst1 + (fRec0[1] + 1.0f - fSlow0), fConst1);
			float fTemp0 = std::min<float>(fConst2 * fRec0[0], 1.0f);
			float fTemp1 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 131071] = fTemp1;
			float fTemp2 = std::max<float>(0.0f, fConst1 + fRec0[0]);
			int iTemp3 = int(std::min<float>(65537.0f, fTemp2));
			float fTemp4 = std::floor(fTemp2);
			float fTemp5 = std::max<float>(0.0f, fRec0[0]);
			int iTemp6 = int(std::min<float>(65537.0f, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			fRec1[0] = std::fmod(fConst1 + (fRec1[1] + 1.0f - fSlow2), fConst1);
			float fTemp8 = std::min<float>(fConst2 * fRec1[0], 1.0f);
			float fTemp9 = std::max<float>(0.0f, fConst1 + fRec1[0]);
			int iTemp10 = int(std::min<float>(65537.0f, fTemp9));
			float fTemp11 = std::floor(fTemp9);
			float fTemp12 = std::max<float>(0.0f, fRec1[0]);
			int iTemp13 = int(std::min<float>(65537.0f, fTemp12));
			float fTemp14 = std::floor(fTemp12);
			float fTemp15 = 0.35f * (fTemp1 + fSlow3 * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp13))) & 131071] * (fTemp14 + (1.0f - fTemp12)) + (fTemp12 - fTemp14) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp13 + 1))) & 131071]) * fTemp8 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp10))) & 131071] * (fTemp11 + (1.0f - fTemp9)) + (fTemp9 - fTemp11) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp10 + 1))) & 131071]) * (1.0f - fTemp8)) + fSlow1 * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6))) & 131071] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6 + 1))) & 131071]) * fTemp0 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3))) & 131071] * (fTemp4 + (1.0f - fTemp2)) + (fTemp2 - fTemp4) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3 + 1))) & 131071]) * (1.0f - fTemp0)));
			output0[i0] = FAUSTFLOAT(fTemp15);
			output1[i0] = FAUSTFLOAT(fTemp15);
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFo_chordal()    { return new Fo_chordal(); }

class Fo_detune : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	float fConst2;
	int IOTA0;
	float fVec0[131072];
	float fRec1[2];
 public:
	Fo_detune() {}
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
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(12.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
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
	virtual Fo_detune* clone() {
		return new Fo_detune();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Cents", &fHslider0, FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.05f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 0.00083333335f * float(fHslider0);
		float fSlow1 = std::pow(2.0f, fSlow0);
		float fSlow2 = std::pow(2.0f, -fSlow0);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = std::fmod(fConst1 + (fRec0[1] + 1.0f - fSlow1), fConst1);
			float fTemp0 = std::min<float>(fConst2 * fRec0[0], 1.0f);
			float fTemp1 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 131071] = fTemp1;
			float fTemp2 = std::max<float>(0.0f, fRec0[0]);
			int iTemp3 = int(std::min<float>(65537.0f, fTemp2));
			float fTemp4 = std::floor(fTemp2);
			float fTemp5 = std::max<float>(0.0f, fConst1 + fRec0[0]);
			int iTemp6 = int(std::min<float>(65537.0f, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			output0[i0] = FAUSTFLOAT(0.35f * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6))) & 131071] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6 + 1))) & 131071]) * (1.0f - fTemp0) + fTemp1 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3))) & 131071] * (fTemp4 + (1.0f - fTemp2)) + (fTemp2 - fTemp4) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3 + 1))) & 131071]) * fTemp0));
			fRec1[0] = std::fmod(fConst1 + (fRec1[1] + 1.0f - fSlow2), fConst1);
			float fTemp8 = std::min<float>(fConst2 * fRec1[0], 1.0f);
			float fTemp9 = std::max<float>(0.0f, fRec1[0]);
			int iTemp10 = int(std::min<float>(65537.0f, fTemp9));
			float fTemp11 = std::floor(fTemp9);
			float fTemp12 = std::max<float>(0.0f, fConst1 + fRec1[0]);
			int iTemp13 = int(std::min<float>(65537.0f, fTemp12));
			float fTemp14 = std::floor(fTemp12);
			output1[i0] = FAUSTFLOAT(0.35f * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp13))) & 131071] * (fTemp14 + (1.0f - fTemp12)) + (fTemp12 - fTemp14) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp13 + 1))) & 131071]) * (1.0f - fTemp8) + fTemp1 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp10))) & 131071] * (fTemp11 + (1.0f - fTemp9)) + (fTemp9 - fTemp11) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp10 + 1))) & 131071]) * fTemp8));
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFo_detune()    { return new Fo_detune(); }

class Fy_upright : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec1[2];
	float fConst1;
	float fConst2;
	float fConst3;
	int IOTA0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fVec1[2];
	FAUSTFLOAT fHslider5;
	int iRec7[2];
	float fRec6[4];
	float fConst4;
	float fRec8[2];
	float fRec5[16384];
	float fVec2[2];
	float fRec9[16384];
	float fVec3[2];
	float fRec10[16384];
	float fConst5;
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider6;
 public:
	Fy_upright() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(439.82297f / fConst0, 1.5676547f)));
		fConst3 = -0.33333334f - fConst2;
		fConst4 = 1.0f / fConst0;
		fConst5 = fConst2 * std::min<float>(3.4028235e+38f, 1.0f / (fConst2 * (fConst2 + 0.33333334f) + 1.0f));
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.12f);
		fHslider1 = FAUSTFLOAT(0.0022f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.8f);
		fHslider4 = FAUSTFLOAT(0.55f);
		fHslider5 = FAUSTFLOAT(3.0f);
		fHslider6 = FAUSTFLOAT(0.6f);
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
			iRec7[l4] = 0;
		}
		for (int l5 = 0; l5 < 4; l5 = l5 + 1) {
			fRec6[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec8[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 16384; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 16384; l9 = l9 + 1) {
			fRec9[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 16384; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec2[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec3[l13] = 0.0f;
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
	virtual Fy_upright* clone() {
		return new Fy_upright();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Neglect", &fHslider1, FAUSTFLOAT(0.0022f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.01f), FAUSTFLOAT(1e-05f));
		ui_interface->declare(&fHslider5, "2", "");
		ui_interface->declare(&fHslider5, "scale", "log");
		ui_interface->declare(&fHslider5, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider5, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0097f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Bright", &fHslider4, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider6, "4", "");
		ui_interface->addHorizontalSlider("Board", &fHslider6, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Damper", &fHslider0, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00148f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow5 = fSlow4 + 1.0f;
		float fSlow6 = float(fHslider2);
		float fSlow7 = float(fHslider3);
		float fSlow8 = float(fHslider4) * (0.4f * fSlow7 + 0.6f);
		float fSlow9 = std::max<float>(3.0f, fSlow8 + fConst0 / (fSlow6 * fSlow5) + -3.5f);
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
		float fSlow32 = fSlow6 * float(fHslider5);
		float fSlow33 = 0.5f * std::pow(0.001f, 1.0f / (fSlow32 * fSlow5));
		float fSlow34 = 0.002f * (1.0f - fSlow7) + 0.0016f;
		int iSlow35 = std::fabs(fSlow34) < 1.1920929e-07f;
		float fSlow36 = ((iSlow35) ? 0.0f : std::exp(-(fConst4 / ((iSlow35) ? 1.0f : fSlow34))));
		float fSlow37 = std::max<float>(3.0f, fSlow8 + fConst0 / fSlow6 + -3.5f);
		float fSlow38 = fSlow37 + -1.499995f;
		int iSlow39 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow38)));
		int iSlow40 = std::min<int>(8196, std::max<int>(0, iSlow39 + 4)) + 1;
		float fSlow41 = std::floor(fSlow38);
		float fSlow42 = fSlow37 + (-3.0f - fSlow41);
		float fSlow43 = fSlow37 + (-2.0f - fSlow41);
		float fSlow44 = fSlow37 + (-1.0f - fSlow41);
		float fSlow45 = fSlow37 - fSlow41;
		float fSlow46 = fSlow45 * fSlow44;
		float fSlow47 = fSlow46 * fSlow43;
		float fSlow48 = 0.041666668f * fSlow47 * fSlow42;
		int iSlow49 = std::min<int>(8196, std::max<int>(0, iSlow39 + 3)) + 1;
		float fSlow50 = 0.16666667f * fSlow47;
		int iSlow51 = std::min<int>(8196, std::max<int>(0, iSlow39 + 2)) + 1;
		float fSlow52 = 0.25f * fSlow46;
		int iSlow53 = std::min<int>(8196, std::max<int>(0, iSlow39 + 1)) + 1;
		float fSlow54 = 0.16666667f * fSlow45;
		int iSlow55 = std::min<int>(8196, std::max<int>(0, iSlow39)) + 1;
		float fSlow56 = 0.041666668f * fSlow44;
		float fSlow57 = fSlow37 + (-4.0f - fSlow41);
		float fSlow58 = 0.5f * std::pow(0.001f, 1.0f / fSlow32);
		float fSlow59 = 1.0f - fSlow4;
		float fSlow60 = std::max<float>(3.0f, fSlow8 + fConst0 / (fSlow6 * fSlow59) + -3.5f);
		float fSlow61 = fSlow60 + -1.499995f;
		int iSlow62 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow61)));
		int iSlow63 = std::min<int>(8196, std::max<int>(0, iSlow62 + 4)) + 1;
		float fSlow64 = std::floor(fSlow61);
		float fSlow65 = fSlow60 + (-3.0f - fSlow64);
		float fSlow66 = fSlow60 + (-2.0f - fSlow64);
		float fSlow67 = fSlow60 + (-1.0f - fSlow64);
		float fSlow68 = fSlow60 - fSlow64;
		float fSlow69 = fSlow68 * fSlow67;
		float fSlow70 = fSlow69 * fSlow66;
		float fSlow71 = 0.041666668f * fSlow70 * fSlow65;
		int iSlow72 = std::min<int>(8196, std::max<int>(0, iSlow62 + 3)) + 1;
		float fSlow73 = 0.16666667f * fSlow70;
		int iSlow74 = std::min<int>(8196, std::max<int>(0, iSlow62 + 2)) + 1;
		float fSlow75 = 0.25f * fSlow69;
		int iSlow76 = std::min<int>(8196, std::max<int>(0, iSlow62 + 1)) + 1;
		float fSlow77 = 0.16666667f * fSlow68;
		int iSlow78 = std::min<int>(8196, std::max<int>(0, iSlow62)) + 1;
		float fSlow79 = 0.041666668f * fSlow67;
		float fSlow80 = fSlow60 + (-4.0f - fSlow64);
		float fSlow81 = 0.5f * std::pow(0.001f, 1.0f / (fSlow32 * fSlow59));
		float fSlow82 = float(fHslider6);
		float fSlow83 = 0.8f * fSlow7;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec0[1] >= fSlow0);
			float fTemp0 = fSlow29 * (fSlow14 * (fSlow15 * (fSlow28 * fRec5[(IOTA0 - iSlow27) & 16383] - fSlow26 * fRec5[(IOTA0 - iSlow25) & 16383]) + fSlow24 * fRec5[(IOTA0 - iSlow23) & 16383]) - fSlow22 * fRec5[(IOTA0 - iSlow21) & 16383]) + fSlow20 * fRec5[(IOTA0 - iSlow12) & 16383];
			fVec1[0] = fTemp0;
			iRec7[0] = 1103515245 * iRec7[1] + 12345;
			fRec6[0] = 0.5221894f * fRec6[3] + 4.656613e-10f * float(iRec7[0]) + 2.494956f * fRec6[1] - 2.0172658f * fRec6[2];
			float fTemp1 = fSlow0 - fVec0[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec8[1]) ? 0.0f : fSlow36);
			fRec8[0] = fTemp2 * (1.0f - fTemp3) + fRec8[1] * fTemp3;
			float fTemp4 = 1.4f * fRec8[0] * (0.049922034f * fRec6[0] + 0.0506127f * fRec6[2] - (0.095993534f * fRec6[1] + 0.004408786f * fRec6[3]));
			fRec5[IOTA0 & 16383] = fTemp4 + fSlow33 * (fSlow31 * fTemp0 + fSlow30 * fVec1[1]);
			float fTemp5 = fSlow57 * (fSlow42 * (fSlow43 * (fSlow56 * fRec9[(IOTA0 - iSlow55) & 16383] - fSlow54 * fRec9[(IOTA0 - iSlow53) & 16383]) + fSlow52 * fRec9[(IOTA0 - iSlow51) & 16383]) - fSlow50 * fRec9[(IOTA0 - iSlow49) & 16383]) + fSlow48 * fRec9[(IOTA0 - iSlow40) & 16383];
			fVec2[0] = fTemp5;
			fRec9[IOTA0 & 16383] = fTemp4 + fSlow58 * (fSlow31 * fTemp5 + fSlow30 * fVec2[1]);
			float fTemp6 = fSlow80 * (fSlow65 * (fSlow66 * (fSlow79 * fRec10[(IOTA0 - iSlow78) & 16383] - fSlow77 * fRec10[(IOTA0 - iSlow76) & 16383]) + fSlow75 * fRec10[(IOTA0 - iSlow74) & 16383]) - fSlow73 * fRec10[(IOTA0 - iSlow72) & 16383]) + fSlow71 * fRec10[(IOTA0 - iSlow63) & 16383];
			fVec3[0] = fTemp6;
			fRec10[IOTA0 & 16383] = fSlow81 * (fSlow31 * fTemp6 + fSlow30 * fVec3[1]) + fTemp4;
			float fTemp7 = fRec10[IOTA0 & 16383] + fRec9[IOTA0 & 16383] + fRec5[IOTA0 & 16383];
			float fTemp8 = fRec2[1] + fConst5 * (fTemp7 + fConst3 * fRec2[1] - fRec3[1]);
			fRec2[0] = 2.0f * fTemp8 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fConst2 * fTemp8) - fRec3[1];
			float fRec4 = fSlow82 * fTemp8;
			output0[i0] = FAUSTFLOAT(fSlow83 * (fTemp7 + fRec4) * std::max<float>(0.0f, std::min<float>(fConst1 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			iRec7[1] = iRec7[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec6[j0] = fRec6[j0 - 1];
			}
			fRec8[1] = fRec8[0];
			fVec2[1] = fVec2[0];
			fVec3[1] = fVec3[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFy_upright()    { return new Fy_upright(); }

class Fy_harmoniumSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFy_harmoniumSIG0() {
		return 0;
	}
	int getNumOutputsFy_harmoniumSIG0() {
		return 1;
	}
	void instanceInitFy_harmoniumSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFy_harmoniumSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fy_harmoniumSIG0* newFy_harmoniumSIG0() { return (Fy_harmoniumSIG0*)new Fy_harmoniumSIG0(); }
static void deleteFy_harmoniumSIG0(Fy_harmoniumSIG0* dsp) { delete dsp; }
static float ftbl0Fy_harmoniumSIG0[65536];
static float Fy_harmonium_faustpower2_f(float value) {
	return value * value;
}
class Fy_harmonium : public dsp {
 private:
	int iVec1[2];
	int fSampleRate;
	int iConst4;
	int iConst5;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fButton0;
	float fVec2[2];
	int iRec3[2];
	float fConst6;
	float fRec4[2];
	float fConst7;
	FAUSTFLOAT fHslider1;
	float fConst8;
	float fConst11;
	float fConst14;
	float fConst15;
	FAUSTFLOAT fHslider2;
	float fConst16;
	int iRec12[2];
	int iRec13[2];
	float fVec3[2];
	float fConst17;
	int IOTA0;
	float fVec4[8192];
	float fConst18;
	int iRec14[2];
	int iRec15[2];
	float fVec5[2];
	float fVec6[8192];
	float fConst19;
	FAUSTFLOAT fHslider3;
	int iRec16[2];
	int iRec17[2];
	float fVec7[2];
	float fVec8[8192];
	float fVec9[2];
	float fConst20;
	float fRec11[2];
	float fConst21;
	float fConst22;
	float fRec8[2];
	float fRec9[2];
	float fConst23;
	float fRec5[2];
	float fRec6[2];
	FAUSTFLOAT fHslider4;
 public:
	Fy_harmonium() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fy_harmoniumSIG0* sig0 = newFy_harmoniumSIG0();
		sig0->instanceInitFy_harmoniumSIG0(sample_rate);
		sig0->fillFy_harmoniumSIG0(65536, ftbl0Fy_harmoniumSIG0);
		deleteFy_harmoniumSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 0.55f / fConst0;
		float fConst2 = 1.0737418e+09f * (fConst1 - std::rint(fConst1));
		float fConst3 = std::floor(fConst2);
		iConst4 = int(16777216.0f * (fConst2 - fConst3));
		iConst5 = int(fConst3);
		fConst6 = 1.0f / std::max<float>(1.0f, 0.14f * fConst0);
		fConst7 = 1.0f / std::max<float>(1.0f, 0.09f * fConst0);
		fConst8 = 3.1415927f / fConst0;
		float fConst9 = std::max<float>(0.001f, std::min<float>(9e+02f, 0.499f * fConst0)) / fConst0;
		float fConst10 = fConst0 * std::sin(6.2831855f * fConst9);
		fConst11 = 4398.2295f / fConst10;
		float fConst12 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst9, 1.5676547f)));
		float fConst13 = std::max<float>(std::fabs(fConst11), 1.0f);
		fConst14 = fConst13 * fConst12;
		fConst15 = 1.0f / fConst13;
		fConst16 = 1.0f / fConst0;
		fConst17 = 0.25f * fConst0;
		fConst18 = 0.85f * fConst0;
		fConst19 = 0.8f * fConst0;
		fConst20 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst21 = std::min<float>(3.4028235e+38f, 1.0f / (fConst12 * (fConst11 + fConst12) + 1.0f));
		fConst22 = fConst14 * fConst21;
		fConst23 = 7821.2812f / fConst10;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.25f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(3e+03f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(0.8f);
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
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec12[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec13[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec3[l10] = 0.0f;
		}
		IOTA0 = 0;
		for (int l11 = 0; l11 < 8192; l11 = l11 + 1) {
			fVec4[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec14[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec15[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fVec5[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 8192; l15 = l15 + 1) {
			fVec6[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec16[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec17[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fVec7[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 8192; l19 = l19 + 1) {
			fVec8[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fVec9[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec11[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec8[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec9[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec5[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec6[l25] = 0.0f;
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
	virtual Fy_harmonium* clone() {
		return new Fy_harmonium();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Low reed", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(3e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(7.3f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Pump", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0008f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = 0.5f * float(fHslider0);
		float fSlow1 = float(fButton0);
		int iSlow2 = fSlow1 == 0.0f;
		float fSlow3 = float(fSlow1 > 0.0f);
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst8 * float(fHslider1), 1.5676547f)));
		float fSlow5 = fSlow4 + 1.4142135f;
		float fSlow6 = float(fHslider2);
		float fSlow7 = std::max<float>(fSlow6, 23.44895f);
		float fSlow8 = std::max<float>(2e+01f, std::fabs(fSlow7));
		float fSlow9 = fConst16 * fSlow8;
		float fSlow10 = 1.0737418e+09f * (fSlow9 - std::rint(fSlow9));
		float fSlow11 = std::floor(fSlow10);
		int iSlow12 = int(16777216.0f * (fSlow10 - fSlow11));
		int iSlow13 = int(fSlow11);
		float fSlow14 = fConst17 / fSlow8;
		float fSlow15 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst18 / fSlow7));
		int iSlow16 = int(fSlow15);
		int iSlow17 = iSlow16 + 1;
		float fSlow18 = std::floor(fSlow15);
		float fSlow19 = fSlow15 - fSlow18;
		float fSlow20 = fSlow18 + (1.0f - fSlow15);
		float fSlow21 = std::max<float>(0.5f * fSlow6, 23.44895f);
		float fSlow22 = std::max<float>(2e+01f, std::fabs(fSlow21));
		float fSlow23 = fConst16 * fSlow22;
		float fSlow24 = 1.0737418e+09f * (fSlow23 - std::rint(fSlow23));
		float fSlow25 = std::floor(fSlow24);
		int iSlow26 = int(16777216.0f * (fSlow24 - fSlow25));
		int iSlow27 = int(fSlow25);
		float fSlow28 = fConst17 / fSlow22;
		float fSlow29 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst19 / fSlow21));
		int iSlow30 = int(fSlow29);
		int iSlow31 = iSlow30 + 1;
		float fSlow32 = std::floor(fSlow29);
		float fSlow33 = fSlow29 - fSlow32;
		float fSlow34 = fSlow32 + (1.0f - fSlow29);
		float fSlow35 = float(fHslider3);
		float fSlow36 = std::max<float>(1.003f * fSlow6, 23.44895f);
		float fSlow37 = std::max<float>(2e+01f, std::fabs(fSlow36));
		float fSlow38 = fConst16 * fSlow37;
		float fSlow39 = 1.0737418e+09f * (fSlow38 - std::rint(fSlow38));
		float fSlow40 = std::floor(fSlow39);
		int iSlow41 = int(16777216.0f * (fSlow39 - fSlow40));
		int iSlow42 = int(fSlow40);
		float fSlow43 = fConst17 / fSlow37;
		float fSlow44 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst19 / fSlow36));
		int iSlow45 = int(fSlow44);
		int iSlow46 = iSlow45 + 1;
		float fSlow47 = std::floor(fSlow44);
		float fSlow48 = fSlow44 - fSlow47;
		float fSlow49 = fSlow47 + (1.0f - fSlow44);
		float fSlow50 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 * fSlow5 + 1.0f));
		float fSlow51 = 2.0f * fSlow50;
		float fSlow52 = 2.0f * fSlow4;
		float fSlow53 = 0.45f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iConst4 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iConst5 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			fVec2[0] = fSlow1;
			iRec3[0] = iSlow2 * (iRec3[1] + 1);
			fRec4[0] = fSlow3 + fRec4[1] * float(fVec2[1] >= fSlow1);
			int iTemp2 = iSlow12 + iRec13[1];
			iRec12[0] = ((iTemp0) ? 0 : (iSlow13 + iRec12[1] + (iTemp2 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp0) ? 0 : iTemp2 & 16777215);
			float fTemp3 = Fy_harmonium_faustpower2_f(1.1920929e-07f * float(iRec12[0] >> 6) + -1.0f);
			fVec3[0] = fTemp3;
			float fTemp4 = float(iVec1[1]);
			float fTemp5 = fSlow14 * fTemp4 * (fTemp3 - fVec3[1]);
			fVec4[IOTA0 & 8191] = fTemp5;
			float fTemp6 = fSlow20 * fVec4[(IOTA0 - iSlow16) & 8191] + fSlow19 * fVec4[(IOTA0 - iSlow17) & 8191];
			int iTemp7 = iSlow26 + iRec15[1];
			iRec14[0] = ((iTemp0) ? 0 : (iSlow27 + iRec14[1] + (iTemp7 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp0) ? 0 : iTemp7 & 16777215);
			float fTemp8 = Fy_harmonium_faustpower2_f(1.1920929e-07f * float(iRec14[0] >> 6) + -1.0f);
			fVec5[0] = fTemp8;
			float fTemp9 = fSlow28 * fTemp4 * (fTemp8 - fVec5[1]);
			fVec6[IOTA0 & 8191] = fTemp9;
			float fTemp10 = fSlow35 * (fTemp9 - (fSlow34 * fVec6[(IOTA0 - iSlow30) & 8191] + fSlow33 * fVec6[(IOTA0 - iSlow31) & 8191]));
			int iTemp11 = iSlow41 + iRec17[1];
			iRec16[0] = ((iTemp0) ? 0 : (iSlow42 + iRec16[1] + (iTemp11 >> 24)) & 1073741823);
			iRec17[0] = ((iTemp0) ? 0 : iTemp11 & 16777215);
			float fTemp12 = Fy_harmonium_faustpower2_f(1.1920929e-07f * float(iRec16[0] >> 6) + -1.0f);
			fVec7[0] = fTemp12;
			float fTemp13 = fSlow43 * fTemp4 * (fTemp12 - fVec7[1]);
			fVec8[IOTA0 & 8191] = fTemp13;
			float fTemp14 = 0.8f * (fTemp13 - (fSlow49 * fVec8[(IOTA0 - iSlow45) & 8191] + fSlow48 * fVec8[(IOTA0 - iSlow46) & 8191]));
			fVec9[0] = fTemp5 + fTemp14 + fTemp10 - fTemp6;
			fRec11[0] = fTemp10 + fTemp14 + fConst20 * fRec11[1] + fTemp5 - (fTemp6 + fVec9[1]);
			float fTemp15 = fRec11[0] - fConst15 * (fConst15 * (fConst14 * fRec8[1] + fRec9[1]) + fConst11 * fRec8[1]);
			float fTemp16 = fRec8[1] + fConst22 * fTemp15;
			fRec8[0] = 2.0f * fTemp16 - fRec8[1];
			float fTemp17 = fRec9[1] + fConst14 * fTemp16;
			fRec9[0] = 2.0f * fTemp17 - fRec9[1];
			float fRec10 = fConst21 * fTemp15 + fConst15 * (fConst15 * fTemp17 + fConst23 * fTemp16);
			float fTemp18 = fRec10 - (fSlow5 * fRec5[1] + fRec6[1]);
			fRec5[0] = fRec5[1] + fSlow51 * fTemp18;
			float fTemp19 = fRec5[1] + fSlow50 * fTemp18;
			fRec6[0] = fRec6[1] + fSlow52 * fTemp19;
			float fRec7 = fRec6[1] + fSlow4 * fTemp19;
			output0[i0] = FAUSTFLOAT(fSlow53 * fRec7 * std::max<float>(0.0f, std::min<float>(fConst7 * fRec4[0], 1.0f) * (1.0f - fConst6 * float(iRec3[0]))) * (1.0f - fSlow0 * (ftbl0Fy_harmoniumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))] + 1.0f)));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fVec2[1] = fVec2[0];
			iRec3[1] = iRec3[0];
			fRec4[1] = fRec4[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			fVec3[1] = fVec3[0];
			IOTA0 = IOTA0 + 1;
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			fVec5[1] = fVec5[0];
			iRec16[1] = iRec16[0];
			iRec17[1] = iRec17[0];
			fVec7[1] = fVec7[0];
			fVec9[1] = fVec9[0];
			fRec11[1] = fRec11[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFy_harmonium()    { return new Fy_harmonium(); }

class Fy_transorganSIG0 {
  private:
	int iVec2[2];
	int iRec2[2];
  public:
	int getNumInputsFy_transorganSIG0() {
		return 0;
	}
	int getNumOutputsFy_transorganSIG0() {
		return 1;
	}
	void instanceInitFy_transorganSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
	}
	void fillFy_transorganSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec2[0] = (iVec2[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fy_transorganSIG0* newFy_transorganSIG0() { return (Fy_transorganSIG0*)new Fy_transorganSIG0(); }
static void deleteFy_transorganSIG0(Fy_transorganSIG0* dsp) { delete dsp; }
static float ftbl0Fy_transorganSIG0[65536];
class Fy_transorgan : public dsp {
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
	int iConst6;
	int iConst7;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst8;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider2;
	float fConst9;
	int iRec11[2];
	int iRec12[2];
	FAUSTFLOAT fHslider3;
	int iRec13[2];
	int iRec14[2];
	FAUSTFLOAT fHslider4;
	float fVec3[2];
	float fConst10;
	float fRec7[2];
	float fConst12;
	float fConst13;
	float fRec5[2];
	FAUSTFLOAT fHslider5;
 public:
	Fy_transorgan() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fy_transorganSIG0* sig0 = newFy_transorganSIG0();
		sig0->instanceInitFy_transorganSIG0(sample_rate);
		sig0->fillFy_transorganSIG0(65536, ftbl0Fy_transorganSIG0);
		deleteFy_transorganSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.02f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.003f * fConst0);
		float fConst3 = 6.8f / fConst0;
		float fConst4 = 1.0737418e+09f * (fConst3 - std::rint(fConst3));
		float fConst5 = std::floor(fConst4);
		iConst6 = int(16777216.0f * (fConst4 - fConst5));
		iConst7 = int(fConst5);
		fConst8 = 1.0f / fConst0;
		fConst9 = 2.0f / fConst0;
		fConst10 = std::pow(0.995f, 4.41e+04f / fConst0);
		float fConst11 = std::tan(std::max<float>(0.0f, std::min<float>(17278.76f / fConst0, 1.5676547f)));
		fConst12 = fConst11 * std::min<float>(3.4028235e+38f, 1.0f / (fConst11 + 1.0f));
		fConst13 = 2.0f * fConst12;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.15f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.25f);
		fHslider3 = FAUSTFLOAT(0.4f);
		fHslider4 = FAUSTFLOAT(0.4f);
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
			iRec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec4[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec8[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec9[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec11[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec12[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec13[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec14[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fVec3[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec5[l16] = 0.0f;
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
	virtual Fy_transorgan* clone() {
		return new Fy_transorgan();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Flute", &fHslider4, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Four foot", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Reed", &fHslider2, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Vibrato", &fHslider0, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0006f));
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
		float fSlow5 = std::fabs(4.0f * fSlow4);
		float fSlow6 = fConst8 * fSlow5;
		float fSlow7 = 1.0737418e+09f * (fSlow6 - std::floor(fSlow6));
		float fSlow8 = std::floor(fSlow7);
		int iSlow9 = int(16777216.0f * (fSlow7 - fSlow8));
		int iSlow10 = int(fSlow8);
		float fSlow11 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow5));
		float fSlow12 = float(fHslider2);
		float fSlow13 = fConst9 * fSlow4;
		float fSlow14 = 1.0737418e+09f * (fSlow13 - std::rint(fSlow13));
		float fSlow15 = std::floor(fSlow14);
		int iSlow16 = int(16777216.0f * (fSlow14 - fSlow15));
		int iSlow17 = int(fSlow15);
		float fSlow18 = float(fHslider3);
		float fSlow19 = fConst8 * fSlow4;
		float fSlow20 = 1.0737418e+09f * (fSlow19 - std::rint(fSlow19));
		float fSlow21 = std::floor(fSlow20);
		int iSlow22 = int(16777216.0f * (fSlow20 - fSlow21));
		int iSlow23 = int(fSlow21);
		float fSlow24 = float(fHslider4);
		float fSlow25 = 0.6f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iConst6 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iConst7 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = iSlow9 + iRec9[1];
			int iTemp3 = iSlow10 + iRec8[1] + (iTemp2 >> 24);
			iRec8[0] = iTemp3 & 1073741823;
			iRec9[0] = iTemp2 & 16777215;
			int iRec10 = iTemp3;
			float fTemp4 = float(iRec10 & 1073741823);
			float fTemp5 = fSlow12 * (2.0f * ((iRec10 > 1073741823) ? fSlow11 * fTemp4 + 1.0f : 9.313226e-10f * fTemp4) + -1.0f - fSlow6);
			int iTemp6 = iSlow16 + iRec12[1];
			iRec11[0] = ((iTemp0) ? 0 : (iSlow17 + iRec11[1] + (iTemp6 >> 24)) & 1073741823);
			iRec12[0] = ((iTemp0) ? 0 : iTemp6 & 16777215);
			float fTemp7 = fSlow18 * (2.0f * float((5.9604645e-08f * float(iRec11[0] >> 6)) <= 0.5f) + -1.0f);
			int iTemp8 = iSlow22 + iRec14[1];
			iRec13[0] = ((iTemp0) ? 0 : (iSlow23 + iRec13[1] + (iTemp8 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp0) ? 0 : iTemp8 & 16777215);
			float fTemp9 = fSlow24 * (2.0f * float((5.9604645e-08f * float(iRec13[0] >> 6)) <= 0.5f) + -1.0f);
			fVec3[0] = fTemp9 + fTemp7 + fTemp5;
			fRec7[0] = fTemp5 + fTemp7 + fConst10 * fRec7[1] + fTemp9 - fVec3[1];
			float fTemp10 = fRec7[0] - fRec5[1];
			fRec5[0] = fRec5[1] + fConst13 * fTemp10;
			float fRec6 = fRec5[1] + fConst12 * fTemp10;
			output0[i0] = FAUSTFLOAT(fSlow25 * fRec6 * (fSlow3 * ftbl0Fy_transorganSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))] + 1.0f) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) - fConst1 * float(iRec0[0])));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			fVec3[1] = fVec3[0];
			fRec7[1] = fRec7[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFy_transorgan()    { return new Fy_transorgan(); }

class Fy_electricgrandSIG0 {
  private:
	int iVec2[2];
	int iRec2[2];
  public:
	int getNumInputsFy_electricgrandSIG0() {
		return 0;
	}
	int getNumOutputsFy_electricgrandSIG0() {
		return 1;
	}
	void instanceInitFy_electricgrandSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
	}
	void fillFy_electricgrandSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec2[0] = (iVec2[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fy_electricgrandSIG0* newFy_electricgrandSIG0() { return (Fy_electricgrandSIG0*)new Fy_electricgrandSIG0(); }
static void deleteFy_electricgrandSIG0(Fy_electricgrandSIG0* dsp) { delete dsp; }
static float ftbl0Fy_electricgrandSIG0[65536];
class Fy_electricgrand : public dsp {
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
	int iConst6;
	int iConst7;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider0;
	float fConst9;
	FAUSTFLOAT fHslider1;
	float fConst11;
	float fConst12;
	int iRec11[2];
	float fConst13;
	float fRec12[2];
	int IOTA0;
	FAUSTFLOAT fHslider2;
	float fConst14;
	float fVec3[2];
	FAUSTFLOAT fHslider3;
	float fRec10[16384];
	float fVec4[2];
	float fRec13[16384];
	float fConst16;
	float fConst17;
	float fRec8[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2048];
	int iConst18;
	float fConst19;
	FAUSTFLOAT fHslider4;
 public:
	Fy_electricgrand() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fy_electricgrandSIG0* sig0 = newFy_electricgrandSIG0();
		sig0->instanceInitFy_electricgrandSIG0(sample_rate);
		sig0->fillFy_electricgrandSIG0(65536, ftbl0Fy_electricgrandSIG0);
		deleteFy_electricgrandSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.12f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		float fConst3 = 0.9f / fConst0;
		float fConst4 = 1.0737418e+09f * (fConst3 - std::rint(fConst3));
		float fConst5 = std::floor(fConst4);
		iConst6 = int(16777216.0f * (fConst4 - fConst5));
		iConst7 = int(fConst5);
		float fConst8 = 0.5f * fConst0;
		fConst9 = fConst8 + -2.0f;
		float fConst10 = std::max<float>(0.001f, std::min<float>(1.1e+03f, 0.499f * fConst0)) / fConst0;
		fConst11 = 5026.5483f / (fConst0 * std::sin(6.2831855f * fConst10));
		fConst12 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst10, 1.5676547f)));
		fConst13 = std::exp(-(769.2308f / fConst0));
		fConst14 = 0.99840254f * fConst0;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(439.82297f / fConst0, 1.5676547f)));
		fConst16 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 + 1.0f));
		fConst17 = 2.0f * fConst15 * fConst16;
		iConst18 = int(fConst8) + 1;
		fConst19 = float(iConst18);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(4.0f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(3.5f);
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
			iRec11[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec12[l9] = 0.0f;
		}
		IOTA0 = 0;
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 16384; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec4[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 16384; l13 = l13 + 1) {
			fRec13[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec8[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec5[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec6[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2048; l17 = l17 + 1) {
			fRec7[l17] = 0.0f;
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
	virtual Fy_electricgrand* clone() {
		return new Fy_electricgrand();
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
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Honk", &fHslider1, FAUSTFLOAT(4.0f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.018f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Chorus", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow3 = 0.0014f * float(fHslider0);
		float fSlow4 = float(fHslider1);
		int iSlow5 = fSlow4 > 0.0f;
		float fSlow6 = fConst11 * std::pow(1e+01f, 0.05f * std::fabs(fSlow4));
		float fSlow7 = ((iSlow5) ? fConst11 : fSlow6);
		float fSlow8 = std::min<float>(3.4028235e+38f, 1.0f / (fConst12 * (fConst12 + fSlow7) + 1.0f));
		float fSlow9 = std::max<float>(std::fabs(fSlow7), 1.0f);
		float fSlow10 = float(fHslider2);
		float fSlow11 = std::max<float>(3.0f, fConst14 / fSlow10 + -2.7f);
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
		float fSlow32 = fSlow10 * float(fHslider3);
		float fSlow33 = std::pow(0.001f, 0.99840254f / fSlow32);
		float fSlow34 = std::max<float>(3.0f, fConst0 / fSlow10 + -2.7f);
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
		float fSlow55 = std::pow(0.001f, 1.0f / fSlow32);
		float fSlow56 = ((iSlow5) ? fSlow6 : fConst11);
		float fSlow57 = 0.8f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iConst6 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iConst7 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow3 * ftbl0Fy_electricgrandSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))] + 0.005f), fConst9));
			float fTemp3 = std::floor(fTemp2);
			iRec11[0] = 1103515245 * iRec11[1] + 12345;
			float fTemp4 = fSlow0 - fVec1[1];
			float fTemp5 = fTemp4 * float(fTemp4 > 0.0f);
			float fTemp6 = ((fTemp5 > fRec12[1]) ? 0.0f : fConst13);
			fRec12[0] = fTemp5 * (1.0f - fTemp6) + fRec12[1] * fTemp6;
			float fTemp7 = fRec12[0] * float(iRec11[0]);
			float fTemp8 = fSlow31 * (fSlow16 * (fSlow17 * (fSlow30 * fRec10[(IOTA0 - iSlow29) & 16383] - fSlow28 * fRec10[(IOTA0 - iSlow27) & 16383]) + fSlow26 * fRec10[(IOTA0 - iSlow25) & 16383]) - fSlow24 * fRec10[(IOTA0 - iSlow23) & 16383]) + fSlow22 * fRec10[(IOTA0 - iSlow14) & 16383];
			fVec3[0] = fTemp8;
			fRec10[IOTA0 & 16383] = fSlow33 * (0.9f * fTemp8 + 0.1f * fVec3[1]) + 5.5879357e-10f * fTemp7;
			float fTemp9 = fSlow54 * (fSlow39 * (fSlow40 * (fSlow53 * fRec13[(IOTA0 - iSlow52) & 16383] - fSlow51 * fRec13[(IOTA0 - iSlow50) & 16383]) + fSlow49 * fRec13[(IOTA0 - iSlow48) & 16383]) - fSlow47 * fRec13[(IOTA0 - iSlow46) & 16383]) + fSlow45 * fRec13[(IOTA0 - iSlow37) & 16383];
			fVec4[0] = fTemp9;
			fRec13[IOTA0 & 16383] = fSlow55 * (0.9f * fTemp9 + 0.1f * fVec4[1]) + 6.0535965e-10f * fTemp7;
			float fTemp10 = fRec13[IOTA0 & 16383] + fRec10[IOTA0 & 16383] - fRec8[1];
			fRec8[0] = fRec8[1] + fConst17 * fTemp10;
			float fRec9 = fConst16 * fTemp10;
			float fTemp11 = fRec9 - (fSlow7 * fRec5[1] + (fConst12 * fSlow9 * fRec5[1] + fRec6[1]) / fSlow9) / fSlow9;
			float fTemp12 = fRec5[1] + fConst12 * fSlow9 * fTemp11 * fSlow8;
			fRec5[0] = 2.0f * fTemp12 - fRec5[1];
			float fTemp13 = fRec6[1] + fConst12 * fSlow9 * fTemp12;
			fRec6[0] = 2.0f * fTemp13 - fRec6[1];
			fRec7[IOTA0 & 2047] = fTemp11 * fSlow8 + (fTemp12 * fSlow56 + fTemp13 / fSlow9) / fSlow9;
			int iTemp14 = int(std::min<float>(fConst19, fTemp2));
			output0[i0] = FAUSTFLOAT(fSlow57 * ((fTemp2 - fTemp3) * fRec7[(IOTA0 - std::min<int>(iConst18, std::max<int>(0, iTemp14 + 1))) & 2047] + fRec7[IOTA0 & 2047] + fRec7[(IOTA0 - std::min<int>(iConst18, std::max<int>(0, iTemp14))) & 2047] * (fTemp3 + (1.0f - fTemp2))) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			iRec11[1] = iRec11[0];
			fRec12[1] = fRec12[0];
			IOTA0 = IOTA0 + 1;
			fVec3[1] = fVec3[0];
			fVec4[1] = fVec4[0];
			fRec8[1] = fRec8[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFy_electricgrand()    { return new Fy_electricgrand(); }

/* link with : "" */
static float Fy_celeste_faustpower2_f(float value) {
	return value * value;
}
class Fy_celeste : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst8;
	float fConst11;
	float fConst12;
	float fRec6[2];
	float fConst13;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst14;
	int iRec8[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fConst15;
	float fRec9[2];
	float fVec1[2];
	float fConst16;
	float fRec7[2];
	float fRec10[2];
	float fConst17;
	float fRec11[2];
	float fRec12[2];
	float fConst18;
	float fRec13[2];
	float fConst19;
	float fConst20;
	float fRec3[2];
	float fRec4[2];
	float fConst21;
	float fConst22;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider3;
 public:
	Fy_celeste() {}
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
		fConst1 = 2.0f * fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst2 = 3.1415927f / fConst0;
		fConst3 = 2.0f * fConst0;
		fConst4 = 0.5f / fConst0;
		fConst5 = 1.0f / std::max<float>(fConst1, 1.1754944e-38f);
		float fConst6 = std::max<float>(0.001f, std::min<float>(2.6e+03f, 0.499f * fConst0)) / fConst0;
		float fConst7 = fConst0 * std::sin(6.2831855f * fConst6);
		fConst8 = 5654.8667f / fConst7;
		float fConst9 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst6, 1.5676547f)));
		float fConst10 = std::max<float>(std::fabs(fConst8), 1.0f);
		fConst11 = fConst10 * fConst9;
		fConst12 = 1.0f / fConst10;
		fConst13 = 0.45f * fConst0;
		fConst14 = 3.4538777f / fConst0;
		fConst15 = std::exp(-(1428.5714f / fConst0));
		fConst16 = 2625.0f / fConst0;
		fConst17 = 4240.385f / fConst0;
		fConst18 = 11025.0f / fConst0;
		fConst19 = std::min<float>(3.4028235e+38f, 1.0f / (fConst9 * (fConst8 + fConst9) + 1.0f));
		fConst20 = fConst11 * fConst19;
		fConst21 = 10055.934f / fConst7;
		fConst22 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5e+02f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.9f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec6[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec8[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec9[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec10[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec11[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec12[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec13[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec4[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec0[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec1[l13] = 0.0f;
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
	virtual Fy_celeste* clone() {
		return new Fy_celeste();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.1f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0039f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speaker", &fHslider0, FAUSTFLOAT(5e+02f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.4f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = std::sqrt(fConst1 * std::min<float>(fConst1, fConst3 * std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider0), 1.5676547f)))));
		float fSlow1 = Fy_celeste_faustpower2_f(fSlow0);
		float fSlow2 = std::max<float>(std::max<float>(0.0f, fConst1 - fConst5 * fSlow1), 0.0005f * fSlow0);
		float fSlow3 = fSlow2 + fConst4 * fSlow1;
		float fSlow4 = float(fHslider1);
		float fSlow5 = 10.8f * fSlow4;
		float fSlow6 = float(fHslider2);
		float fSlow7 = tanhf(fConst14 / (0.33333334f * fSlow6 * float(fSlow5 < fConst13) + 0.0001f));
		float fSlow8 = Fy_celeste_faustpower2_f(fSlow7);
		float fSlow9 = fSlow8 + (1.0f - fSlow8) * Fy_celeste_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst13, fSlow5)));
		float fSlow10 = std::min<float>(fSlow7 / fSlow9, 3.4028235e+38f) + 1.0f;
		float fSlow11 = float(fButton0);
		float fSlow12 = Fy_celeste_faustpower2_f(fSlow7 + 1.0f);
		float fSlow13 = std::min<float>(fConst16 * (fSlow12 / fSlow9), 3.4028235e+38f);
		float fSlow14 = std::min<float>(4.0f * (fSlow9 / fSlow12), 3.4028235e+38f);
		float fSlow15 = 5.52f * fSlow4;
		float fSlow16 = tanhf(fConst14 / (0.5f * fSlow6 * float(fSlow15 < fConst13) + 0.0001f));
		float fSlow17 = Fy_celeste_faustpower2_f(fSlow16);
		float fSlow18 = fSlow17 + (1.0f - fSlow17) * Fy_celeste_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst13, fSlow15)));
		float fSlow19 = std::min<float>(fSlow16 / fSlow18, 3.4028235e+38f) + 1.0f;
		float fSlow20 = Fy_celeste_faustpower2_f(fSlow16 + 1.0f);
		float fSlow21 = std::min<float>(fConst17 * (fSlow20 / fSlow18), 3.4028235e+38f);
		float fSlow22 = std::min<float>(4.0f * (fSlow18 / fSlow20), 3.4028235e+38f);
		float fSlow23 = 2.0f * fSlow4;
		float fSlow24 = tanhf(fConst14 / (fSlow6 * float(fSlow23 < fConst13) + 0.0001f));
		float fSlow25 = Fy_celeste_faustpower2_f(fSlow24);
		float fSlow26 = fSlow25 + (1.0f - fSlow25) * Fy_celeste_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst13, fSlow23)));
		float fSlow27 = std::min<float>(fSlow24 / fSlow26, 3.4028235e+38f) + 1.0f;
		float fSlow28 = Fy_celeste_faustpower2_f(fSlow24 + 1.0f);
		float fSlow29 = std::min<float>(fConst18 * (fSlow28 / fSlow26), 3.4028235e+38f);
		float fSlow30 = std::min<float>(4.0f * (fSlow26 / fSlow28), 3.4028235e+38f);
		float fSlow31 = std::max<float>(1.1754944e-38f, std::max<float>(fSlow0, fSlow2));
		float fSlow32 = 1.0f / fSlow31;
		float fSlow33 = fConst4 * fSlow3 + 1.0f;
		float fSlow34 = fSlow31 / fSlow33;
		float fSlow35 = fConst22 * fSlow34;
		float fSlow36 = fConst4 * fSlow34;
		float fSlow37 = fSlow1 / fSlow31;
		float fSlow38 = fConst22 * fSlow37;
		float fSlow39 = 1.8f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec6[0] = fRec6[1] + fRec7[1];
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			fVec0[0] = fSlow11;
			float fTemp0 = fSlow11 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec9[1]) ? 0.0f : fConst15);
			fRec9[0] = fTemp1 * (1.0f - fTemp2) + fRec9[1] * fTemp2;
			float fTemp3 = fRec9[0] * (2.7939678e-10f * float(iRec8[0]) + 1.0f);
			fVec1[0] = fTemp3;
			float fTemp4 = fTemp3 + fVec1[1];
			fRec7[0] = fRec7[1] + fSlow14 * (fSlow13 * fTemp4 - (fRec6[1] + fSlow10 * fRec7[1]));
			fRec10[0] = fRec10[1] + fRec11[1];
			fRec11[0] = fRec11[1] + fSlow22 * (fSlow21 * fTemp4 - (fRec10[1] + fSlow19 * fRec11[1]));
			fRec12[0] = fRec12[1] + fRec13[1];
			fRec13[0] = fRec13[1] + fSlow30 * (fSlow29 * fTemp4 - (fRec12[1] + fSlow27 * fRec13[1]));
			float fTemp5 = fRec13[0] + fRec11[0] + fRec7[0] - fConst12 * (fConst12 * (fConst11 * fRec3[1] + fRec4[1]) + fConst8 * fRec3[1]);
			float fTemp6 = fRec3[1] + fConst20 * fTemp5;
			fRec3[0] = 2.0f * fTemp6 - fRec3[1];
			float fTemp7 = fRec4[1] + fConst11 * fTemp6;
			fRec4[0] = 2.0f * fTemp7 - fRec4[1];
			float fRec5 = fConst19 * fTemp5 + fConst12 * (fConst12 * fTemp7 + fConst21 * fTemp6);
			float fTemp8 = fSlow32 * (fSlow2 * fRec5 - fSlow3 * fRec0[1]) - fRec1[1];
			fRec0[0] = fRec0[1] + fSlow35 * fTemp8;
			float fTemp9 = fRec0[1] + fSlow36 * fTemp8;
			fRec1[0] = fRec1[1] + fSlow38 * fTemp9;
			float fRec2 = fTemp9;
			output0[i0] = FAUSTFLOAT(fSlow39 * fRec2);
			fRec6[1] = fRec6[0];
			iRec8[1] = iRec8[0];
			fVec0[1] = fVec0[0];
			fRec9[1] = fRec9[0];
			fVec1[1] = fVec1[0];
			fRec7[1] = fRec7[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFy_celeste()    { return new Fy_celeste(); }

/* link with : "" */
static float Fy_cajon_faustpower2_f(float value) {
	return value * value;
}
class Fy_cajon : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fVec1[2];
	int iRec0[2];
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	float fConst5;
	int iRec5[2];
	float fConst6;
	float fConst7;
	float fRec1[2];
	float fConst8;
	float fRec2[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fRec6[2];
	float fConst9;
	FAUSTFLOAT fHslider2;
	float fConst10;
	FAUSTFLOAT fHslider3;
	float fConst11;
	float fConst12;
	float fRec8[2];
	float fVec2[2];
	float fConst13;
	float fRec7[2];
	float fRec9[2];
	float fConst14;
	float fRec10[2];
	float fRec11[2];
	float fConst15;
	float fRec12[2];
 public:
	Fy_cajon() {}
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
		fConst1 = std::max<float>(1.0f, 0.002f * fConst0);
		fConst2 = 1.0f / fConst1;
		fConst3 = 1.0f / std::max<float>(1.0f, 0.07f * fConst0);
		fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(8168.141f / fConst0, 1.5676547f)));
		fConst5 = fConst4 + 1.4142135f;
		fConst6 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * fConst5 + 1.0f));
		fConst7 = 2.0f * fConst6;
		fConst8 = 2.0f * fConst4;
		fConst9 = 0.45f * fConst0;
		fConst10 = 3.1415927f / fConst0;
		fConst11 = 3.4538777f / fConst0;
		fConst12 = std::exp(-(357.14285f / fConst0));
		fConst13 = 3675.0f / fConst0;
		fConst14 = 5512.5f / fConst0;
		fConst15 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.18f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec0[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec5[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec8[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec7[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec9[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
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
	virtual Fy_cajon* clone() {
		return new Fy_cajon();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Box", &fHslider3, FAUSTFLOAT(0.18f), FAUSTFLOAT(0.04f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.00076f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Wires", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = fSlow1 * float(fHslider0);
		float fSlow3 = float(fHslider2);
		float fSlow4 = 2.1f * fSlow3;
		float fSlow5 = float(fHslider3);
		float fSlow6 = tanhf(fConst11 / (0.33333334f * fSlow5 * float(fSlow4 < fConst9) + 0.0001f));
		float fSlow7 = Fy_cajon_faustpower2_f(fSlow6);
		float fSlow8 = fSlow7 + (1.0f - fSlow7) * Fy_cajon_faustpower2_f(std::sin(fConst10 * std::min<float>(fConst9, fSlow4)));
		float fSlow9 = std::min<float>(fSlow6 / fSlow8, 3.4028235e+38f) + 1.0f;
		float fSlow10 = Fy_cajon_faustpower2_f(fSlow6 + 1.0f);
		float fSlow11 = std::min<float>(fConst13 * (fSlow10 / fSlow8), 3.4028235e+38f);
		float fSlow12 = std::min<float>(4.0f * (fSlow8 / fSlow10), 3.4028235e+38f);
		float fSlow13 = 1.17f * fSlow3;
		float fSlow14 = tanhf(fConst11 / (0.5f * fSlow5 * float(fSlow13 < fConst9) + 0.0001f));
		float fSlow15 = Fy_cajon_faustpower2_f(fSlow14);
		float fSlow16 = fSlow15 + (1.0f - fSlow15) * Fy_cajon_faustpower2_f(std::sin(fConst10 * std::min<float>(fConst9, fSlow13)));
		float fSlow17 = std::min<float>(fSlow14 / fSlow16, 3.4028235e+38f) + 1.0f;
		float fSlow18 = Fy_cajon_faustpower2_f(fSlow14 + 1.0f);
		float fSlow19 = std::min<float>(fConst14 * (fSlow18 / fSlow16), 3.4028235e+38f);
		float fSlow20 = std::min<float>(4.0f * (fSlow16 / fSlow18), 3.4028235e+38f);
		float fSlow21 = 0.5f * fSlow3;
		float fSlow22 = tanhf(fConst11 / (fSlow5 * float(fSlow21 < fConst9) + 0.0001f));
		float fSlow23 = Fy_cajon_faustpower2_f(fSlow22);
		float fSlow24 = fSlow23 + (1.0f - fSlow23) * Fy_cajon_faustpower2_f(std::sin(fConst10 * std::min<float>(fConst9, fSlow21)));
		float fSlow25 = std::min<float>(fSlow22 / fSlow24, 3.4028235e+38f) + 1.0f;
		float fSlow26 = Fy_cajon_faustpower2_f(fSlow22 + 1.0f);
		float fSlow27 = std::min<float>(fConst15 * (fSlow26 / fSlow24), 3.4028235e+38f);
		float fSlow28 = std::min<float>(4.0f * (fSlow24 / fSlow26), 3.4028235e+38f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			fVec1[0] = fTemp1;
			iRec0[0] = (iRec0[1] + (iRec0[1] > 0)) * (fTemp1 <= fVec1[1]) + (fTemp1 > fVec1[1]);
			float fTemp2 = float(iRec0[0]);
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp3 = float(iRec5[0]);
			float fTemp4 = 4.656613e-10f * fTemp3;
			float fTemp5 = fTemp4 - (fConst5 * fRec1[1] + fRec2[1]);
			fRec1[0] = fRec1[1] + fConst7 * fTemp5;
			float fTemp6 = fRec1[1] + fConst6 * fTemp5;
			fRec2[0] = fRec2[1] + fConst8 * fTemp6;
			float fRec3 = fTemp6;
			float fRec4 = fRec2[1] + fConst4 * fTemp6;
			fRec6[0] = fRec6[1] + fRec7[1];
			float fTemp7 = ((fTemp1 > fRec8[1]) ? 0.0f : fConst12);
			fRec8[0] = fTemp1 * (1.0f - fTemp7) + fRec8[1] * fTemp7;
			float fTemp8 = fRec8[0] * (2.7939678e-10f * fTemp3 + 1.0f);
			fVec2[0] = fTemp8;
			float fTemp9 = fTemp8 + fVec2[1];
			fRec7[0] = fRec7[1] + fSlow12 * (fSlow11 * fTemp9 - (fRec6[1] + fSlow9 * fRec7[1]));
			fRec9[0] = fRec9[1] + fRec10[1];
			fRec10[0] = fRec10[1] + fSlow20 * (fSlow19 * fTemp9 - (fRec9[1] + fSlow17 * fRec10[1]));
			fRec11[0] = fRec11[1] + fRec12[1];
			fRec12[0] = fRec12[1] + fSlow28 * (fSlow27 * fTemp9 - (fRec11[1] + fSlow25 * fRec12[1]));
			output0[i0] = FAUSTFLOAT(fSlow1 * (1.6f * (fRec12[0] + fRec10[0] + fRec7[0]) + fSlow2 * (fTemp4 - (fRec4 + 1.4142135f * fRec3)) * std::max<float>(0.0f, std::min<float>(fConst2 * fTemp2, fConst3 * (fConst1 - fTemp2) + 1.0f))));
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			iRec5[1] = iRec5[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec6[1] = fRec6[0];
			fRec8[1] = fRec8[0];
			fVec2[1] = fVec2[0];
			fRec7[1] = fRec7[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
		}
	}
};
dsp* makeFy_cajon()    { return new Fy_cajon(); }

/* link with : "" */
static float Fy_djembe_faustpower2_f(float value) {
	return value * value;
}
static float Fy_djembe_faustpower5_f(float value) {
	return value * value * value * value * value;
}
static float Fy_djembe_faustpower4_f(float value) {
	return value * value * value * value;
}
static float Fy_djembe_faustpower3_f(float value) {
	return value * value * value;
}
class Fy_djembe : public dsp {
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
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	float fRec11[2];
	float fRec12[2];
	float fRec13[2];
 public:
	Fy_djembe() {}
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
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(0.6f);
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
	virtual Fy_djembe* clone() {
		return new Fy_djembe();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Crack", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00195f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 3.4f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = tanhf(fConst3 / (0.25f * fSlow2 * float(fSlow1 < fConst1) + 0.0001f));
		float fSlow4 = Fy_djembe_faustpower2_f(fSlow3);
		float fSlow5 = fSlow4 + (1.0f - fSlow4) * Fy_djembe_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow1)));
		float fSlow6 = std::min<float>(fSlow3 / fSlow5, 3.4028235e+38f) + 1.0f;
		float fSlow7 = float(fButton0);
		float fSlow8 = float(fHslider2);
		float fSlow9 = 0.003f * (1.0f - fSlow8) + 0.0004f;
		int iSlow10 = std::fabs(fSlow9) < 1.1920929e-07f;
		float fSlow11 = ((iSlow10) ? 0.0f : std::exp(-(fConst4 / ((iSlow10) ? 1.0f : fSlow9))));
		float fSlow12 = 0.6f * fSlow8 + 0.4f;
		float fSlow13 = Fy_djembe_faustpower2_f(fSlow3 + 1.0f);
		float fSlow14 = fSlow8 * float(fHslider3) + 1.0f;
		float fSlow15 = std::min<float>(fConst5 * (fSlow14 * fSlow13 * Fy_djembe_faustpower5_f(fSlow12) / fSlow5), 3.4028235e+38f);
		float fSlow16 = std::min<float>(4.0f * (fSlow5 / fSlow13), 3.4028235e+38f);
		float fSlow17 = 2.6f * fSlow0;
		float fSlow18 = tanhf(fConst3 / (0.29411766f * fSlow2 * float(fSlow17 < fConst1) + 0.0001f));
		float fSlow19 = Fy_djembe_faustpower2_f(fSlow18);
		float fSlow20 = fSlow19 + (1.0f - fSlow19) * Fy_djembe_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow17)));
		float fSlow21 = std::min<float>(fSlow18 / fSlow20, 3.4028235e+38f) + 1.0f;
		float fSlow22 = Fy_djembe_faustpower2_f(fSlow18 + 1.0f);
		float fSlow23 = std::min<float>(fConst5 * (fSlow14 * fSlow22 * Fy_djembe_faustpower4_f(fSlow12) / fSlow20), 3.4028235e+38f);
		float fSlow24 = std::min<float>(4.0f * (fSlow20 / fSlow22), 3.4028235e+38f);
		float fSlow25 = 2.03f * fSlow0;
		float fSlow26 = tanhf(fConst3 / (0.35714287f * fSlow2 * float(fSlow25 < fConst1) + 0.0001f));
		float fSlow27 = Fy_djembe_faustpower2_f(fSlow26);
		float fSlow28 = fSlow27 + (1.0f - fSlow27) * Fy_djembe_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow25)));
		float fSlow29 = std::min<float>(fSlow26 / fSlow28, 3.4028235e+38f) + 1.0f;
		float fSlow30 = Fy_djembe_faustpower2_f(fSlow26 + 1.0f);
		float fSlow31 = std::min<float>(fConst5 * (fSlow14 * fSlow30 * Fy_djembe_faustpower3_f(fSlow12) / fSlow28), 3.4028235e+38f);
		float fSlow32 = std::min<float>(4.0f * (fSlow28 / fSlow30), 3.4028235e+38f);
		float fSlow33 = 1.52f * fSlow0;
		float fSlow34 = tanhf(fConst3 / (0.45454547f * fSlow2 * float(fSlow33 < fConst1) + 0.0001f));
		float fSlow35 = Fy_djembe_faustpower2_f(fSlow34);
		float fSlow36 = fSlow35 + (1.0f - fSlow35) * Fy_djembe_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow33)));
		float fSlow37 = std::min<float>(fSlow34 / fSlow36, 3.4028235e+38f) + 1.0f;
		float fSlow38 = Fy_djembe_faustpower2_f(fSlow34 + 1.0f);
		float fSlow39 = std::min<float>(fConst5 * (fSlow38 * Fy_djembe_faustpower2_f(fSlow12) * fSlow14 / fSlow36), 3.4028235e+38f);
		float fSlow40 = std::min<float>(4.0f * (fSlow36 / fSlow38), 3.4028235e+38f);
		float fSlow41 = tanhf(fConst3 / (0.625f * fSlow2 * float(fSlow0 < fConst1) + 0.0001f));
		float fSlow42 = Fy_djembe_faustpower2_f(fSlow41);
		float fSlow43 = fSlow42 + (1.0f - fSlow42) * Fy_djembe_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow0)));
		float fSlow44 = std::min<float>(fSlow41 / fSlow43, 3.4028235e+38f) + 1.0f;
		float fSlow45 = Fy_djembe_faustpower2_f(fSlow41 + 1.0f);
		float fSlow46 = std::min<float>(fConst5 * (fSlow12 * fSlow45 / fSlow43), 3.4028235e+38f);
		float fSlow47 = std::min<float>(4.0f * (fSlow43 / fSlow45), 3.4028235e+38f);
		float fSlow48 = 0.5f * fSlow0;
		float fSlow49 = tanhf(fConst3 / (fSlow2 * float(fSlow48 < fConst1) + 0.0001f));
		float fSlow50 = Fy_djembe_faustpower2_f(fSlow49);
		float fSlow51 = fSlow50 + (1.0f - fSlow50) * Fy_djembe_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow48)));
		float fSlow52 = std::min<float>(fSlow49 / fSlow51, 3.4028235e+38f) + 1.0f;
		float fSlow53 = Fy_djembe_faustpower2_f(fSlow49 + 1.0f);
		float fSlow54 = std::min<float>(fConst5 * (fSlow53 / fSlow51), 3.4028235e+38f);
		float fSlow55 = std::min<float>(4.0f * (fSlow51 / fSlow53), 3.4028235e+38f);
		float fSlow56 = 1.5f * fSlow8;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = fRec0[1] + fRec1[1];
			iRec2[0] = 1103515245 * iRec2[1] + 12345;
			fVec0[0] = fSlow7;
			float fTemp0 = fSlow7 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec3[1]) ? 0.0f : fSlow11);
			fRec3[0] = fTemp1 * (1.0f - fTemp2) + fRec3[1] * fTemp2;
			float fTemp3 = fRec3[0] * (2.7939678e-10f * float(iRec2[0]) + 1.0f);
			fVec1[0] = fTemp3;
			float fTemp4 = fTemp3 + fVec1[1];
			fRec1[0] = fRec1[1] + fSlow16 * (fSlow15 * fTemp4 - (fRec0[1] + fSlow6 * fRec1[1]));
			fRec4[0] = fRec4[1] + fRec5[1];
			fRec5[0] = fRec5[1] + fSlow24 * (fSlow23 * fTemp4 - (fRec4[1] + fSlow21 * fRec5[1]));
			fRec6[0] = fRec6[1] + fRec7[1];
			fRec7[0] = fRec7[1] + fSlow32 * (fSlow31 * fTemp4 - (fRec6[1] + fSlow29 * fRec7[1]));
			fRec8[0] = fRec8[1] + fRec9[1];
			fRec9[0] = fRec9[1] + fSlow40 * (fSlow39 * fTemp4 - (fRec8[1] + fSlow37 * fRec9[1]));
			fRec10[0] = fRec10[1] + fRec11[1];
			fRec11[0] = fRec11[1] + fSlow47 * (fSlow46 * fTemp4 - (fRec10[1] + fSlow44 * fRec11[1]));
			fRec12[0] = fRec12[1] + fRec13[1];
			fRec13[0] = fRec13[1] + fSlow55 * (fSlow54 * fTemp4 - (fRec12[1] + fSlow52 * fRec13[1]));
			output0[i0] = FAUSTFLOAT(fSlow56 * (fRec13[0] + fRec11[0] + fRec9[0] + fRec7[0] + fRec5[0] + fRec1[0]));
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
dsp* makeFy_djembe()    { return new Fy_djembe(); }

/* link with : "" */
static float Fy_bongo_faustpower2_f(float value) {
	return value * value;
}
class Fy_bongo : public dsp {
 private:
	int iRec0[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	float fRec2[2];
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	FAUSTFLOAT fHslider2;
	float fConst4;
	float fConst5;
	float fRec4[2];
	float fVec1[2];
	FAUSTFLOAT fHslider3;
	float fConst6;
	float fRec3[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	FAUSTFLOAT fHslider4;
 public:
	Fy_bongo() {}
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
		fConst1 = std::exp(-(5e+02f / fConst0));
		fConst2 = 0.45f * fConst0;
		fConst3 = 3.1415927f / fConst0;
		fConst4 = 3.4538777f / fConst0;
		fConst5 = std::exp(-(1e+03f / fConst0));
		fConst6 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.16f);
		fHslider3 = FAUSTFLOAT(0.8f);
		fHslider4 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec4[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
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
	virtual Fy_bongo* clone() {
		return new Fy_bongo();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Dry", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.1f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0029f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(0.16f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00097f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Finger", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = 4.656613e-10f * float(fHslider0);
		float fSlow2 = float(fHslider1);
		float fSlow3 = 4.6f * fSlow2;
		float fSlow4 = float(fHslider2);
		float fSlow5 = tanhf(fConst4 / (0.25f * fSlow4 * float(fSlow3 < fConst2) + 0.0001f));
		float fSlow6 = Fy_bongo_faustpower2_f(fSlow5);
		float fSlow7 = fSlow6 + (1.0f - fSlow6) * Fy_bongo_faustpower2_f(std::sin(fConst3 * std::min<float>(fConst2, fSlow3)));
		float fSlow8 = std::min<float>(fSlow5 / fSlow7, 3.4028235e+38f) + 1.0f;
		float fSlow9 = float(fHslider3);
		float fSlow10 = Fy_bongo_faustpower2_f(fSlow5 + 1.0f);
		float fSlow11 = std::min<float>(fConst6 * (fSlow10 / (fSlow7 * (3.0f * fSlow9 + 1.0f))), 3.4028235e+38f);
		float fSlow12 = std::min<float>(4.0f * (fSlow7 / fSlow10), 3.4028235e+38f);
		float fSlow13 = 3.42f * fSlow2;
		float fSlow14 = tanhf(fConst4 / (0.33333334f * fSlow4 * float(fSlow13 < fConst2) + 0.0001f));
		float fSlow15 = Fy_bongo_faustpower2_f(fSlow14);
		float fSlow16 = fSlow15 + (1.0f - fSlow15) * Fy_bongo_faustpower2_f(std::sin(fConst3 * std::min<float>(fConst2, fSlow13)));
		float fSlow17 = std::min<float>(fSlow14 / fSlow16, 3.4028235e+38f) + 1.0f;
		float fSlow18 = Fy_bongo_faustpower2_f(fSlow14 + 1.0f);
		float fSlow19 = std::min<float>(fConst6 * (fSlow18 / (fSlow16 * (2.0f * fSlow9 + 1.0f))), 3.4028235e+38f);
		float fSlow20 = std::min<float>(4.0f * (fSlow16 / fSlow18), 3.4028235e+38f);
		float fSlow21 = 2.4f * fSlow2;
		float fSlow22 = tanhf(fConst4 / (0.5f * fSlow4 * float(fSlow21 < fConst2) + 0.0001f));
		float fSlow23 = Fy_bongo_faustpower2_f(fSlow22);
		float fSlow24 = fSlow23 + (1.0f - fSlow23) * Fy_bongo_faustpower2_f(std::sin(fConst3 * std::min<float>(fConst2, fSlow21)));
		float fSlow25 = std::min<float>(fSlow22 / fSlow24, 3.4028235e+38f) + 1.0f;
		float fSlow26 = Fy_bongo_faustpower2_f(fSlow22 + 1.0f);
		float fSlow27 = std::min<float>(fConst6 * (fSlow26 / (fSlow24 * (fSlow9 + 1.0f))), 3.4028235e+38f);
		float fSlow28 = std::min<float>(4.0f * (fSlow24 / fSlow26), 3.4028235e+38f);
		float fSlow29 = 1.5f * fSlow2;
		float fSlow30 = tanhf(fConst4 / (fSlow4 * float(fSlow29 < fConst2) + 0.0001f));
		float fSlow31 = Fy_bongo_faustpower2_f(fSlow30);
		float fSlow32 = fSlow31 + (1.0f - fSlow31) * Fy_bongo_faustpower2_f(std::sin(fConst3 * std::min<float>(fConst2, fSlow29)));
		float fSlow33 = std::min<float>(fSlow30 / fSlow32, 3.4028235e+38f) + 1.0f;
		float fSlow34 = Fy_bongo_faustpower2_f(fSlow30 + 1.0f);
		float fSlow35 = std::min<float>(fConst6 * (fSlow34 / fSlow32), 3.4028235e+38f);
		float fSlow36 = std::min<float>(4.0f * (fSlow32 / fSlow34), 3.4028235e+38f);
		float fSlow37 = 1.6f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iRec0[0] = 1103515245 * iRec0[1] + 12345;
			float fTemp0 = float(iRec0[0]);
			fVec0[0] = fSlow0;
			float fTemp1 = fSlow0 - fVec0[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec1[1]) ? 0.0f : fConst1);
			fRec1[0] = fTemp2 * (1.0f - fTemp3) + fRec1[1] * fTemp3;
			fRec2[0] = fRec2[1] + fRec3[1];
			float fTemp4 = ((fTemp2 > fRec4[1]) ? 0.0f : fConst5);
			fRec4[0] = fTemp2 * (1.0f - fTemp4) + fRec4[1] * fTemp4;
			float fTemp5 = fRec4[0] * (2.7939678e-10f * fTemp0 + 1.0f);
			fVec1[0] = fTemp5;
			float fTemp6 = fTemp5 + fVec1[1];
			fRec3[0] = fRec3[1] + fSlow12 * (fSlow11 * fTemp6 - (fRec2[1] + fSlow8 * fRec3[1]));
			fRec5[0] = fRec5[1] + fRec6[1];
			fRec6[0] = fRec6[1] + fSlow20 * (fSlow19 * fTemp6 - (fRec5[1] + fSlow17 * fRec6[1]));
			fRec7[0] = fRec7[1] + fRec8[1];
			fRec8[0] = fRec8[1] + fSlow28 * (fSlow27 * fTemp6 - (fRec7[1] + fSlow25 * fRec8[1]));
			fRec9[0] = fRec9[1] + fRec10[1];
			fRec10[0] = fRec10[1] + fSlow36 * (fSlow35 * fTemp6 - (fRec9[1] + fSlow33 * fRec10[1]));
			output0[i0] = FAUSTFLOAT(fSlow37 * (fRec10[0] + fRec8[0] + fRec6[0] + fRec3[0] + fSlow1 * fRec1[0] * fTemp0));
			iRec0[1] = iRec0[0];
			fVec0[1] = fVec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec4[1] = fRec4[0];
			fVec1[1] = fVec1[0];
			fRec3[1] = fRec3[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
		}
	}
};
dsp* makeFy_bongo()    { return new Fy_bongo(); }
