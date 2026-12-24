// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Fg_shuffle : public dsp {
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
	float fVec3[131072];
 public:
	Fg_shuffle() {}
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
		fHslider0 = FAUSTFLOAT(0.125f);
		fHslider1 = FAUSTFLOAT(0.8f);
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
		for (int l7 = 0; l7 < 131072; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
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
	virtual Fg_shuffle* clone() {
		return new Fg_shuffle();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Chaos", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Slice", &fHslider0, FAUSTFLOAT(0.125f), FAUSTFLOAT(0.03f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00057f));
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
		float fSlow6 = 1.995f * float(fHslider1);
		float fSlow7 = fConst0 * fSlow0;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow5 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec0[0] >> 6);
			fVec1[0] = fTemp2;
			float fTemp3 = 5.9604645e-08f * fTemp2;
			float fTemp4 = std::min<float>(1.0f, 6e+01f * std::min<float>(fTemp3, 1.0f - fTemp3));
			float fTemp5 = float(input0[i0]);
			fVec2[IOTA0 & 131071] = fTemp5;
			iRec3[0] = 1103515245 * iRec3[1] + 12345;
			fRec2[0] = ((float((5.9604645e-08f * (fTemp2 - fVec1[1])) < 0.0f) > 0.5f) ? 4.656613e-10f * float(iRec3[0]) : fRec2[1]);
			float fTemp6 = std::max<float>(0.0f, std::min<float>(fSlow7 * (std::floor(fSlow6 * (fRec2[0] + 1.0f)) + 1.0f), 1.31e+05f));
			int iTemp7 = int(std::min<float>(131073.0f, fTemp6));
			int iTemp8 = std::min<int>(131073, std::max<int>(0, iTemp7 + 1));
			float fTemp9 = std::floor(fTemp6);
			float fTemp10 = fTemp6 - fTemp9;
			float fTemp11 = fTemp9 + (1.0f - fTemp6);
			int iTemp12 = std::min<int>(131073, std::max<int>(0, iTemp7));
			output0[i0] = FAUSTFLOAT((fVec2[(IOTA0 - iTemp12) & 131071] * fTemp11 + fTemp10 * fVec2[(IOTA0 - iTemp8) & 131071]) * fTemp4);
			float fTemp13 = float(input1[i0]);
			fVec3[IOTA0 & 131071] = fTemp13;
			output1[i0] = FAUSTFLOAT(fTemp4 * (fTemp11 * fVec3[(IOTA0 - iTemp12) & 131071] + fTemp10 * fVec3[(IOTA0 - iTemp8) & 131071]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			fVec1[1] = fVec1[0];
			IOTA0 = IOTA0 + 1;
			iRec3[1] = iRec3[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFg_shuffle()    { return new Fg_shuffle(); }

class Fg_buzzgate : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int iVec0[2];
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	int iRec0[2];
	int iRec1[2];
	FAUSTFLOAT fHslider2;
 public:
	Fg_buzzgate() {}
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
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(1.1e+02f);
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
	virtual Fg_buzzgate* clone() {
		return new Fg_buzzgate();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider2, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Pitch", &fHslider1, FAUSTFLOAT(1.1e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.18f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Duty", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0009f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst0 * float(fHslider1);
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow5 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 1.0f - fSlow6 * (1.0f - float((5.9604645e-08f * float(iRec0[0] >> 6)) <= fSlow0));
			output0[i0] = FAUSTFLOAT(float(input0[i0]) * fTemp2);
			output1[i0] = FAUSTFLOAT(float(input1[i0]) * fTemp2);
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
		}
	}
};
dsp* makeFg_buzzgate()    { return new Fg_buzzgate(); }

static float Fg_pitchramp_faustpower2_f(float value) {
	return value * value;
}
class Fg_pitchramp : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec0[2];
	int iRec1[2];
	int IOTA0;
	float fVec1[131072];
	FAUSTFLOAT fHslider1;
	float fVec2[131072];
 public:
	Fg_pitchramp() {}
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
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.5f);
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
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 131072; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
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
	virtual Fg_pitchramp* clone() {
		return new Fg_pitchramp();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Drop", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(-0.45f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0014f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Slice", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.08f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00142f));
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
		float fSlow6 = fSlow0 * float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow5 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec0[0] >> 6);
			float fTemp3 = fTemp2 + (0.5f - std::floor(fTemp2 + 0.5f));
			float fTemp4 = std::sin(3.1415927f * fTemp3);
			float fTemp5 = float(input0[i0]);
			fVec1[IOTA0 & 131071] = fTemp5;
			float fTemp6 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * Fg_pitchramp_faustpower2_f(fTemp3) + 0.02f * (std::fabs(fTemp3) + 1.0f)), 1.31e+05f));
			int iTemp7 = int(std::min<float>(131073.0f, fTemp6));
			int iTemp8 = std::min<int>(131073, std::max<int>(0, iTemp7 + 1));
			float fTemp9 = std::floor(fTemp6);
			float fTemp10 = fTemp6 - fTemp9;
			float fTemp11 = fTemp9 + (1.0f - fTemp6);
			int iTemp12 = std::min<int>(131073, std::max<int>(0, iTemp7));
			float fTemp13 = fTemp2 - std::floor(fTemp2);
			float fTemp14 = std::sin(3.1415927f * fTemp13);
			float fTemp15 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * Fg_pitchramp_faustpower2_f(fTemp13) + 0.02f * (std::fabs(fTemp13) + 1.0f)), 1.31e+05f));
			int iTemp16 = int(std::min<float>(131073.0f, fTemp15));
			int iTemp17 = std::min<int>(131073, std::max<int>(0, iTemp16 + 1));
			float fTemp18 = std::floor(fTemp15);
			float fTemp19 = fTemp15 - fTemp18;
			float fTemp20 = fTemp18 + (1.0f - fTemp15);
			int iTemp21 = std::min<int>(131073, std::max<int>(0, iTemp16));
			output0[i0] = FAUSTFLOAT((fVec1[(IOTA0 - iTemp21) & 131071] * fTemp20 + fTemp19 * fVec1[(IOTA0 - iTemp17) & 131071]) * fTemp14 + (fVec1[(IOTA0 - iTemp12) & 131071] * fTemp11 + fTemp10 * fVec1[(IOTA0 - iTemp8) & 131071]) * fTemp4);
			float fTemp22 = float(input1[i0]);
			fVec2[IOTA0 & 131071] = fTemp22;
			output1[i0] = FAUSTFLOAT(fTemp14 * (fTemp20 * fVec2[(IOTA0 - iTemp21) & 131071] + fTemp19 * fVec2[(IOTA0 - iTemp17) & 131071]) + fTemp4 * (fTemp11 * fVec2[(IOTA0 - iTemp12) & 131071] + fTemp10 * fVec2[(IOTA0 - iTemp8) & 131071]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFg_pitchramp()    { return new Fg_pitchramp(); }

/* link with : "" */
class Fd_kicklongSIG0 {
  private:
	int iVec2[2];
	int iRec1[2];
  public:
	int getNumInputsFd_kicklongSIG0() {
		return 0;
	}
	int getNumOutputsFd_kicklongSIG0() {
		return 1;
	}
	void instanceInitFd_kicklongSIG0(int sample_rate) {
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iVec2[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec1[l4] = 0;
		}
	}
	void fillFd_kicklongSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec1[0] = (iVec2[1] + iRec1[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec1[0]));
			iVec2[1] = iVec2[0];
			iRec1[1] = iRec1[0];
		}
	}
};
static Fd_kicklongSIG0* newFd_kicklongSIG0() { return (Fd_kicklongSIG0*)new Fd_kicklongSIG0(); }
static void deleteFd_kicklongSIG0(Fd_kicklongSIG0* dsp) { delete dsp; }
static float ftbl0Fd_kicklongSIG0[65536];
class Fd_kicklong : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	float fConst2;
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	float fConst3;
	float fRec5[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst4;
	int iRec2[2];
	int iRec3[2];
	FAUSTFLOAT fHslider4;
	float fConst5;
	float fRec6[2];
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
 public:
	Fd_kicklong() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fd_kicklongSIG0* sig0 = newFd_kicklongSIG0();
		sig0->instanceInitFd_kicklongSIG0(sample_rate);
		sig0->fillFd_kicklongSIG0(65536, ftbl0Fd_kicklongSIG0);
		deleteFd_kicklongSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = std::exp(-(666.6667f / fConst0));
		fConst2 = std::exp(-(2e+01f / fConst0));
		fConst3 = std::exp(-(83.333336f / fConst0));
		fConst4 = 0.5f / fConst0;
		fConst5 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(0.7f);
		fHslider2 = FAUSTFLOAT(5.0f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(0.5f);
		fHslider5 = FAUSTFLOAT(2.0f);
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
			fRec0[l2] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec2[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec3[l8] = 0;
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
	virtual Fd_kicklong* clone() {
		return new Fd_kicklong();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Snap", &fHslider2, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.014f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Drop", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider4, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00295f));
		ui_interface->declare(&fHslider5, "4", "");
		ui_interface->addHorizontalSlider("Dirt", &fHslider5, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Click", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider6, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		float fSlow2 = float(fHslider1);
		float fSlow3 = float(fHslider2);
		float fSlow4 = fConst4 * float(fHslider3);
		float fSlow5 = float(fHslider4);
		int iSlow6 = std::fabs(fSlow5) < 1.1920929e-07f;
		float fSlow7 = ((iSlow6) ? 0.0f : std::exp(-(fConst5 / ((iSlow6) ? 1.0f : fSlow5))));
		float fSlow8 = float(fHslider5) + 1.0f;
		float fSlow9 = 0.9f * float(fHslider6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec1[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? 0.0f : fConst1);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			int iTemp3 = 1 - iVec0[1];
			float fTemp4 = ((fTemp1 > fRec4[1]) ? 0.0f : fConst2);
			fRec4[0] = fTemp1 * (1.0f - fTemp4) + fRec4[1] * fTemp4;
			float fTemp5 = ((fTemp1 > fRec5[1]) ? 0.0f : fConst3);
			fRec5[0] = fTemp1 * (1.0f - fTemp5) + fRec5[1] * fTemp5;
			float fTemp6 = fSlow4 * (fSlow3 * fRec5[0] + fSlow2 * fRec4[0] + 1.0f);
			float fTemp7 = 1.0737418e+09f * (fTemp6 - std::rint(fTemp6));
			float fTemp8 = std::floor(fTemp7);
			int iTemp9 = iRec3[1] + int(16777216.0f * (fTemp7 - fTemp8));
			iRec2[0] = ((iTemp3) ? 0 : (iRec2[1] + int(fTemp8) + (iTemp9 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp3) ? 0 : iTemp9 & 16777215);
			float fTemp10 = ((fTemp1 > fRec6[1]) ? 0.0f : fSlow7);
			fRec6[0] = fTemp1 * (1.0f - fTemp10) + fRec6[1] * fTemp10;
			output0[i0] = FAUSTFLOAT(fSlow9 * (tanhf(fSlow8 * fRec6[0] * ftbl0Fd_kicklongSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec2[0] >> 6)), 65535))]) + fSlow1 * fRec0[0]));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			fRec0[1] = fRec0[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFd_kicklong()    { return new Fd_kicklong(); }

class Fd_kickfm : public dsp {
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
	FAUSTFLOAT fHslider2;
	float fRec2[2];
	FAUSTFLOAT fHslider3;
	float fConst2;
	float fRec5[2];
	float fConst3;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider4;
	float fRec6[2];
	FAUSTFLOAT fHslider5;
 public:
	Fd_kickfm() {}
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
		fConst2 = std::exp(-(4e+01f / fConst0));
		fConst3 = 0.5f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(1.4f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.05f);
		fHslider3 = FAUSTFLOAT(0.8f);
		fHslider4 = FAUSTFLOAT(0.22f);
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
	virtual Fd_kickfm* clone() {
		return new Fd_kickfm();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Ratio", &fHslider1, FAUSTFLOAT(1.4f), FAUSTFLOAT(0.5f), FAUSTFLOAT(7.0f), FAUSTFLOAT(0.0065f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Bend", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Bend time", &fHslider2, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.005f), FAUSTFLOAT(0.4f), FAUSTFLOAT(0.000395f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider4, FAUSTFLOAT(0.22f), FAUSTFLOAT(0.04f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00146f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		int iSlow8 = std::fabs(fSlow7) < 1.1920929e-07f;
		float fSlow9 = ((iSlow8) ? 0.0f : std::exp(-(fConst1 / ((iSlow8) ? 1.0f : fSlow7))));
		float fSlow10 = float(fHslider3);
		float fSlow11 = fConst3 * fSlow0;
		float fSlow12 = float(fHslider4);
		int iSlow13 = std::fabs(fSlow12) < 1.1920929e-07f;
		float fSlow14 = ((iSlow13) ? 0.0f : std::exp(-(fConst1 / ((iSlow13) ? 1.0f : fSlow12))));
		float fSlow15 = float(fHslider5);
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
			float fTemp5 = ((fTemp4 > fRec2[1]) ? 0.0f : fSlow9);
			fRec2[0] = fTemp4 * (1.0f - fTemp5) + fRec2[1] * fTemp5;
			float fTemp6 = ((fTemp4 > fRec5[1]) ? 0.0f : fConst2);
			fRec5[0] = fTemp4 * (1.0f - fTemp6) + fRec5[1] * fTemp6;
			float fTemp7 = fSlow11 * (3.0f * fRec5[0] + 1.0f);
			float fTemp8 = 1.0737418e+09f * (fTemp7 - std::rint(fTemp7));
			float fTemp9 = std::floor(fTemp8);
			int iTemp10 = iRec4[1] + int(16777216.0f * (fTemp8 - fTemp9));
			iRec3[0] = ((iTemp0) ? 0 : (iRec3[1] + int(fTemp9) + (iTemp10 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp10 & 16777215);
			float fTemp11 = 5.9604645e-08f * float(iRec3[0] >> 6) + fSlow10 * fRec2[0] * std::sin(6.2831855f * (fTemp2 - std::floor(fTemp2)));
			float fTemp12 = ((fTemp4 > fRec6[1]) ? 0.0f : fSlow14);
			fRec6[0] = fTemp4 * (1.0f - fTemp12) + fRec6[1] * fTemp12;
			output0[i0] = FAUSTFLOAT(fSlow15 * fRec6[0] * std::sin(6.2831855f * (fTemp11 - std::floor(fTemp11))));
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
dsp* makeFd_kickfm()    { return new Fd_kickfm(); }

/* link with : "" */
static float Fd_kickwarm_faustpower2_f(float value) {
	return value * value;
}
class Fd_kickwarm : public dsp {
 private:
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	int iRec2[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fRec3[2];
	float fVec1[2];
	float fConst7;
	float fConst8;
	float fRec1[2];
	float fRec4[2];
	float fConst9;
	float fConst10;
	float fConst11;
	float fConst12;
	float fConst14;
	float fConst15;
	float fRec5[2];
	float fRec6[2];
	float fConst16;
	FAUSTFLOAT fHslider2;
	float fConst17;
	float fConst18;
	float fRec7[2];
	float fConst19;
	float fConst20;
	float fRec11[4];
	float fConst21;
	float fRec12[2];
	FAUSTFLOAT fHslider3;
	float fConst22;
	float fConst23;
	float fRec8[2];
	float fConst24;
	float fRec9[2];
	FAUSTFLOAT fHslider4;
 public:
	Fd_kickwarm() {}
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
		fConst1 = 3.5499997f / fConst0;
		fConst2 = tanhf(23.02585f / fConst0);
		fConst3 = Fd_kickwarm_faustpower2_f(fConst2);
		fConst4 = 1.0f - fConst3;
		fConst5 = 1.0f / fConst0;
		float fConst6 = Fd_kickwarm_faustpower2_f(fConst2 + 1.0f);
		fConst7 = 3858.75f * (fConst6 / fConst0);
		fConst8 = 4.0f / fConst6;
		fConst9 = 2.5132742f / fConst0;
		fConst10 = tanhf(13.815511f / fConst0);
		fConst11 = Fd_kickwarm_faustpower2_f(fConst10);
		fConst12 = 1.0f - fConst11;
		float fConst13 = Fd_kickwarm_faustpower2_f(fConst10 + 1.0f);
		fConst14 = 5512.5f * (fConst13 / fConst0);
		fConst15 = 4.0f / fConst13;
		fConst16 = 1.5707964f / fConst0;
		fConst17 = 3.4538777f / fConst0;
		fConst18 = 11025.0f / fConst0;
		fConst19 = std::tan(std::max<float>(0.0f, std::min<float>(5654.8667f / fConst0, 1.5676547f)));
		fConst20 = fConst19 + 1.4142135f;
		fConst21 = std::exp(-(166.66667f / fConst0));
		fConst22 = fConst19 * std::min<float>(3.4028235e+38f, 1.0f / (fConst19 * fConst20 + 1.0f));
		fConst23 = 2.0f * fConst22;
		fConst24 = 2.0f * fConst19;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(0.3f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(1.2f);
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
		for (int l10 = 0; l10 < 4; l10 = l10 + 1) {
			fRec11[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec8[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec9[l13] = 0.0f;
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
	virtual Fd_kickwarm* clone() {
		return new Fd_kickwarm();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Beater", &fHslider3, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Hardness", &fHslider1, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0019f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst3 + fConst4 * Fd_kickwarm_faustpower2_f(std::sin(fConst1 * fSlow0));
		float fSlow2 = std::min<float>(fConst2 / fSlow1, 3.4028235e+38f) + 1.0f;
		float fSlow3 = float(fButton0);
		float fSlow4 = 0.003f * (1.0f - float(fHslider1)) + 0.0004f;
		int iSlow5 = std::fabs(fSlow4) < 1.1920929e-07f;
		float fSlow6 = ((iSlow5) ? 0.0f : std::exp(-(fConst5 / ((iSlow5) ? 1.0f : fSlow4))));
		float fSlow7 = std::min<float>(fConst7 / fSlow1, 3.4028235e+38f);
		float fSlow8 = std::min<float>(fConst8 * fSlow1, 3.4028235e+38f);
		float fSlow9 = fConst11 + fConst12 * Fd_kickwarm_faustpower2_f(std::sin(fConst9 * fSlow0));
		float fSlow10 = std::min<float>(fConst10 / fSlow9, 3.4028235e+38f) + 1.0f;
		float fSlow11 = std::min<float>(fConst14 / fSlow9, 3.4028235e+38f);
		float fSlow12 = std::min<float>(fConst15 * fSlow9, 3.4028235e+38f);
		float fSlow13 = tanhf(fConst17 / float(fHslider2));
		float fSlow14 = Fd_kickwarm_faustpower2_f(fSlow13);
		float fSlow15 = fSlow14 + (1.0f - fSlow14) * Fd_kickwarm_faustpower2_f(std::sin(fConst16 * fSlow0));
		float fSlow16 = std::min<float>(fSlow13 / fSlow15, 3.4028235e+38f) + 1.0f;
		float fSlow17 = Fd_kickwarm_faustpower2_f(fSlow13 + 1.0f);
		float fSlow18 = std::min<float>(fConst18 * (fSlow17 / fSlow15), 3.4028235e+38f);
		float fSlow19 = std::min<float>(4.0f * (fSlow15 / fSlow17), 3.4028235e+38f);
		float fSlow20 = float(fHslider3);
		float fSlow21 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = fRec0[1] + fRec1[1];
			iRec2[0] = 1103515245 * iRec2[1] + 12345;
			float fTemp0 = float(iRec2[0]);
			fVec0[0] = fSlow3;
			float fTemp1 = fSlow3 - fVec0[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec3[1]) ? 0.0f : fSlow6);
			fRec3[0] = fTemp2 * (1.0f - fTemp3) + fRec3[1] * fTemp3;
			float fTemp4 = fRec3[0] * (2.7939678e-10f * fTemp0 + 1.0f);
			fVec1[0] = fTemp4;
			float fTemp5 = fTemp4 + fVec1[1];
			fRec1[0] = fRec1[1] + fSlow8 * (fSlow7 * fTemp5 - (fRec0[1] + fSlow2 * fRec1[1]));
			fRec4[0] = fRec4[1] + fRec5[1];
			fRec5[0] = fRec5[1] + fSlow12 * (fSlow11 * fTemp5 - (fRec4[1] + fSlow10 * fRec5[1]));
			fRec6[0] = fRec6[1] + fRec7[1];
			fRec7[0] = fRec7[1] + fSlow19 * (fSlow18 * fTemp5 - (fRec6[1] + fSlow16 * fRec7[1]));
			fRec11[0] = 0.5221894f * fRec11[3] + 4.656613e-10f * fTemp0 + 2.494956f * fRec11[1] - 2.0172658f * fRec11[2];
			float fTemp6 = ((fTemp2 > fRec12[1]) ? 0.0f : fConst21);
			fRec12[0] = fTemp2 * (1.0f - fTemp6) + fRec12[1] * fTemp6;
			float fTemp7 = fSlow20 * fRec12[0] * (0.049922034f * fRec11[0] + 0.0506127f * fRec11[2] - (0.095993534f * fRec11[1] + 0.004408786f * fRec11[3]));
			float fTemp8 = fTemp7 - (fConst20 * fRec8[1] + fRec9[1]);
			fRec8[0] = fRec8[1] + fConst23 * fTemp8;
			float fTemp9 = fRec8[1] + fConst22 * fTemp8;
			fRec9[0] = fRec9[1] + fConst24 * fTemp9;
			float fRec10 = fRec9[1] + fConst19 * fTemp9;
			output0[i0] = FAUSTFLOAT(fSlow21 * (fRec10 + 1.4f * (fRec7[0] + fRec5[0] + fRec1[0])));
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
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec11[j0] = fRec11[j0 - 1];
			}
			fRec12[1] = fRec12[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFd_kickwarm()    { return new Fd_kickwarm(); }

class Fd_kickhardSIG0 {
  private:
	int iVec2[2];
	int iRec4[2];
  public:
	int getNumInputsFd_kickhardSIG0() {
		return 0;
	}
	int getNumOutputsFd_kickhardSIG0() {
		return 1;
	}
	void instanceInitFd_kickhardSIG0(int sample_rate) {
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iVec2[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec4[l4] = 0;
		}
	}
	void fillFd_kickhardSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec4[0] = (iVec2[1] + iRec4[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec4[0]));
			iVec2[1] = iVec2[0];
			iRec4[1] = iRec4[0];
		}
	}
};
static Fd_kickhardSIG0* newFd_kickhardSIG0() { return (Fd_kickhardSIG0*)new Fd_kickhardSIG0(); }
static void deleteFd_kickhardSIG0(Fd_kickhardSIG0* dsp) { delete dsp; }
static float ftbl0Fd_kickhardSIG0[65536];
class Fd_kickhard : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fConst3;
	float fRec7[2];
	FAUSTFLOAT fHslider2;
	float fConst4;
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fHslider3;
	float fRec8[2];
	FAUSTFLOAT fHslider4;
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider5;
 public:
	Fd_kickhard() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fd_kickhardSIG0* sig0 = newFd_kickhardSIG0();
		sig0->instanceInitFd_kickhardSIG0(sample_rate);
		sig0->fillFd_kickhardSIG0(65536, ftbl0Fd_kickhardSIG0);
		deleteFd_kickhardSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 3.1415927f / fConst0;
		fConst3 = std::exp(-(55.555557f / fConst0));
		fConst4 = 0.5f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(2.6e+03f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.3f);
		fHslider4 = FAUSTFLOAT(26.0f);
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
			fRec0[l2] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec5[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec6[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec8[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec1[l9] = 0.0f;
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
	virtual Fd_kickhard* clone() {
		return new Fd_kickhard();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider3, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00145f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider4, FAUSTFLOAT(26.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(2.6e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.7f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Tail", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00145f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		int iSlow2 = std::fabs(fSlow1) < 1.1920929e-07f;
		float fSlow3 = ((iSlow2) ? 0.0f : std::exp(-(fConst1 / ((iSlow2) ? 1.0f : fSlow1))));
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider1), 1.5676547f)));
		float fSlow5 = fSlow4 + 1.4142135f;
		float fSlow6 = fConst4 * float(fHslider2);
		float fSlow7 = float(fHslider3);
		int iSlow8 = std::fabs(fSlow7) < 1.1920929e-07f;
		float fSlow9 = ((iSlow8) ? 0.0f : std::exp(-(fConst1 / ((iSlow8) ? 1.0f : fSlow7))));
		float fSlow10 = std::pow(1e+01f, 0.05f * float(fHslider4));
		float fSlow11 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 * fSlow5 + 1.0f));
		float fSlow12 = 2.0f * fSlow11;
		float fSlow13 = 2.0f * fSlow4;
		float fSlow14 = 0.8f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec1[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? 0.0f : fSlow3);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			int iTemp3 = 1 - iVec0[1];
			float fTemp4 = ((fTemp1 > fRec7[1]) ? 0.0f : fConst3);
			fRec7[0] = fTemp1 * (1.0f - fTemp4) + fRec7[1] * fTemp4;
			float fTemp5 = fSlow6 * (8.0f * fRec7[0] + 1.0f);
			float fTemp6 = 1.0737418e+09f * (fTemp5 - std::rint(fTemp5));
			float fTemp7 = std::floor(fTemp6);
			int iTemp8 = iRec6[1] + int(16777216.0f * (fTemp6 - fTemp7));
			iRec5[0] = ((iTemp3) ? 0 : (iRec5[1] + int(fTemp7) + (iTemp8 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp3) ? 0 : iTemp8 & 16777215);
			float fTemp9 = ((fTemp1 > fRec8[1]) ? 0.0f : fSlow9);
			fRec8[0] = fTemp1 * (1.0f - fTemp9) + fRec8[1] * fTemp9;
			float fTemp10 = std::min<float>(1.0f, std::max<float>(-1.0f, fSlow10 * fRec8[0] * ftbl0Fd_kickhardSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec5[0] >> 6)), 65535))]));
			float fTemp11 = fTemp10 - (fSlow5 * fRec1[1] + fRec2[1]);
			fRec1[0] = fRec1[1] + fSlow12 * fTemp11;
			float fTemp12 = fRec1[1] + fSlow11 * fTemp11;
			fRec2[0] = fRec2[1] + fSlow13 * fTemp12;
			float fRec3 = fRec2[1] + fSlow4 * fTemp12;
			output0[i0] = FAUSTFLOAT(fSlow14 * fRec3 * fRec0[0]);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			fRec0[1] = fRec0[0];
			fRec7[1] = fRec7[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fRec8[1] = fRec8[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFd_kickhard()    { return new Fd_kickhard(); }

class Fd_snarewireSIG0 {
  private:
	int iVec3[2];
	int iRec6[2];
  public:
	int getNumInputsFd_snarewireSIG0() {
		return 0;
	}
	int getNumOutputsFd_snarewireSIG0() {
		return 1;
	}
	void instanceInitFd_snarewireSIG0(int sample_rate) {
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iVec3[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec6[l8] = 0;
		}
	}
	void fillFd_snarewireSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec3[0] = 1;
			iRec6[0] = (iVec3[1] + iRec6[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec6[0]));
			iVec3[1] = iVec3[0];
			iRec6[1] = iRec6[0];
		}
	}
};
static Fd_snarewireSIG0* newFd_snarewireSIG0() { return (Fd_snarewireSIG0*)new Fd_snarewireSIG0(); }
static void deleteFd_snarewireSIG0(Fd_snarewireSIG0* dsp) { delete dsp; }
static float ftbl0Fd_snarewireSIG0[65536];
class Fd_snarewire : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iVec1[2];
	float fVec2[2];
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst3;
	int iRec5[2];
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst4;
	int iRec7[2];
	int iRec8[2];
	float fConst5;
	float fRec11[2];
	float fConst6;
	int iRec9[2];
	int iRec10[2];
	FAUSTFLOAT fHslider4;
	float fConst7;
	float fRec12[2];
	FAUSTFLOAT fHslider5;
 public:
	Fd_snarewire() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fd_snarewireSIG0* sig0 = newFd_snarewireSIG0();
		sig0->instanceInitFd_snarewireSIG0(sample_rate);
		sig0->fillFd_snarewireSIG0(65536, ftbl0Fd_snarewireSIG0);
		deleteFd_snarewireSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = std::max<float>(1.0f, 0.004f * fConst0);
		fConst2 = 1.0f / fConst1;
		fConst3 = 3.1415927f / fConst0;
		fConst4 = 1.42f / fConst0;
		fConst5 = std::exp(-(1e+02f / fConst0));
		fConst6 = 0.8f / fConst0;
		fConst7 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.18f);
		fHslider1 = FAUSTFLOAT(2.2e+03f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(0.09f);
		fHslider5 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec0[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec5[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec2[l6] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec7[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec8[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec11[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec9[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec10[l13] = 0;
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
	virtual Fd_snarewire* clone() {
		return new Fd_snarewire();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("Skin", &fHslider4, FAUSTFLOAT(0.09f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.00048f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Wires at", &fHslider1, FAUSTFLOAT(2.2e+03f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(7e+03f), FAUSTFLOAT(6.4f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Wires", &fHslider0, FAUSTFLOAT(0.18f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00097f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Wire level", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * float(fHslider1), 1.5676547f)));
		float fSlow3 = fSlow2 + 1.4142135f;
		float fSlow4 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 * fSlow3 + 1.0f));
		float fSlow5 = 2.0f * fSlow4;
		float fSlow6 = 2.0f * fSlow2;
		float fSlow7 = float(fHslider2);
		float fSlow8 = float(fHslider3);
		float fSlow9 = fConst4 * fSlow8;
		float fSlow10 = 1.0737418e+09f * (fSlow9 - std::rint(fSlow9));
		float fSlow11 = std::floor(fSlow10);
		int iSlow12 = int(16777216.0f * (fSlow10 - fSlow11));
		int iSlow13 = int(fSlow11);
		float fSlow14 = fConst6 * fSlow8;
		float fSlow15 = float(fHslider4);
		int iSlow16 = std::fabs(fSlow15) < 1.1920929e-07f;
		float fSlow17 = ((iSlow16) ? 0.0f : std::exp(-(fConst7 / ((iSlow16) ? 1.0f : fSlow15))));
		float fSlow18 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iVec1[0] = 1;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			fVec2[0] = fTemp1;
			iRec0[0] = (iRec0[1] + (iRec0[1] > 0)) * (fTemp1 <= fVec2[1]) + (fTemp1 > fVec2[1]);
			float fTemp2 = float(iRec0[0]);
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp3 = 4.656613e-10f * float(iRec5[0]);
			float fTemp4 = fTemp3 - (fSlow3 * fRec1[1] + fRec2[1]);
			fRec1[0] = fRec1[1] + fSlow5 * fTemp4;
			float fTemp5 = fRec1[1] + fSlow4 * fTemp4;
			fRec2[0] = fRec2[1] + fSlow6 * fTemp5;
			float fRec3 = fTemp5;
			float fRec4 = fRec2[1] + fSlow2 * fTemp5;
			int iTemp6 = 1 - iVec1[1];
			int iTemp7 = iSlow12 + iRec8[1];
			iRec7[0] = ((iTemp6) ? 0 : (iSlow13 + iRec7[1] + (iTemp7 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp6) ? 0 : iTemp7 & 16777215);
			float fTemp8 = ((fTemp1 > fRec11[1]) ? 0.0f : fConst5);
			fRec11[0] = fTemp1 * (1.0f - fTemp8) + fRec11[1] * fTemp8;
			float fTemp9 = fSlow14 * (0.4f * fRec11[0] + 1.0f);
			float fTemp10 = 1.0737418e+09f * (fTemp9 - std::rint(fTemp9));
			float fTemp11 = std::floor(fTemp10);
			int iTemp12 = iRec10[1] + int(16777216.0f * (fTemp10 - fTemp11));
			iRec9[0] = ((iTemp6) ? 0 : (iRec9[1] + int(fTemp11) + (iTemp12 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp6) ? 0 : iTemp12 & 16777215);
			float fTemp13 = ((fTemp1 > fRec12[1]) ? 0.0f : fSlow17);
			fRec12[0] = fTemp1 * (1.0f - fTemp13) + fRec12[1] * fTemp13;
			output0[i0] = FAUSTFLOAT(fSlow18 * (0.6f * fRec12[0] * (ftbl0Fd_snarewireSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec9[0] >> 6)), 65535))] + 0.6f * ftbl0Fd_snarewireSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec7[0] >> 6)), 65535))]) + fSlow7 * (fTemp3 - (fRec4 + 1.4142135f * fRec3)) * std::max<float>(0.0f, std::min<float>(fConst2 * fTemp2, fSlow1 * (fConst1 - fTemp2) + 1.0f))));
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			fVec2[1] = fVec2[0];
			iRec0[1] = iRec0[0];
			iRec5[1] = iRec5[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			fRec11[1] = fRec11[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			fRec12[1] = fRec12[0];
		}
	}
};
dsp* makeFd_snarewire()    { return new Fd_snarewire(); }

class Fd_snarebit : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int fSampleRate;
	float fConst1;
	float fRec2[2];
	FAUSTFLOAT fHslider0;
	float fConst2;
	int iRec0[2];
	int iRec1[2];
	float fConst3;
	float fRec3[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	int iRec5[2];
	int iRec6[2];
	float fVec2[2];
	int iRec7[2];
	float fRec4[2];
	FAUSTFLOAT fHslider3;
	float fRec8[2];
	FAUSTFLOAT fHslider4;
 public:
	Fd_snarebit() {}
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
		fConst1 = std::exp(-(5e+01f / fConst0));
		fConst2 = 1.0f / fConst0;
		fConst3 = std::exp(-(25.0f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.3f);
		fHslider2 = FAUSTFLOAT(28.0f);
		fHslider3 = FAUSTFLOAT(0.12f);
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
			fRec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec0[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec1[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec5[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec6[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec7[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec4[l10] = 0.0f;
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
	virtual Fd_snarebit* clone() {
		return new Fd_snarebit();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Grain", &fHslider2, FAUSTFLOAT(28.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.056f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider3, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.00078f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Body", &fHslider1, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		float fSlow2 = fConst2 * fSlow1;
		float fSlow3 = float(fHslider1);
		float fSlow4 = fConst2 * fSlow1 * float(fHslider2);
		float fSlow5 = 1.0737418e+09f * (fSlow4 - std::rint(fSlow4));
		float fSlow6 = std::floor(fSlow5);
		int iSlow7 = int(16777216.0f * (fSlow5 - fSlow6));
		int iSlow8 = int(fSlow6);
		float fSlow9 = float(fHslider3);
		int iSlow10 = std::fabs(fSlow9) < 1.1920929e-07f;
		float fSlow11 = ((iSlow10) ? 0.0f : std::exp(-(fConst2 / ((iSlow10) ? 1.0f : fSlow9))));
		float fSlow12 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			fVec1[0] = fSlow0;
			float fTemp1 = fSlow0 - fVec1[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec2[1]) ? 0.0f : fConst1);
			fRec2[0] = fTemp2 * (1.0f - fTemp3) + fRec2[1] * fTemp3;
			float fTemp4 = fSlow2 * (fRec2[0] + 1.0f);
			float fTemp5 = 1.0737418e+09f * (fTemp4 - std::rint(fTemp4));
			float fTemp6 = std::floor(fTemp5);
			int iTemp7 = iRec1[1] + int(16777216.0f * (fTemp5 - fTemp6));
			iRec0[0] = ((iTemp0) ? 0 : (iRec0[1] + int(fTemp6) + (iTemp7 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp7 & 16777215);
			float fTemp8 = ((fTemp2 > fRec3[1]) ? 0.0f : fConst3);
			fRec3[0] = fTemp2 * (1.0f - fTemp8) + fRec3[1] * fTemp8;
			int iTemp9 = iSlow7 + iRec6[1];
			iRec5[0] = ((iTemp0) ? 0 : (iSlow8 + iRec5[1] + (iTemp9 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp0) ? 0 : iTemp9 & 16777215);
			float fTemp10 = float(iRec5[0] >> 6);
			fVec2[0] = fTemp10;
			iRec7[0] = 1103515245 * iRec7[1] + 12345;
			fRec4[0] = ((float((5.9604645e-08f * (fTemp10 - fVec2[1])) < 0.0f) > 0.5f) ? 4.656613e-10f * float(iRec7[0]) : fRec4[1]);
			float fTemp11 = ((fTemp2 > fRec8[1]) ? 0.0f : fSlow11);
			fRec8[0] = fTemp2 * (1.0f - fTemp11) + fRec8[1] * fTemp11;
			output0[i0] = FAUSTFLOAT(fSlow12 * (0.5f * fRec8[0] * float((fRec4[0] > 0.0f) - (fRec4[0] < 0.0f)) + fSlow3 * fRec3[0] * (2.0f * float((5.9604645e-08f * float(iRec0[0] >> 6)) <= 0.5f) + -1.0f)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			fRec3[1] = fRec3[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fVec2[1] = fVec2[0];
			iRec7[1] = iRec7[0];
			fRec4[1] = fRec4[0];
			fRec8[1] = fRec8[0];
		}
	}
};
dsp* makeFd_snarebit()    { return new Fd_snarebit(); }

class Fd_snarebigSIG0 {
  private:
	int iVec3[2];
	int iRec8[2];
  public:
	int getNumInputsFd_snarebigSIG0() {
		return 0;
	}
	int getNumOutputsFd_snarebigSIG0() {
		return 1;
	}
	void instanceInitFd_snarebigSIG0(int sample_rate) {
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iVec3[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec8[l6] = 0;
		}
	}
	void fillFd_snarebigSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec3[0] = 1;
			iRec8[0] = (iVec3[1] + iRec8[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec8[0]));
			iVec3[1] = iVec3[0];
			iRec8[1] = iRec8[0];
		}
	}
};
static Fd_snarebigSIG0* newFd_snarebigSIG0() { return (Fd_snarebigSIG0*)new Fd_snarebigSIG0(); }
static void deleteFd_snarebigSIG0(Fd_snarebigSIG0* dsp) { delete dsp; }
static float ftbl0Fd_snarebigSIG0[65536];
class Fd_snarebig : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	int iVec2[2];
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	float fConst2;
	int iRec9[2];
	int iRec10[2];
	int iRec13[2];
	float fConst4;
	float fConst5;
	float fRec11[2];
	float fConst6;
	float fRec14[2];
	int IOTA0;
	float fVec4[2048];
	float fRec6[2];
	float fVec5[2048];
	float fRec4[2];
	float fVec6[4096];
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
 public:
	Fd_snarebig() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fd_snarebigSIG0* sig0 = newFd_snarebigSIG0();
		sig0->instanceInitFd_snarebigSIG0(sample_rate);
		sig0->fillFd_snarebigSIG0(65536, ftbl0Fd_snarebigSIG0);
		deleteFd_snarebigSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 0.8f / fConst0;
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(4712.389f / fConst0, 1.5676547f)));
		fConst4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = 2.0f * fConst3 * fConst4;
		fConst6 = std::exp(-(14.285714f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.28f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(1.2f);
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
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iVec2[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec1[l4] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec9[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec10[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec13[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec11[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec14[l11] = 0.0f;
		}
		IOTA0 = 0;
		for (int l12 = 0; l12 < 2048; l12 = l12 + 1) {
			fVec4[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2048; l14 = l14 + 1) {
			fVec5[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec4[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 4096; l16 = l16 + 1) {
			fVec6[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec2[l17] = 0.0f;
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
	virtual Fd_snarebig* clone() {
		return new Fd_snarebig();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Room", &fHslider2, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Gate", &fHslider0, FAUSTFLOAT(0.28f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.00085f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		int iSlow2 = std::fabs(fSlow1) < 1.1920929e-07f;
		float fSlow3 = ((iSlow2) ? 0.0f : std::exp(-(fConst1 / ((iSlow2) ? 1.0f : fSlow1))));
		float fSlow4 = fConst2 * float(fHslider1);
		float fSlow5 = 1.0737418e+09f * (fSlow4 - std::rint(fSlow4));
		float fSlow6 = std::floor(fSlow5);
		int iSlow7 = int(16777216.0f * (fSlow5 - fSlow6));
		int iSlow8 = int(fSlow6);
		float fSlow9 = float(fHslider2);
		float fSlow10 = 0.8f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec1[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? 0.0f : fSlow3);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			int iTemp3 = fRec0[0] > 0.3679f;
			iVec2[0] = iTemp3;
			fRec1[0] = 0.98f * (fRec1[1] + std::min<float>(3.4028235e+38f, float(iVec2[1] - iTemp3)));
			int iTemp4 = 1 - iVec0[1];
			int iTemp5 = iSlow7 + iRec10[1];
			iRec9[0] = ((iTemp4) ? 0 : (iSlow8 + iRec9[1] + (iTemp5 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp4) ? 0 : iTemp5 & 16777215);
			iRec13[0] = 1103515245 * iRec13[1] + 12345;
			float fTemp6 = 4.656613e-10f * float(iRec13[0]) - fRec11[1];
			fRec11[0] = fRec11[1] + fConst5 * fTemp6;
			float fRec12 = fConst4 * fTemp6;
			float fTemp7 = ((fTemp1 > fRec14[1]) ? 0.0f : fConst6);
			fRec14[0] = fTemp1 * (1.0f - fTemp7) + fRec14[1] * fTemp7;
			float fTemp8 = fRec14[0] * (fRec12 + ftbl0Fd_snarebigSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec9[0] >> 6)), 65535))]);
			float fTemp9 = fTemp8 - 0.7f * fRec6[1];
			fVec4[IOTA0 & 2047] = fTemp9;
			fRec6[0] = fVec4[(IOTA0 - 1422) & 2047];
			float fRec7 = 0.7f * fTemp9;
			float fTemp10 = fRec7 + fRec6[1] - 0.7f * fRec4[1];
			fVec5[IOTA0 & 2047] = fTemp10;
			fRec4[0] = fVec5[(IOTA0 - 1930) & 2047];
			float fRec5 = 0.7f * fTemp10;
			float fTemp11 = fRec5 + fRec4[1] - 0.7f * fRec2[1];
			fVec6[IOTA0 & 4095] = fTemp11;
			fRec2[0] = fVec6[(IOTA0 - 2688) & 4095];
			float fRec3 = 0.7f * fTemp11;
			output0[i0] = FAUSTFLOAT(fSlow10 * (fTemp8 + fSlow9 * (fRec3 + fRec2[1])) * (fRec1[0] + float(iTemp3)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			fRec0[1] = fRec0[0];
			iVec2[1] = iVec2[0];
			fRec1[1] = fRec1[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			iRec13[1] = iRec13[0];
			fRec11[1] = fRec11[0];
			fRec14[1] = fRec14[0];
			IOTA0 = IOTA0 + 1;
			fRec6[1] = fRec6[0];
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFd_snarebig()    { return new Fd_snarebig(); }

/* link with : "" */
static float Fd_rim_faustpower2_f(float value) {
	return value * value;
}
class Fd_rim : public dsp {
 private:
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider2;
	float fConst2;
	int iRec2[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fConst3;
	float fRec3[2];
	float fVec1[2];
	float fConst4;
	float fRec1[2];
	float fRec4[2];
	float fConst5;
	float fConst6;
	float fConst7;
	float fRec5[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
 public:
	Fd_rim() {}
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
		fConst2 = 172.69388f / fConst0;
		fConst3 = std::exp(-(2.5e+03f / fConst0));
		fConst4 = 8.82e+03f / fConst0;
		fConst5 = 6.2831855f / fConst0;
		fConst6 = 115.12926f / fConst0;
		fConst7 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(5.1f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.8f);
		fHslider4 = FAUSTFLOAT(2.0f);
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
	virtual Fd_rim* clone() {
		return new Fd_rim();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0057f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Apart", &fHslider1, FAUSTFLOAT(5.1f), FAUSTFLOAT(2.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.007f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Bite", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0055f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider2);
		float fSlow2 = tanhf(fConst2 / fSlow1);
		float fSlow3 = Fd_rim_faustpower2_f(fSlow2);
		float fSlow4 = fSlow3 + (1.0f - fSlow3) * Fd_rim_faustpower2_f(std::sin(fConst1 * float(fHslider1) * fSlow0));
		float fSlow5 = std::min<float>(fSlow2 / fSlow4, 3.4028235e+38f) + 1.0f;
		float fSlow6 = float(fButton0);
		float fSlow7 = Fd_rim_faustpower2_f(fSlow2 + 1.0f);
		float fSlow8 = std::min<float>(fConst4 * (fSlow7 / fSlow4), 3.4028235e+38f);
		float fSlow9 = std::min<float>(4.0f * (fSlow4 / fSlow7), 3.4028235e+38f);
		float fSlow10 = tanhf(fConst6 / fSlow1);
		float fSlow11 = Fd_rim_faustpower2_f(fSlow10);
		float fSlow12 = fSlow11 + (1.0f - fSlow11) * Fd_rim_faustpower2_f(std::sin(fConst5 * fSlow0));
		float fSlow13 = std::min<float>(fSlow10 / fSlow12, 3.4028235e+38f) + 1.0f;
		float fSlow14 = Fd_rim_faustpower2_f(fSlow10 + 1.0f);
		float fSlow15 = std::min<float>(fConst7 * (fSlow14 / fSlow12), 3.4028235e+38f);
		float fSlow16 = std::min<float>(4.0f * (fSlow12 / fSlow14), 3.4028235e+38f);
		float fSlow17 = float(fHslider4) * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = fRec0[1] + fRec1[1];
			iRec2[0] = 1103515245 * iRec2[1] + 12345;
			fVec0[0] = fSlow6;
			float fTemp0 = fSlow6 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec3[1]) ? 0.0f : fConst3);
			fRec3[0] = fTemp1 * (1.0f - fTemp2) + fRec3[1] * fTemp2;
			float fTemp3 = fRec3[0] * (2.7939678e-10f * float(iRec2[0]) + 1.0f);
			fVec1[0] = fTemp3;
			float fTemp4 = fTemp3 + fVec1[1];
			fRec1[0] = fRec1[1] + fSlow9 * (fSlow8 * fTemp4 - (fRec0[1] + fSlow5 * fRec1[1]));
			fRec4[0] = fRec4[1] + fRec5[1];
			fRec5[0] = fRec5[1] + fSlow16 * (fSlow15 * fTemp4 - (fRec4[1] + fSlow13 * fRec5[1]));
			output0[i0] = FAUSTFLOAT(tanhf(fSlow17 * (fRec5[0] + fRec1[0])));
			fRec0[1] = fRec0[0];
			iRec2[1] = iRec2[0];
			fVec0[1] = fVec0[0];
			fRec3[1] = fRec3[0];
			fVec1[1] = fVec1[0];
			fRec1[1] = fRec1[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFd_rim()    { return new Fd_rim(); }

class Fd_clapwide : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int IOTA0;
	float fVec1[65536];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fRec0[2];
	float fConst3;
	float fConst4;
	float fRec1[2];
	float fConst5;
	float fRec2[2];
	float fConst6;
	float fRec3[2];
	float fConst7;
	float fRec4[2];
	float fRec5[2];
	FAUSTFLOAT fHslider2;
	float fConst8;
	FAUSTFLOAT fHslider3;
	int iRec9[2];
	float fRec6[2];
	float fRec7[2];
	FAUSTFLOAT fHslider4;
	float fConst9;
	float fRec11[2];
	float fConst10;
	float fRec12[2];
	float fConst11;
	float fRec13[2];
	float fConst12;
	float fRec14[2];
	float fConst13;
	float fRec15[2];
	float fConst14;
	float fRec16[2];
	float fRec17[2];
	float fRec18[2];
 public:
	Fd_clapwide() {}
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
		fConst1 = 0.065f * fConst0;
		fConst2 = 1.0f / fConst0;
		fConst3 = 0.044f * fConst0;
		fConst4 = std::exp(-(166.66667f / fConst0));
		fConst5 = 0.033f * fConst0;
		fConst6 = 0.022f * fConst0;
		fConst7 = 0.011f * fConst0;
		fConst8 = 3.1415927f / fConst0;
		fConst9 = 0.069f * fConst0;
		fConst10 = 0.048f * fConst0;
		fConst11 = 0.037f * fConst0;
		fConst12 = 0.026f * fConst0;
		fConst13 = 0.015f * fConst0;
		fConst14 = 0.004f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(0.12f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(1.2f);
		fHslider4 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 65536; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec2[l4] = 0.0f;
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
			iRec9[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec6[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec7[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec11[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec12[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec13[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec14[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec16[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec17[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec18[l18] = 0.0f;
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
	virtual Fd_clapwide* clone() {
		return new Fd_clapwide();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider3, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.5f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0045f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Loose", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0028f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Room", &fHslider1, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.00078f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		int iSlow2 = int(fConst1 * fSlow1);
		float fSlow3 = float(fHslider1);
		int iSlow4 = std::fabs(fSlow3) < 1.1920929e-07f;
		float fSlow5 = ((iSlow4) ? 0.0f : std::exp(-(fConst2 / ((iSlow4) ? 1.0f : fSlow3))));
		int iSlow6 = int(fConst3 * fSlow1);
		int iSlow7 = int(fConst5 * fSlow1);
		int iSlow8 = int(fConst6 * fSlow1);
		int iSlow9 = int(fConst7 * fSlow1);
		float fSlow10 = std::tan(std::max<float>(0.0f, std::min<float>(fConst8 * std::max<float>(3e+02f, 4.0f * float(fHslider2)), 1.5676547f)));
		float fSlow11 = 1.0f / float(fHslider3);
		float fSlow12 = std::max<float>(std::fabs(fSlow11), 1.0f);
		float fSlow13 = fSlow12 * fSlow10;
		float fSlow14 = 1.0f / fSlow12;
		float fSlow15 = fSlow13 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow10 * (fSlow11 + fSlow10) + 1.0f));
		float fSlow16 = float(fHslider4);
		int iSlow17 = int(fConst9 * fSlow1);
		int iSlow18 = int(fConst10 * fSlow1);
		int iSlow19 = int(fConst11 * fSlow1);
		int iSlow20 = int(fConst12 * fSlow1);
		int iSlow21 = int(fConst13 * fSlow1);
		int iSlow22 = int(fConst14 * fSlow1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			fVec1[IOTA0 & 65535] = fTemp1;
			float fTemp2 = fVec1[(IOTA0 - iSlow2) & 65535];
			float fTemp3 = ((fTemp2 > fRec0[1]) ? 0.0f : fSlow5);
			fRec0[0] = fTemp2 * (1.0f - fTemp3) + fRec0[1] * fTemp3;
			float fTemp4 = fVec1[(IOTA0 - iSlow6) & 65535];
			float fTemp5 = ((fTemp4 > fRec1[1]) ? 0.0f : fConst4);
			fRec1[0] = fTemp4 * (1.0f - fTemp5) + fRec1[1] * fTemp5;
			float fTemp6 = fVec1[(IOTA0 - iSlow7) & 65535];
			float fTemp7 = ((fTemp6 > fRec2[1]) ? 0.0f : fConst4);
			fRec2[0] = fTemp6 * (1.0f - fTemp7) + fRec2[1] * fTemp7;
			float fTemp8 = fVec1[(IOTA0 - iSlow8) & 65535];
			float fTemp9 = ((fTemp8 > fRec3[1]) ? 0.0f : fConst4);
			fRec3[0] = fTemp8 * (1.0f - fTemp9) + fRec3[1] * fTemp9;
			float fTemp10 = fVec1[(IOTA0 - iSlow9) & 65535];
			float fTemp11 = ((fTemp10 > fRec4[1]) ? 0.0f : fConst4);
			fRec4[0] = fTemp10 * (1.0f - fTemp11) + fRec4[1] * fTemp11;
			float fTemp12 = ((fTemp1 > fRec5[1]) ? 0.0f : fConst4);
			fRec5[0] = fTemp1 * (1.0f - fTemp12) + fRec5[1] * fTemp12;
			int iTemp13 = 1103515245 * (iRec9[1] + 12345);
			iRec9[0] = 1103515245 * (iTemp13 + 12345);
			int iRec10 = iTemp13;
			float fTemp14 = fRec6[1] + fSlow15 * (4.656613e-10f * float(iRec9[0]) - fSlow14 * (fSlow11 * fRec6[1] + fSlow14 * (fSlow13 * fRec6[1] + fRec7[1])));
			fRec6[0] = 2.0f * fTemp14 - fRec6[1];
			fRec7[0] = 2.0f * (fRec7[1] + fSlow13 * fTemp14) - fRec7[1];
			float fRec8 = fSlow14 * fTemp14;
			output0[i0] = FAUSTFLOAT(fSlow16 * fRec8 * (fRec5[0] + fRec4[0] + fRec3[0] + fRec2[0] + fRec1[0] + fRec0[0]));
			float fTemp15 = fVec1[(IOTA0 - iSlow17) & 65535];
			float fTemp16 = ((fTemp15 > fRec11[1]) ? 0.0f : fSlow5);
			fRec11[0] = fTemp15 * (1.0f - fTemp16) + fRec11[1] * fTemp16;
			float fTemp17 = fVec1[(IOTA0 - iSlow18) & 65535];
			float fTemp18 = ((fTemp17 > fRec12[1]) ? 0.0f : fConst4);
			fRec12[0] = fTemp17 * (1.0f - fTemp18) + fRec12[1] * fTemp18;
			float fTemp19 = fVec1[(IOTA0 - iSlow19) & 65535];
			float fTemp20 = ((fTemp19 > fRec13[1]) ? 0.0f : fConst4);
			fRec13[0] = fTemp19 * (1.0f - fTemp20) + fRec13[1] * fTemp20;
			float fTemp21 = fVec1[(IOTA0 - iSlow20) & 65535];
			float fTemp22 = ((fTemp21 > fRec14[1]) ? 0.0f : fConst4);
			fRec14[0] = fTemp21 * (1.0f - fTemp22) + fRec14[1] * fTemp22;
			float fTemp23 = fVec1[(IOTA0 - iSlow21) & 65535];
			float fTemp24 = ((fTemp23 > fRec15[1]) ? 0.0f : fConst4);
			fRec15[0] = fTemp23 * (1.0f - fTemp24) + fRec15[1] * fTemp24;
			float fTemp25 = fVec1[(IOTA0 - iSlow22) & 65535];
			float fTemp26 = ((fTemp25 > fRec16[1]) ? 0.0f : fConst4);
			fRec16[0] = fTemp25 * (1.0f - fTemp26) + fRec16[1] * fTemp26;
			float fTemp27 = fRec17[1] + fSlow15 * (4.656613e-10f * float(iRec10) - fSlow14 * (fSlow11 * fRec17[1] + fSlow14 * (fSlow13 * fRec17[1] + fRec18[1])));
			fRec17[0] = 2.0f * fTemp27 - fRec17[1];
			fRec18[0] = 2.0f * (fRec18[1] + fSlow13 * fTemp27) - fRec18[1];
			float fRec19 = fSlow14 * fTemp27;
			output1[i0] = FAUSTFLOAT(fSlow16 * fRec19 * (fRec16[0] + fRec15[0] + fRec14[0] + fRec13[0] + fRec12[0] + fRec11[0]));
			fVec0[1] = fVec0[0];
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			iRec9[1] = iRec9[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
		}
	}
};
dsp* makeFd_clapwide()    { return new Fd_clapwide(); }

class Fd_hatmetal : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	int iRec6[2];
	int iRec7[2];
	float fConst3;
	int iRec8[2];
	int iRec9[2];
	float fConst4;
	int iRec10[2];
	int iRec11[2];
	float fConst5;
	int iRec12[2];
	int iRec13[2];
	float fConst6;
	int iRec14[2];
	int iRec15[2];
	float fConst7;
	int iRec16[2];
	int iRec17[2];
	float fRec4[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	FAUSTFLOAT fHslider2;
	float fConst8;
	float fRec18[2];
	FAUSTFLOAT fHslider3;
 public:
	Fd_hatmetal() {}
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
		fConst2 = 8.21f / fConst0;
		fConst3 = 6.79f / fConst0;
		fConst4 = 5.43f / fConst0;
		fConst5 = 4.16f / fConst0;
		fConst6 = 3.04f / fConst0;
		fConst7 = 2.0f / fConst0;
		fConst8 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(7e+03f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.06f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec6[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec7[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec8[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec9[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec10[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec11[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec12[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec13[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec14[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec15[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec16[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec17[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec4[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec0[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec1[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fVec1[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec18[l17] = 0.0f;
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
	virtual Fd_hatmetal* clone() {
		return new Fd_hatmetal();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cut", &fHslider0, FAUSTFLOAT(7e+03f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider2, FAUSTFLOAT(0.06f), FAUSTFLOAT(0.01f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00149f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.0f;
		float fSlow2 = float(fHslider1);
		float fSlow3 = fConst2 * fSlow2;
		float fSlow4 = 1.0737418e+09f * (fSlow3 - std::rint(fSlow3));
		float fSlow5 = std::floor(fSlow4);
		int iSlow6 = int(16777216.0f * (fSlow4 - fSlow5));
		int iSlow7 = int(fSlow5);
		float fSlow8 = fConst3 * fSlow2;
		float fSlow9 = 1.0737418e+09f * (fSlow8 - std::rint(fSlow8));
		float fSlow10 = std::floor(fSlow9);
		int iSlow11 = int(16777216.0f * (fSlow9 - fSlow10));
		int iSlow12 = int(fSlow10);
		float fSlow13 = fConst4 * fSlow2;
		float fSlow14 = 1.0737418e+09f * (fSlow13 - std::rint(fSlow13));
		float fSlow15 = std::floor(fSlow14);
		int iSlow16 = int(16777216.0f * (fSlow14 - fSlow15));
		int iSlow17 = int(fSlow15);
		float fSlow18 = fConst5 * fSlow2;
		float fSlow19 = 1.0737418e+09f * (fSlow18 - std::rint(fSlow18));
		float fSlow20 = std::floor(fSlow19);
		int iSlow21 = int(16777216.0f * (fSlow19 - fSlow20));
		int iSlow22 = int(fSlow20);
		float fSlow23 = fConst6 * fSlow2;
		float fSlow24 = 1.0737418e+09f * (fSlow23 - std::rint(fSlow23));
		float fSlow25 = std::floor(fSlow24);
		int iSlow26 = int(16777216.0f * (fSlow24 - fSlow25));
		int iSlow27 = int(fSlow25);
		float fSlow28 = fConst7 * fSlow2;
		float fSlow29 = 1.0737418e+09f * (fSlow28 - std::rint(fSlow28));
		float fSlow30 = std::floor(fSlow29);
		int iSlow31 = int(16777216.0f * (fSlow29 - fSlow30));
		int iSlow32 = int(fSlow30);
		float fSlow33 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 + 1.0f));
		float fSlow34 = 2.0f * fSlow0 * fSlow33;
		float fSlow35 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow36 = 2.0f * fSlow35;
		float fSlow37 = 2.0f * fSlow0;
		float fSlow38 = float(fButton0);
		float fSlow39 = float(fHslider2);
		int iSlow40 = std::fabs(fSlow39) < 1.1920929e-07f;
		float fSlow41 = ((iSlow40) ? 0.0f : std::exp(-(fConst8 / ((iSlow40) ? 1.0f : fSlow39))));
		float fSlow42 = 1.5f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow6 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow7 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = iSlow11 + iRec9[1];
			iRec8[0] = ((iTemp0) ? 0 : (iSlow12 + iRec8[1] + (iTemp2 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp0) ? 0 : iTemp2 & 16777215);
			int iTemp3 = iSlow16 + iRec11[1];
			iRec10[0] = ((iTemp0) ? 0 : (iSlow17 + iRec10[1] + (iTemp3 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp0) ? 0 : iTemp3 & 16777215);
			int iTemp4 = iSlow21 + iRec13[1];
			iRec12[0] = ((iTemp0) ? 0 : (iSlow22 + iRec12[1] + (iTemp4 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp0) ? 0 : iTemp4 & 16777215);
			int iTemp5 = iSlow26 + iRec15[1];
			iRec14[0] = ((iTemp0) ? 0 : (iSlow27 + iRec14[1] + (iTemp5 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp0) ? 0 : iTemp5 & 16777215);
			int iTemp6 = iSlow31 + iRec17[1];
			iRec16[0] = ((iTemp0) ? 0 : (iSlow32 + iRec16[1] + (iTemp6 >> 24)) & 1073741823);
			iRec17[0] = ((iTemp0) ? 0 : iTemp6 & 16777215);
			float fTemp7 = 0.4f * (1.0f - (float((5.9604645e-08f * float(iRec16[0] >> 6)) <= 0.5f) + float((5.9604645e-08f * float(iRec14[0] >> 6)) <= 0.5f)) - float((5.9604645e-08f * float(iRec12[0] >> 6)) <= 0.5f) + (1.0f - float((5.9604645e-08f * float(iRec10[0] >> 6)) <= 0.5f)) - float((5.9604645e-08f * float(iRec8[0] >> 6)) <= 0.5f) + (1.0f - float((5.9604645e-08f * float(iRec6[0] >> 6)) <= 0.5f))) + fRec4[1];
			fRec4[0] = fRec4[1] - fSlow34 * fTemp7;
			float fRec5 = -(fSlow33 * fTemp7);
			float fTemp8 = fRec5 - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow36 * fTemp8;
			float fTemp9 = fRec0[1] + fSlow35 * fTemp8;
			fRec1[0] = fRec1[1] + fSlow37 * fTemp9;
			float fRec2 = fTemp9;
			float fRec3 = fRec1[1] + fSlow0 * fTemp9;
			fVec1[0] = fSlow38;
			float fTemp10 = fSlow38 - fVec1[1];
			float fTemp11 = fTemp10 * float(fTemp10 > 0.0f);
			float fTemp12 = ((fTemp11 > fRec18[1]) ? 0.0f : fSlow41);
			fRec18[0] = fTemp11 * (1.0f - fTemp12) + fRec18[1] * fTemp12;
			output0[i0] = FAUSTFLOAT(fSlow42 * fRec18[0] * (fRec5 - (fRec3 + 1.0f * fRec2)));
			iVec0[1] = iVec0[0];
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
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fVec1[1] = fVec1[0];
			fRec18[1] = fRec18[0];
		}
	}
};
dsp* makeFd_hatmetal()    { return new Fd_hatmetal(); }

class Fd_hatair : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fVec1[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst1;
	FAUSTFLOAT fHslider3;
	int iRec4[2];
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider4;
 public:
	Fd_hatair() {}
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
		fConst1 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.001f);
		fHslider1 = FAUSTFLOAT(0.08f);
		fHslider2 = FAUSTFLOAT(7.5e+03f);
		fHslider3 = FAUSTFLOAT(2.0f);
		fHslider4 = FAUSTFLOAT(0.8f);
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
			iRec4[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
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
	virtual Fd_hatair* clone() {
		return new Fd_hatair();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cut", &fHslider2, FAUSTFLOAT(7.5e+03f), FAUSTFLOAT(2.5e+03f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(11.5f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Edge", &fHslider3, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0073f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider0, FAUSTFLOAT(0.001f), FAUSTFLOAT(0.0005f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.95e-05f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider1, FAUSTFLOAT(0.08f), FAUSTFLOAT(0.01f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00099f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow2 = 1.0f / fSlow1;
		float fSlow3 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider2), 1.5676547f)));
		float fSlow5 = 1.0f / float(fHslider3);
		float fSlow6 = std::max<float>(std::fabs(fSlow5), 1.0f);
		float fSlow7 = fSlow6 * fSlow4;
		float fSlow8 = 1.0f / fSlow6;
		float fSlow9 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 * (fSlow5 + fSlow4) + 1.0f));
		float fSlow10 = fSlow7 * fSlow9;
		float fSlow11 = 0.6f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			fVec1[0] = fTemp1;
			iRec0[0] = (iRec0[1] + (iRec0[1] > 0)) * (fTemp1 <= fVec1[1]) + (fTemp1 > fVec1[1]);
			float fTemp2 = float(iRec0[0]);
			iRec4[0] = 1103515245 * iRec4[1] + 12345;
			float fTemp3 = 4.656613e-10f * float(iRec4[0]) - fSlow8 * (fSlow5 * fRec1[1] + fSlow8 * (fSlow7 * fRec1[1] + fRec2[1]));
			float fTemp4 = fRec1[1] + fSlow10 * fTemp3;
			fRec1[0] = 2.0f * fTemp4 - fRec1[1];
			fRec2[0] = 2.0f * (fRec2[1] + fSlow7 * fTemp4) - fRec2[1];
			float fRec3 = fSlow9 * fTemp3;
			output0[i0] = FAUSTFLOAT(fSlow11 * fRec3 * std::max<float>(0.0f, std::min<float>(fSlow2 * fTemp2, fSlow3 * (fSlow1 - fTemp2) + 1.0f)));
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			iRec4[1] = iRec4[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFd_hatair()    { return new Fd_hatair(); }

/* link with : "" */
static float Fd_ride_faustpower2_f(float value) {
	return value * value;
}
class Fd_ride : public dsp {
 private:
	int iVec0[2];
	int iRec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	float fConst2;
	float fConst3;
	FAUSTFLOAT fHslider1;
	float fConst4;
	int iRec6[2];
	int iRec7[2];
	float fConst5;
	int iRec8[2];
	int iRec9[2];
	float fConst6;
	int iRec10[2];
	int iRec11[2];
	float fConst7;
	int iRec12[2];
	int iRec13[2];
	float fConst8;
	int iRec14[2];
	int iRec15[2];
	float fConst9;
	int iRec16[2];
	int iRec17[2];
	float fConst10;
	int iRec18[2];
	int iRec19[2];
	float fConst11;
	int iRec20[2];
	int iRec21[2];
	float fConst12;
	int iRec22[2];
	int iRec23[2];
	float fConst13;
	int iRec24[2];
	int iRec25[2];
	float fConst14;
	int iRec26[2];
	int iRec27[2];
	float fConst15;
	int iRec28[2];
	int iRec29[2];
	float fConst16;
	int iRec30[2];
	int iRec31[2];
	float fConst17;
	int iRec32[2];
	int iRec33[2];
	float fConst18;
	int iRec34[2];
	int iRec35[2];
	float fConst19;
	int iRec36[2];
	int iRec37[2];
	float fConst20;
	float fConst21;
	float fRec2[2];
	float fConst22;
	float fRec3[2];
	FAUSTFLOAT fHslider2;
	float fConst23;
	float fRec38[2];
	float fRec39[2];
	float fConst24;
	float fConst25;
	float fConst26;
	float fConst27;
	float fConst28;
	float fRec41[2];
	float fVec2[2];
	FAUSTFLOAT fHslider3;
	float fConst30;
	float fConst31;
	float fRec40[2];
	FAUSTFLOAT fHslider4;
 public:
	Fd_ride() {}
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
		fConst1 = std::exp(-(2.5e+02f / fConst0));
		fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(7853.9814f / fConst0, 1.5676547f)));
		fConst3 = fConst2 + 1.4142135f;
		fConst4 = 10.07f / fConst0;
		fConst5 = 11.69f / fConst0;
		fConst6 = 9.16f / fConst0;
		fConst7 = 10.32f / fConst0;
		fConst8 = 8.25f / fConst0;
		fConst9 = 8.95f / fConst0;
		fConst10 = 7.34f / fConst0;
		fConst11 = 7.58f / fConst0;
		fConst12 = 6.43f / fConst0;
		fConst13 = 6.21f / fConst0;
		fConst14 = 5.52f / fConst0;
		fConst15 = 4.84f / fConst0;
		fConst16 = 4.61f / fConst0;
		fConst17 = 3.47f / fConst0;
		fConst18 = 3.7f / fConst0;
		fConst19 = 2.1f / fConst0;
		fConst20 = fConst2 * std::min<float>(3.4028235e+38f, 1.0f / (fConst2 * fConst3 + 1.0f));
		fConst21 = 2.0f * fConst20;
		fConst22 = 2.0f * fConst2;
		fConst23 = 1.0f / fConst0;
		fConst24 = 16.65044f / fConst0;
		fConst25 = tanhf(3.4538777f / fConst0);
		fConst26 = Fd_ride_faustpower2_f(fConst25);
		fConst27 = 1.0f - fConst26;
		fConst28 = std::exp(-(2.5e+03f / fConst0));
		float fConst29 = Fd_ride_faustpower2_f(fConst25 + 1.0f);
		fConst30 = 11025.0f * (fConst29 / fConst0);
		fConst31 = 4.0f / fConst29;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(1.6f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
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
			iRec8[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec9[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec10[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec11[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec12[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec13[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec14[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec15[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec16[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec17[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec18[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec19[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec20[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec21[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec22[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec23[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec24[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			iRec25[l23] = 0;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			iRec26[l24] = 0;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec27[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec28[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			iRec29[l27] = 0;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			iRec30[l28] = 0;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			iRec31[l29] = 0;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			iRec32[l30] = 0;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			iRec33[l31] = 0;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			iRec34[l32] = 0;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			iRec35[l33] = 0;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			iRec36[l34] = 0;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			iRec37[l35] = 0;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec2[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec3[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec38[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec39[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec41[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fVec2[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec40[l42] = 0.0f;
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
	virtual Fd_ride* clone() {
		return new Fd_ride();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Wash", &fHslider2, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.2f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0058f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Bell", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Stick", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow3 = fConst4 * fSlow2;
		float fSlow4 = 1.0737418e+09f * (fSlow3 - std::rint(fSlow3));
		float fSlow5 = std::floor(fSlow4);
		int iSlow6 = int(16777216.0f * (fSlow4 - fSlow5));
		int iSlow7 = int(fSlow5);
		float fSlow8 = fConst5 * fSlow2;
		float fSlow9 = 1.0737418e+09f * (fSlow8 - std::rint(fSlow8));
		float fSlow10 = std::floor(fSlow9);
		int iSlow11 = int(16777216.0f * (fSlow9 - fSlow10));
		int iSlow12 = int(fSlow10);
		float fSlow13 = fConst6 * fSlow2;
		float fSlow14 = 1.0737418e+09f * (fSlow13 - std::rint(fSlow13));
		float fSlow15 = std::floor(fSlow14);
		int iSlow16 = int(16777216.0f * (fSlow14 - fSlow15));
		int iSlow17 = int(fSlow15);
		float fSlow18 = fConst7 * fSlow2;
		float fSlow19 = 1.0737418e+09f * (fSlow18 - std::rint(fSlow18));
		float fSlow20 = std::floor(fSlow19);
		int iSlow21 = int(16777216.0f * (fSlow19 - fSlow20));
		int iSlow22 = int(fSlow20);
		float fSlow23 = fConst8 * fSlow2;
		float fSlow24 = 1.0737418e+09f * (fSlow23 - std::rint(fSlow23));
		float fSlow25 = std::floor(fSlow24);
		int iSlow26 = int(16777216.0f * (fSlow24 - fSlow25));
		int iSlow27 = int(fSlow25);
		float fSlow28 = fConst9 * fSlow2;
		float fSlow29 = 1.0737418e+09f * (fSlow28 - std::rint(fSlow28));
		float fSlow30 = std::floor(fSlow29);
		int iSlow31 = int(16777216.0f * (fSlow29 - fSlow30));
		int iSlow32 = int(fSlow30);
		float fSlow33 = fConst10 * fSlow2;
		float fSlow34 = 1.0737418e+09f * (fSlow33 - std::rint(fSlow33));
		float fSlow35 = std::floor(fSlow34);
		int iSlow36 = int(16777216.0f * (fSlow34 - fSlow35));
		int iSlow37 = int(fSlow35);
		float fSlow38 = fConst11 * fSlow2;
		float fSlow39 = 1.0737418e+09f * (fSlow38 - std::rint(fSlow38));
		float fSlow40 = std::floor(fSlow39);
		int iSlow41 = int(16777216.0f * (fSlow39 - fSlow40));
		int iSlow42 = int(fSlow40);
		float fSlow43 = fConst12 * fSlow2;
		float fSlow44 = 1.0737418e+09f * (fSlow43 - std::rint(fSlow43));
		float fSlow45 = std::floor(fSlow44);
		int iSlow46 = int(16777216.0f * (fSlow44 - fSlow45));
		int iSlow47 = int(fSlow45);
		float fSlow48 = fConst13 * fSlow2;
		float fSlow49 = 1.0737418e+09f * (fSlow48 - std::rint(fSlow48));
		float fSlow50 = std::floor(fSlow49);
		int iSlow51 = int(16777216.0f * (fSlow49 - fSlow50));
		int iSlow52 = int(fSlow50);
		float fSlow53 = fConst14 * fSlow2;
		float fSlow54 = 1.0737418e+09f * (fSlow53 - std::rint(fSlow53));
		float fSlow55 = std::floor(fSlow54);
		int iSlow56 = int(16777216.0f * (fSlow54 - fSlow55));
		int iSlow57 = int(fSlow55);
		float fSlow58 = fConst15 * fSlow2;
		float fSlow59 = 1.0737418e+09f * (fSlow58 - std::rint(fSlow58));
		float fSlow60 = std::floor(fSlow59);
		int iSlow61 = int(16777216.0f * (fSlow59 - fSlow60));
		int iSlow62 = int(fSlow60);
		float fSlow63 = fConst16 * fSlow2;
		float fSlow64 = 1.0737418e+09f * (fSlow63 - std::rint(fSlow63));
		float fSlow65 = std::floor(fSlow64);
		int iSlow66 = int(16777216.0f * (fSlow64 - fSlow65));
		int iSlow67 = int(fSlow65);
		float fSlow68 = fConst17 * fSlow2;
		float fSlow69 = 1.0737418e+09f * (fSlow68 - std::rint(fSlow68));
		float fSlow70 = std::floor(fSlow69);
		int iSlow71 = int(16777216.0f * (fSlow69 - fSlow70));
		int iSlow72 = int(fSlow70);
		float fSlow73 = fConst18 * fSlow2;
		float fSlow74 = 1.0737418e+09f * (fSlow73 - std::rint(fSlow73));
		float fSlow75 = std::floor(fSlow74);
		int iSlow76 = int(16777216.0f * (fSlow74 - fSlow75));
		int iSlow77 = int(fSlow75);
		float fSlow78 = fConst19 * fSlow2;
		float fSlow79 = 1.0737418e+09f * (fSlow78 - std::rint(fSlow78));
		float fSlow80 = std::floor(fSlow79);
		int iSlow81 = int(16777216.0f * (fSlow79 - fSlow80));
		int iSlow82 = int(fSlow80);
		float fSlow83 = float(fHslider2);
		int iSlow84 = std::fabs(fSlow83) < 1.1920929e-07f;
		float fSlow85 = ((iSlow84) ? 0.0f : std::exp(-(fConst23 / ((iSlow84) ? 1.0f : fSlow83))));
		float fSlow86 = fConst26 + fConst27 * Fd_ride_faustpower2_f(std::sin(fConst24 * fSlow2));
		float fSlow87 = std::min<float>(fConst25 / fSlow86, 3.4028235e+38f) + 1.0f;
		float fSlow88 = std::min<float>(fConst30 * (float(fHslider3) / fSlow86), 3.4028235e+38f);
		float fSlow89 = std::min<float>(fConst31 * fSlow86, 3.4028235e+38f);
		float fSlow90 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			iRec0[0] = 1103515245 * iRec0[1] + 12345;
			float fTemp0 = float(iRec0[0]);
			fVec1[0] = fSlow0;
			float fTemp1 = fSlow0 - fVec1[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec1[1]) ? 0.0f : fConst1);
			fRec1[0] = fTemp2 * (1.0f - fTemp3) + fRec1[1] * fTemp3;
			int iTemp4 = 1 - iVec0[1];
			int iTemp5 = iSlow6 + iRec7[1];
			iRec6[0] = ((iTemp4) ? 0 : (iSlow7 + iRec6[1] + (iTemp5 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp4) ? 0 : iTemp5 & 16777215);
			float fTemp6 = 5.9604645e-08f * float(iRec6[0] >> 6);
			int iTemp7 = iSlow11 + iRec9[1];
			iRec8[0] = ((iTemp4) ? 0 : (iSlow12 + iRec8[1] + (iTemp7 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp4) ? 0 : iTemp7 & 16777215);
			float fTemp8 = 5.9604645e-08f * float(iRec8[0] >> 6) + 0.4f * std::sin(6.2831855f * (fTemp6 - std::floor(fTemp6)));
			int iTemp9 = iSlow16 + iRec11[1];
			iRec10[0] = ((iTemp4) ? 0 : (iSlow17 + iRec10[1] + (iTemp9 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp4) ? 0 : iTemp9 & 16777215);
			float fTemp10 = 5.9604645e-08f * float(iRec10[0] >> 6);
			int iTemp11 = iSlow21 + iRec13[1];
			iRec12[0] = ((iTemp4) ? 0 : (iSlow22 + iRec12[1] + (iTemp11 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp4) ? 0 : iTemp11 & 16777215);
			float fTemp12 = 5.9604645e-08f * float(iRec12[0] >> 6) + 0.4f * std::sin(6.2831855f * (fTemp10 - std::floor(fTemp10)));
			int iTemp13 = iSlow26 + iRec15[1];
			iRec14[0] = ((iTemp4) ? 0 : (iSlow27 + iRec14[1] + (iTemp13 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp4) ? 0 : iTemp13 & 16777215);
			float fTemp14 = 5.9604645e-08f * float(iRec14[0] >> 6);
			int iTemp15 = iSlow31 + iRec17[1];
			iRec16[0] = ((iTemp4) ? 0 : (iSlow32 + iRec16[1] + (iTemp15 >> 24)) & 1073741823);
			iRec17[0] = ((iTemp4) ? 0 : iTemp15 & 16777215);
			float fTemp16 = 5.9604645e-08f * float(iRec16[0] >> 6) + 0.4f * std::sin(6.2831855f * (fTemp14 - std::floor(fTemp14)));
			int iTemp17 = iSlow36 + iRec19[1];
			iRec18[0] = ((iTemp4) ? 0 : (iSlow37 + iRec18[1] + (iTemp17 >> 24)) & 1073741823);
			iRec19[0] = ((iTemp4) ? 0 : iTemp17 & 16777215);
			float fTemp18 = 5.9604645e-08f * float(iRec18[0] >> 6);
			int iTemp19 = iSlow41 + iRec21[1];
			iRec20[0] = ((iTemp4) ? 0 : (iSlow42 + iRec20[1] + (iTemp19 >> 24)) & 1073741823);
			iRec21[0] = ((iTemp4) ? 0 : iTemp19 & 16777215);
			float fTemp20 = 5.9604645e-08f * float(iRec20[0] >> 6) + 0.4f * std::sin(6.2831855f * (fTemp18 - std::floor(fTemp18)));
			int iTemp21 = iSlow46 + iRec23[1];
			iRec22[0] = ((iTemp4) ? 0 : (iSlow47 + iRec22[1] + (iTemp21 >> 24)) & 1073741823);
			iRec23[0] = ((iTemp4) ? 0 : iTemp21 & 16777215);
			float fTemp22 = 5.9604645e-08f * float(iRec22[0] >> 6);
			int iTemp23 = iSlow51 + iRec25[1];
			iRec24[0] = ((iTemp4) ? 0 : (iSlow52 + iRec24[1] + (iTemp23 >> 24)) & 1073741823);
			iRec25[0] = ((iTemp4) ? 0 : iTemp23 & 16777215);
			float fTemp24 = 5.9604645e-08f * float(iRec24[0] >> 6) + 0.4f * std::sin(6.2831855f * (fTemp22 - std::floor(fTemp22)));
			int iTemp25 = iSlow56 + iRec27[1];
			iRec26[0] = ((iTemp4) ? 0 : (iSlow57 + iRec26[1] + (iTemp25 >> 24)) & 1073741823);
			iRec27[0] = ((iTemp4) ? 0 : iTemp25 & 16777215);
			float fTemp26 = 5.9604645e-08f * float(iRec26[0] >> 6);
			int iTemp27 = iSlow61 + iRec29[1];
			iRec28[0] = ((iTemp4) ? 0 : (iSlow62 + iRec28[1] + (iTemp27 >> 24)) & 1073741823);
			iRec29[0] = ((iTemp4) ? 0 : iTemp27 & 16777215);
			float fTemp28 = 5.9604645e-08f * float(iRec28[0] >> 6) + 0.4f * std::sin(6.2831855f * (fTemp26 - std::floor(fTemp26)));
			int iTemp29 = iSlow66 + iRec31[1];
			iRec30[0] = ((iTemp4) ? 0 : (iSlow67 + iRec30[1] + (iTemp29 >> 24)) & 1073741823);
			iRec31[0] = ((iTemp4) ? 0 : iTemp29 & 16777215);
			float fTemp30 = 5.9604645e-08f * float(iRec30[0] >> 6);
			int iTemp31 = iSlow71 + iRec33[1];
			iRec32[0] = ((iTemp4) ? 0 : (iSlow72 + iRec32[1] + (iTemp31 >> 24)) & 1073741823);
			iRec33[0] = ((iTemp4) ? 0 : iTemp31 & 16777215);
			float fTemp32 = 5.9604645e-08f * float(iRec32[0] >> 6) + 0.4f * std::sin(6.2831855f * (fTemp30 - std::floor(fTemp30)));
			int iTemp33 = iSlow76 + iRec35[1];
			iRec34[0] = ((iTemp4) ? 0 : (iSlow77 + iRec34[1] + (iTemp33 >> 24)) & 1073741823);
			iRec35[0] = ((iTemp4) ? 0 : iTemp33 & 16777215);
			float fTemp34 = 5.9604645e-08f * float(iRec34[0] >> 6);
			int iTemp35 = iSlow81 + iRec37[1];
			iRec36[0] = ((iTemp4) ? 0 : (iSlow82 + iRec36[1] + (iTemp35 >> 24)) & 1073741823);
			iRec37[0] = ((iTemp4) ? 0 : iTemp35 & 16777215);
			float fTemp36 = 5.9604645e-08f * float(iRec36[0] >> 6) + 0.4f * std::sin(6.2831855f * (fTemp34 - std::floor(fTemp34)));
			float fTemp37 = 0.12f * (std::sin(6.2831855f * (fTemp36 - std::floor(fTemp36))) + std::sin(6.2831855f * (fTemp32 - std::floor(fTemp32))) + std::sin(6.2831855f * (fTemp28 - std::floor(fTemp28))) + std::sin(6.2831855f * (fTemp24 - std::floor(fTemp24))) + std::sin(6.2831855f * (fTemp20 - std::floor(fTemp20))) + std::sin(6.2831855f * (fTemp16 - std::floor(fTemp16))) + std::sin(6.2831855f * (fTemp12 - std::floor(fTemp12))) + std::sin(6.2831855f * (fTemp8 - std::floor(fTemp8))));
			float fTemp38 = fTemp37 - (fConst3 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fConst21 * fTemp38;
			float fTemp39 = fRec2[1] + fConst20 * fTemp38;
			fRec3[0] = fRec3[1] + fConst22 * fTemp39;
			float fRec4 = fTemp39;
			float fRec5 = fRec3[1] + fConst2 * fTemp39;
			float fTemp40 = ((fTemp2 > fRec38[1]) ? 0.0f : fSlow85);
			fRec38[0] = fTemp2 * (1.0f - fTemp40) + fRec38[1] * fTemp40;
			fRec39[0] = fRec39[1] + fRec40[1];
			float fTemp41 = ((fTemp2 > fRec41[1]) ? 0.0f : fConst28);
			fRec41[0] = fTemp2 * (1.0f - fTemp41) + fRec41[1] * fTemp41;
			float fTemp42 = fRec41[0] * (2.7939678e-10f * fTemp0 + 1.0f);
			fVec2[0] = fTemp42;
			fRec40[0] = fRec40[1] + fSlow89 * (fSlow88 * (fTemp42 + fVec2[1]) - (fRec39[1] + fSlow87 * fRec40[1]));
			output0[i0] = FAUSTFLOAT(fSlow90 * (fRec40[0] + fRec38[0] * (fTemp37 - (fRec5 + 1.4142135f * fRec4)) + fSlow1 * fRec1[0] * fTemp0));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			fVec1[1] = fVec1[0];
			fRec1[1] = fRec1[0];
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
			iRec18[1] = iRec18[0];
			iRec19[1] = iRec19[0];
			iRec20[1] = iRec20[0];
			iRec21[1] = iRec21[0];
			iRec22[1] = iRec22[0];
			iRec23[1] = iRec23[0];
			iRec24[1] = iRec24[0];
			iRec25[1] = iRec25[0];
			iRec26[1] = iRec26[0];
			iRec27[1] = iRec27[0];
			iRec28[1] = iRec28[0];
			iRec29[1] = iRec29[0];
			iRec30[1] = iRec30[0];
			iRec31[1] = iRec31[0];
			iRec32[1] = iRec32[0];
			iRec33[1] = iRec33[0];
			iRec34[1] = iRec34[0];
			iRec35[1] = iRec35[0];
			iRec36[1] = iRec36[0];
			iRec37[1] = iRec37[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
			fRec41[1] = fRec41[0];
			fVec2[1] = fVec2[0];
			fRec40[1] = fRec40[0];
		}
	}
};
dsp* makeFd_ride()    { return new Fd_ride(); }

class Fd_crash : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fRec3[2];
	float fConst2;
	FAUSTFLOAT fHslider2;
	float fConst3;
	int iRec6[2];
	int iRec7[2];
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
	int iRec18[2];
	FAUSTFLOAT fHslider3;
	float fRec4[2];
	float fRec1[2];
	FAUSTFLOAT fHslider4;
 public:
	Fd_crash() {}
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
		fConst2 = 3.1415927f / fConst0;
		fConst3 = 14.32f / fConst0;
		fConst4 = 12.09f / fConst0;
		fConst5 = 9.86f / fConst0;
		fConst6 = 7.63f / fConst0;
		fConst7 = 5.4f / fConst0;
		fConst8 = 3.17f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.3f);
		fHslider1 = FAUSTFLOAT(0.9f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(1.8e+03f);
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
			fRec3[l3] = 0.0f;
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
			iRec9[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec10[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec11[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec12[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec13[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec14[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec15[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec16[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec17[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec18[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec4[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec1[l18] = 0.0f;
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
	virtual Fd_crash* clone() {
		return new Fd_crash();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Low cut", &fHslider3, FAUSTFLOAT(1.8e+03f), FAUSTFLOAT(4e+02f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(7.6f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Fade", &fHslider1, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.1f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0039f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider0, FAUSTFLOAT(1.3f), FAUSTFLOAT(0.2f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0058f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		int iSlow2 = std::fabs(fSlow1) < 1.1920929e-07f;
		float fSlow3 = ((iSlow2) ? 0.0f : std::exp(-(fConst1 / ((iSlow2) ? 1.0f : fSlow1))));
		float fSlow4 = float(fHslider1);
		int iSlow5 = std::fabs(fSlow4) < 1.1920929e-07f;
		float fSlow6 = ((iSlow5) ? 0.0f : std::exp(-(fConst1 / ((iSlow5) ? 1.0f : fSlow4))));
		float fSlow7 = float(fHslider2);
		float fSlow8 = fConst3 * fSlow7;
		float fSlow9 = 1.0737418e+09f * (fSlow8 - std::rint(fSlow8));
		float fSlow10 = std::floor(fSlow9);
		int iSlow11 = int(16777216.0f * (fSlow9 - fSlow10));
		int iSlow12 = int(fSlow10);
		float fSlow13 = fConst4 * fSlow7;
		float fSlow14 = 1.0737418e+09f * (fSlow13 - std::rint(fSlow13));
		float fSlow15 = std::floor(fSlow14);
		int iSlow16 = int(16777216.0f * (fSlow14 - fSlow15));
		int iSlow17 = int(fSlow15);
		float fSlow18 = fConst5 * fSlow7;
		float fSlow19 = 1.0737418e+09f * (fSlow18 - std::rint(fSlow18));
		float fSlow20 = std::floor(fSlow19);
		int iSlow21 = int(16777216.0f * (fSlow19 - fSlow20));
		int iSlow22 = int(fSlow20);
		float fSlow23 = fConst6 * fSlow7;
		float fSlow24 = 1.0737418e+09f * (fSlow23 - std::rint(fSlow23));
		float fSlow25 = std::floor(fSlow24);
		int iSlow26 = int(16777216.0f * (fSlow24 - fSlow25));
		int iSlow27 = int(fSlow25);
		float fSlow28 = fConst7 * fSlow7;
		float fSlow29 = 1.0737418e+09f * (fSlow28 - std::rint(fSlow28));
		float fSlow30 = std::floor(fSlow29);
		int iSlow31 = int(16777216.0f * (fSlow29 - fSlow30));
		int iSlow32 = int(fSlow30);
		float fSlow33 = fConst8 * fSlow7;
		float fSlow34 = 1.0737418e+09f * (fSlow33 - std::rint(fSlow33));
		float fSlow35 = std::floor(fSlow34);
		int iSlow36 = int(16777216.0f * (fSlow34 - fSlow35));
		int iSlow37 = int(fSlow35);
		float fSlow38 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider3), 1.5676547f)));
		float fSlow39 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow38 + 1.0f));
		float fSlow40 = 2.0f * fSlow38 * fSlow39;
		float fSlow41 = 0.5f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec1[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? 0.0f : fSlow3);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			float fTemp3 = ((fTemp1 > fRec3[1]) ? 0.0f : fSlow6);
			fRec3[0] = fTemp1 * (1.0f - fTemp3) + fRec3[1] * fTemp3;
			float fTemp4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (1.5e+04f * fRec3[0] + 1.5e+03f), 1.5676547f)));
			int iTemp5 = 1 - iVec0[1];
			int iTemp6 = iSlow11 + iRec7[1];
			iRec6[0] = ((iTemp5) ? 0 : (iSlow12 + iRec6[1] + (iTemp6 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp5) ? 0 : iTemp6 & 16777215);
			int iTemp7 = iSlow16 + iRec9[1];
			iRec8[0] = ((iTemp5) ? 0 : (iSlow17 + iRec8[1] + (iTemp7 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp5) ? 0 : iTemp7 & 16777215);
			int iTemp8 = iSlow21 + iRec11[1];
			iRec10[0] = ((iTemp5) ? 0 : (iSlow22 + iRec10[1] + (iTemp8 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp5) ? 0 : iTemp8 & 16777215);
			int iTemp9 = iSlow26 + iRec13[1];
			iRec12[0] = ((iTemp5) ? 0 : (iSlow27 + iRec12[1] + (iTemp9 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp5) ? 0 : iTemp9 & 16777215);
			int iTemp10 = iSlow31 + iRec15[1];
			iRec14[0] = ((iTemp5) ? 0 : (iSlow32 + iRec14[1] + (iTemp10 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp5) ? 0 : iTemp10 & 16777215);
			int iTemp11 = iSlow36 + iRec17[1];
			iRec16[0] = ((iTemp5) ? 0 : (iSlow37 + iRec16[1] + (iTemp11 >> 24)) & 1073741823);
			iRec17[0] = ((iTemp5) ? 0 : iTemp11 & 16777215);
			iRec18[0] = 1103515245 * iRec18[1] + 12345;
			float fTemp12 = 4.656613e-10f * float(iRec18[0]) - (0.6f * (1.0f - (float((5.9604645e-08f * float(iRec16[0] >> 6)) <= 0.5f) + float((5.9604645e-08f * float(iRec14[0] >> 6)) <= 0.5f)) - float((5.9604645e-08f * float(iRec12[0] >> 6)) <= 0.5f) + (1.0f - float((5.9604645e-08f * float(iRec10[0] >> 6)) <= 0.5f)) - float((5.9604645e-08f * float(iRec8[0] >> 6)) <= 0.5f) + (1.0f - float((5.9604645e-08f * float(iRec6[0] >> 6)) <= 0.5f))) + fRec4[1]);
			fRec4[0] = fRec4[1] + fSlow40 * fTemp12;
			float fRec5 = fSlow39 * fTemp12;
			float fTemp13 = fTemp4 * (fRec5 - fRec1[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp4 + 1.0f));
			fRec1[0] = fRec1[1] + 2.0f * fTemp13;
			float fRec2 = fRec1[1] + fTemp13;
			output0[i0] = FAUSTFLOAT(fSlow41 * fRec2 * fRec0[0]);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			fRec0[1] = fRec0[0];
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
			iRec18[1] = iRec18[0];
			fRec4[1] = fRec4[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFd_crash()    { return new Fd_crash(); }

class Fd_tomsweepSIG0 {
  private:
	int iVec2[2];
	int iRec3[2];
  public:
	int getNumInputsFd_tomsweepSIG0() {
		return 0;
	}
	int getNumOutputsFd_tomsweepSIG0() {
		return 1;
	}
	void instanceInitFd_tomsweepSIG0(int sample_rate) {
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iVec2[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec3[l6] = 0;
		}
	}
	void fillFd_tomsweepSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec3[0] = (iVec2[1] + iRec3[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec3[0]));
			iVec2[1] = iVec2[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Fd_tomsweepSIG0* newFd_tomsweepSIG0() { return (Fd_tomsweepSIG0*)new Fd_tomsweepSIG0(); }
static void deleteFd_tomsweepSIG0(Fd_tomsweepSIG0* dsp) { delete dsp; }
static float ftbl0Fd_tomsweepSIG0[65536];
class Fd_tomsweep : public dsp {
 private:
	int iVec0[2];
	int iRec1[2];
	float fRec0[4];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int fSampleRate;
	float fConst1;
	float fRec2[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fRec6[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	int iRec4[2];
	int iRec5[2];
	FAUSTFLOAT fHslider4;
	float fRec7[2];
	FAUSTFLOAT fHslider5;
 public:
	Fd_tomsweep() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fd_tomsweepSIG0* sig0 = newFd_tomsweepSIG0();
		sig0->instanceInitFd_tomsweepSIG0(sample_rate);
		sig0->fillFd_tomsweepSIG0(65536, ftbl0Fd_tomsweepSIG0);
		deleteFd_tomsweepSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = std::exp(-(5e+01f / fConst0));
		fConst2 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(0.09f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(0.3f);
		fHslider5 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 4; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec2[l4] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec6[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec4[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec5[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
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
	virtual Fd_tomsweep* clone() {
		return new Fd_tomsweep();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Fall", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Fall time", &fHslider1, FAUSTFLOAT(0.09f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00059f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider4, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00195f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Skin", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		float fSlow2 = float(fHslider1);
		int iSlow3 = std::fabs(fSlow2) < 1.1920929e-07f;
		float fSlow4 = ((iSlow3) ? 0.0f : std::exp(-(fConst2 / ((iSlow3) ? 1.0f : fSlow2))));
		float fSlow5 = float(fHslider2);
		float fSlow6 = fConst2 * float(fHslider3);
		float fSlow7 = float(fHslider4);
		int iSlow8 = std::fabs(fSlow7) < 1.1920929e-07f;
		float fSlow9 = ((iSlow8) ? 0.0f : std::exp(-(fConst2 / ((iSlow8) ? 1.0f : fSlow7))));
		float fSlow10 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			iRec1[0] = 1103515245 * iRec1[1] + 12345;
			fRec0[0] = 0.5221894f * fRec0[3] + 4.656613e-10f * float(iRec1[0]) + 2.494956f * fRec0[1] - 2.0172658f * fRec0[2];
			fVec1[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec1[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec2[1]) ? 0.0f : fConst1);
			fRec2[0] = fTemp1 * (1.0f - fTemp2) + fRec2[1] * fTemp2;
			int iTemp3 = 1 - iVec0[1];
			float fTemp4 = ((fTemp1 > fRec6[1]) ? 0.0f : fSlow4);
			fRec6[0] = fTemp1 * (1.0f - fTemp4) + fRec6[1] * fTemp4;
			float fTemp5 = fSlow6 * (fSlow5 * fRec6[0] + 1.0f);
			float fTemp6 = 1.0737418e+09f * (fTemp5 - std::rint(fTemp5));
			float fTemp7 = std::floor(fTemp6);
			int iTemp8 = iRec5[1] + int(16777216.0f * (fTemp6 - fTemp7));
			iRec4[0] = ((iTemp3) ? 0 : (iRec4[1] + int(fTemp7) + (iTemp8 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp3) ? 0 : iTemp8 & 16777215);
			float fTemp9 = ((fTemp1 > fRec7[1]) ? 0.0f : fSlow9);
			fRec7[0] = fTemp1 * (1.0f - fTemp9) + fRec7[1] * fTemp9;
			output0[i0] = FAUSTFLOAT(fSlow10 * (fRec7[0] * ftbl0Fd_tomsweepSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec4[0] >> 6)), 65535))] + fSlow1 * fRec2[0] * (0.049922034f * fRec0[0] + 0.0506127f * fRec0[2] - (0.095993534f * fRec0[1] + 0.004408786f * fRec0[3]))));
			iVec0[1] = iVec0[0];
			iRec1[1] = iRec1[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec0[j0] = fRec0[j0 - 1];
			}
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			fRec6[1] = fRec6[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			fRec7[1] = fRec7[0];
		}
	}
};
dsp* makeFd_tomsweep()    { return new Fd_tomsweep(); }

/* link with : "" */
static float Fd_tomskin_faustpower2_f(float value) {
	return value * value;
}
class Fd_tomskin : public dsp {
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
	float fRec14[2];
	float fRec15[2];
	float fRec16[2];
	float fRec17[2];
	FAUSTFLOAT fHslider4;
 public:
	Fd_tomskin() {}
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
		fHslider1 = FAUSTFLOAT(0.9f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(0.8f);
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
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec12[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec13[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec14[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec15[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec16[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec17[l19] = 0.0f;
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
	virtual Fd_tomskin* clone() {
		return new Fd_tomskin();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Hardness", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Mellow", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.1f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0029f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.1f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0039f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 3.5f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = tanhf(fConst3 / (0.125f * fSlow2 * float(fSlow1 < fConst1) + 0.0001f));
		float fSlow4 = Fd_tomskin_faustpower2_f(fSlow3);
		float fSlow5 = fSlow4 + (1.0f - fSlow4) * Fd_tomskin_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow1)));
		float fSlow6 = std::min<float>(fSlow3 / fSlow5, 3.4028235e+38f) + 1.0f;
		float fSlow7 = float(fButton0);
		float fSlow8 = 0.003f * (1.0f - float(fHslider2)) + 0.0004f;
		int iSlow9 = std::fabs(fSlow8) < 1.1920929e-07f;
		float fSlow10 = ((iSlow9) ? 0.0f : std::exp(-(fConst4 / ((iSlow9) ? 1.0f : fSlow8))));
		float fSlow11 = float(fHslider3);
		float fSlow12 = Fd_tomskin_faustpower2_f(fSlow3 + 1.0f);
		float fSlow13 = std::min<float>(fConst5 * (fSlow12 / (fSlow5 * (7.0f * fSlow11 + 1.0f))), 3.4028235e+38f);
		float fSlow14 = std::min<float>(4.0f * (fSlow5 / fSlow12), 3.4028235e+38f);
		float fSlow15 = 3.155f * fSlow0;
		float fSlow16 = tanhf(fConst3 / (0.14285715f * fSlow2 * float(fSlow15 < fConst1) + 0.0001f));
		float fSlow17 = Fd_tomskin_faustpower2_f(fSlow16);
		float fSlow18 = fSlow17 + (1.0f - fSlow17) * Fd_tomskin_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow15)));
		float fSlow19 = std::min<float>(fSlow16 / fSlow18, 3.4028235e+38f) + 1.0f;
		float fSlow20 = Fd_tomskin_faustpower2_f(fSlow16 + 1.0f);
		float fSlow21 = std::min<float>(fConst5 * (fSlow20 / (fSlow18 * (6.0f * fSlow11 + 1.0f))), 3.4028235e+38f);
		float fSlow22 = std::min<float>(4.0f * (fSlow18 / fSlow20), 3.4028235e+38f);
		float fSlow23 = 2.917f * fSlow0;
		float fSlow24 = tanhf(fConst3 / (0.16666667f * fSlow2 * float(fSlow23 < fConst1) + 0.0001f));
		float fSlow25 = Fd_tomskin_faustpower2_f(fSlow24);
		float fSlow26 = fSlow25 + (1.0f - fSlow25) * Fd_tomskin_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow23)));
		float fSlow27 = std::min<float>(fSlow24 / fSlow26, 3.4028235e+38f) + 1.0f;
		float fSlow28 = Fd_tomskin_faustpower2_f(fSlow24 + 1.0f);
		float fSlow29 = std::min<float>(fConst5 * (fSlow28 / (fSlow26 * (5.0f * fSlow11 + 1.0f))), 3.4028235e+38f);
		float fSlow30 = std::min<float>(4.0f * (fSlow26 / fSlow28), 3.4028235e+38f);
		float fSlow31 = 2.653f * fSlow0;
		float fSlow32 = tanhf(fConst3 / (0.2f * fSlow2 * float(fSlow31 < fConst1) + 0.0001f));
		float fSlow33 = Fd_tomskin_faustpower2_f(fSlow32);
		float fSlow34 = fSlow33 + (1.0f - fSlow33) * Fd_tomskin_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow31)));
		float fSlow35 = std::min<float>(fSlow32 / fSlow34, 3.4028235e+38f) + 1.0f;
		float fSlow36 = Fd_tomskin_faustpower2_f(fSlow32 + 1.0f);
		float fSlow37 = std::min<float>(fConst5 * (fSlow36 / (fSlow34 * (4.0f * fSlow11 + 1.0f))), 3.4028235e+38f);
		float fSlow38 = std::min<float>(4.0f * (fSlow34 / fSlow36), 3.4028235e+38f);
		float fSlow39 = 2.295f * fSlow0;
		float fSlow40 = tanhf(fConst3 / (0.25f * fSlow2 * float(fSlow39 < fConst1) + 0.0001f));
		float fSlow41 = Fd_tomskin_faustpower2_f(fSlow40);
		float fSlow42 = fSlow41 + (1.0f - fSlow41) * Fd_tomskin_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow39)));
		float fSlow43 = std::min<float>(fSlow40 / fSlow42, 3.4028235e+38f) + 1.0f;
		float fSlow44 = Fd_tomskin_faustpower2_f(fSlow40 + 1.0f);
		float fSlow45 = std::min<float>(fConst5 * (fSlow44 / (fSlow42 * (3.0f * fSlow11 + 1.0f))), 3.4028235e+38f);
		float fSlow46 = std::min<float>(4.0f * (fSlow42 / fSlow44), 3.4028235e+38f);
		float fSlow47 = 2.135f * fSlow0;
		float fSlow48 = tanhf(fConst3 / (0.33333334f * fSlow2 * float(fSlow47 < fConst1) + 0.0001f));
		float fSlow49 = Fd_tomskin_faustpower2_f(fSlow48);
		float fSlow50 = fSlow49 + (1.0f - fSlow49) * Fd_tomskin_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow47)));
		float fSlow51 = std::min<float>(fSlow48 / fSlow50, 3.4028235e+38f) + 1.0f;
		float fSlow52 = Fd_tomskin_faustpower2_f(fSlow48 + 1.0f);
		float fSlow53 = std::min<float>(fConst5 * (fSlow52 / (fSlow50 * (2.0f * fSlow11 + 1.0f))), 3.4028235e+38f);
		float fSlow54 = std::min<float>(4.0f * (fSlow50 / fSlow52), 3.4028235e+38f);
		float fSlow55 = 1.593f * fSlow0;
		float fSlow56 = tanhf(fConst3 / (0.5f * fSlow2 * float(fSlow55 < fConst1) + 0.0001f));
		float fSlow57 = Fd_tomskin_faustpower2_f(fSlow56);
		float fSlow58 = fSlow57 + (1.0f - fSlow57) * Fd_tomskin_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow55)));
		float fSlow59 = std::min<float>(fSlow56 / fSlow58, 3.4028235e+38f) + 1.0f;
		float fSlow60 = Fd_tomskin_faustpower2_f(fSlow56 + 1.0f);
		float fSlow61 = std::min<float>(fConst5 * (fSlow60 / (fSlow58 * (fSlow11 + 1.0f))), 3.4028235e+38f);
		float fSlow62 = std::min<float>(4.0f * (fSlow58 / fSlow60), 3.4028235e+38f);
		float fSlow63 = tanhf(fConst3 / (fSlow2 * float(fSlow0 < fConst1) + 0.0001f));
		float fSlow64 = Fd_tomskin_faustpower2_f(fSlow63);
		float fSlow65 = fSlow64 + (1.0f - fSlow64) * Fd_tomskin_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow0)));
		float fSlow66 = std::min<float>(fSlow63 / fSlow65, 3.4028235e+38f) + 1.0f;
		float fSlow67 = Fd_tomskin_faustpower2_f(fSlow63 + 1.0f);
		float fSlow68 = std::min<float>(fConst5 * (fSlow67 / fSlow65), 3.4028235e+38f);
		float fSlow69 = std::min<float>(4.0f * (fSlow65 / fSlow67), 3.4028235e+38f);
		float fSlow70 = 1.5f * float(fHslider4);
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
			fRec1[0] = fRec1[1] + fSlow14 * (fSlow13 * fTemp4 - (fRec0[1] + fSlow6 * fRec1[1]));
			fRec4[0] = fRec4[1] + fRec5[1];
			fRec5[0] = fRec5[1] + fSlow22 * (fSlow21 * fTemp4 - (fRec4[1] + fSlow19 * fRec5[1]));
			fRec6[0] = fRec6[1] + fRec7[1];
			fRec7[0] = fRec7[1] + fSlow30 * (fSlow29 * fTemp4 - (fRec6[1] + fSlow27 * fRec7[1]));
			fRec8[0] = fRec8[1] + fRec9[1];
			fRec9[0] = fRec9[1] + fSlow38 * (fSlow37 * fTemp4 - (fRec8[1] + fSlow35 * fRec9[1]));
			fRec10[0] = fRec10[1] + fRec11[1];
			fRec11[0] = fRec11[1] + fSlow46 * (fSlow45 * fTemp4 - (fRec10[1] + fSlow43 * fRec11[1]));
			fRec12[0] = fRec12[1] + fRec13[1];
			fRec13[0] = fRec13[1] + fSlow54 * (fSlow53 * fTemp4 - (fRec12[1] + fSlow51 * fRec13[1]));
			fRec14[0] = fRec14[1] + fRec15[1];
			fRec15[0] = fRec15[1] + fSlow62 * (fSlow61 * fTemp4 - (fRec14[1] + fSlow59 * fRec15[1]));
			fRec16[0] = fRec16[1] + fRec17[1];
			fRec17[0] = fRec17[1] + fSlow69 * (fSlow68 * fTemp4 - (fRec16[1] + fSlow66 * fRec17[1]));
			output0[i0] = FAUSTFLOAT(fSlow70 * (fRec17[0] + fRec15[0] + fRec13[0] + fRec11[0] + fRec9[0] + fRec7[0] + fRec5[0] + fRec1[0]));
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
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
		}
	}
};
dsp* makeFd_tomskin()    { return new Fd_tomskin(); }

/* link with : "" */
static float Fd_conga_faustpower2_f(float value) {
	return value * value;
}
static float Fd_conga_faustpower5_f(float value) {
	return value * value * value * value * value;
}
static float Fd_conga_faustpower4_f(float value) {
	return value * value * value * value;
}
static float Fd_conga_faustpower3_f(float value) {
	return value * value * value;
}
class Fd_conga : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	float fConst2;
	int iRec4[2];
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fRec5[2];
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider3;
	float fConst5;
	float fConst6;
	float fRec7[2];
	float fVec1[2];
	float fConst7;
	float fRec6[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	float fRec11[2];
	float fRec12[2];
	float fRec13[2];
	float fRec14[2];
	float fRec15[2];
 public:
	Fd_conga() {}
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
		fConst1 = std::exp(-(83.333336f / fConst0));
		fConst2 = 21.991148f / fConst0;
		fConst3 = 0.45f * fConst0;
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 3.4538777f / fConst0;
		fConst6 = 1.0f / fConst0;
		fConst7 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(0.45f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec4[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec1[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec6[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec8[l9] = 0.0f;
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
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec13[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec14[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec15[l16] = 0.0f;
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
	virtual Fd_conga* clone() {
		return new Fd_conga();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00195f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Slap", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * fSlow1, 1.5676547f)));
		float fSlow3 = -0.6666667f - fSlow2;
		float fSlow4 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 * (fSlow2 + 0.6666667f) + 1.0f));
		float fSlow5 = float(fHslider2);
		float fSlow6 = Fd_conga_faustpower2_f(fSlow5);
		float fSlow7 = fSlow6 * float(fHslider1);
		float fSlow8 = 3.4f * fSlow1;
		float fSlow9 = float(fHslider3);
		float fSlow10 = tanhf(fConst5 / (0.23809524f * fSlow9 * float(fSlow8 < fConst3) + 0.0001f));
		float fSlow11 = Fd_conga_faustpower2_f(fSlow10);
		float fSlow12 = fSlow11 + (1.0f - fSlow11) * Fd_conga_faustpower2_f(std::sin(fConst4 * std::min<float>(fConst3, fSlow8)));
		float fSlow13 = std::min<float>(fSlow10 / fSlow12, 3.4028235e+38f) + 1.0f;
		float fSlow14 = 0.003f * (1.0f - fSlow5) + 0.0004f;
		int iSlow15 = std::fabs(fSlow14) < 1.1920929e-07f;
		float fSlow16 = ((iSlow15) ? 0.0f : std::exp(-(fConst6 / ((iSlow15) ? 1.0f : fSlow14))));
		float fSlow17 = Fd_conga_faustpower2_f(fSlow10 + 1.0f);
		float fSlow18 = std::min<float>(fConst7 * (Fd_conga_faustpower5_f(fSlow5) * fSlow17 / fSlow12), 3.4028235e+38f);
		float fSlow19 = std::min<float>(4.0f * (fSlow12 / fSlow17), 3.4028235e+38f);
		float fSlow20 = 2.7f * fSlow1;
		float fSlow21 = tanhf(fConst5 / (0.29411766f * fSlow9 * float(fSlow20 < fConst3) + 0.0001f));
		float fSlow22 = Fd_conga_faustpower2_f(fSlow21);
		float fSlow23 = fSlow22 + (1.0f - fSlow22) * Fd_conga_faustpower2_f(std::sin(fConst4 * std::min<float>(fConst3, fSlow20)));
		float fSlow24 = std::min<float>(fSlow21 / fSlow23, 3.4028235e+38f) + 1.0f;
		float fSlow25 = Fd_conga_faustpower2_f(fSlow21 + 1.0f);
		float fSlow26 = std::min<float>(fConst7 * (Fd_conga_faustpower4_f(fSlow5) * fSlow25 / fSlow23), 3.4028235e+38f);
		float fSlow27 = std::min<float>(4.0f * (fSlow23 / fSlow25), 3.4028235e+38f);
		float fSlow28 = 2.14f * fSlow1;
		float fSlow29 = tanhf(fConst5 / (0.3846154f * fSlow9 * float(fSlow28 < fConst3) + 0.0001f));
		float fSlow30 = Fd_conga_faustpower2_f(fSlow29);
		float fSlow31 = fSlow30 + (1.0f - fSlow30) * Fd_conga_faustpower2_f(std::sin(fConst4 * std::min<float>(fConst3, fSlow28)));
		float fSlow32 = std::min<float>(fSlow29 / fSlow31, 3.4028235e+38f) + 1.0f;
		float fSlow33 = Fd_conga_faustpower2_f(fSlow29 + 1.0f);
		float fSlow34 = std::min<float>(fConst7 * (Fd_conga_faustpower3_f(fSlow5) * fSlow33 / fSlow31), 3.4028235e+38f);
		float fSlow35 = std::min<float>(4.0f * (fSlow31 / fSlow33), 3.4028235e+38f);
		float fSlow36 = 1.6f * fSlow1;
		float fSlow37 = tanhf(fConst5 / (0.5555556f * fSlow9 * float(fSlow36 < fConst3) + 0.0001f));
		float fSlow38 = Fd_conga_faustpower2_f(fSlow37);
		float fSlow39 = fSlow38 + (1.0f - fSlow38) * Fd_conga_faustpower2_f(std::sin(fConst4 * std::min<float>(fConst3, fSlow36)));
		float fSlow40 = std::min<float>(fSlow37 / fSlow39, 3.4028235e+38f) + 1.0f;
		float fSlow41 = Fd_conga_faustpower2_f(fSlow37 + 1.0f);
		float fSlow42 = std::min<float>(fConst7 * (fSlow6 * fSlow41 / fSlow39), 3.4028235e+38f);
		float fSlow43 = std::min<float>(4.0f * (fSlow39 / fSlow41), 3.4028235e+38f);
		float fSlow44 = tanhf(fConst5 / (fSlow9 * float(fSlow1 < fConst3) + 0.0001f));
		float fSlow45 = Fd_conga_faustpower2_f(fSlow44);
		float fSlow46 = fSlow45 + (1.0f - fSlow45) * Fd_conga_faustpower2_f(std::sin(fConst4 * std::min<float>(fConst3, fSlow1)));
		float fSlow47 = std::min<float>(fSlow44 / fSlow46, 3.4028235e+38f) + 1.0f;
		float fSlow48 = Fd_conga_faustpower2_f(fSlow44 + 1.0f);
		float fSlow49 = std::min<float>(fConst7 * (fSlow5 * fSlow48 / fSlow46), 3.4028235e+38f);
		float fSlow50 = std::min<float>(4.0f * (fSlow46 / fSlow48), 3.4028235e+38f);
		float fSlow51 = 1.4f * fSlow5;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? 0.0f : fConst1);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			iRec4[0] = 1103515245 * iRec4[1] + 12345;
			float fTemp3 = float(iRec4[0]);
			float fTemp4 = fRec1[1] + fSlow4 * (4.656613e-10f * fTemp3 + fSlow3 * fRec1[1] - fRec2[1]);
			fRec1[0] = 2.0f * fTemp4 - fRec1[1];
			fRec2[0] = 2.0f * (fRec2[1] + fSlow2 * fTemp4) - fRec2[1];
			float fRec3 = fTemp4;
			fRec5[0] = fRec5[1] + fRec6[1];
			float fTemp5 = ((fTemp1 > fRec7[1]) ? 0.0f : fSlow16);
			fRec7[0] = fTemp1 * (1.0f - fTemp5) + fRec7[1] * fTemp5;
			float fTemp6 = fRec7[0] * (2.7939678e-10f * fTemp3 + 1.0f);
			fVec1[0] = fTemp6;
			float fTemp7 = fTemp6 + fVec1[1];
			fRec6[0] = fRec6[1] + fSlow19 * (fSlow18 * fTemp7 - (fRec5[1] + fSlow13 * fRec6[1]));
			fRec8[0] = fRec8[1] + fRec9[1];
			fRec9[0] = fRec9[1] + fSlow27 * (fSlow26 * fTemp7 - (fRec8[1] + fSlow24 * fRec9[1]));
			fRec10[0] = fRec10[1] + fRec11[1];
			fRec11[0] = fRec11[1] + fSlow35 * (fSlow34 * fTemp7 - (fRec10[1] + fSlow32 * fRec11[1]));
			fRec12[0] = fRec12[1] + fRec13[1];
			fRec13[0] = fRec13[1] + fSlow43 * (fSlow42 * fTemp7 - (fRec12[1] + fSlow40 * fRec13[1]));
			fRec14[0] = fRec14[1] + fRec15[1];
			fRec15[0] = fRec15[1] + fSlow50 * (fSlow49 * fTemp7 - (fRec14[1] + fSlow47 * fRec15[1]));
			output0[i0] = FAUSTFLOAT(fSlow51 * (fRec15[0] + fRec13[0] + fRec11[0] + fRec9[0] + fRec6[0] + fSlow7 * fRec3 * fRec0[0]));
			fVec0[1] = fVec0[0];
			fRec0[1] = fRec0[0];
			iRec4[1] = iRec4[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec5[1] = fRec5[0];
			fRec7[1] = fRec7[0];
			fVec1[1] = fVec1[0];
			fRec6[1] = fRec6[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
		}
	}
};
dsp* makeFd_conga()    { return new Fd_conga(); }

class Fd_tabla : public dsp {
 private:
	int iVec0[2];
	int iRec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst2;
	int iRec2[2];
	int iRec3[2];
	float fConst3;
	float fRec4[2];
	float fConst4;
	int iRec5[2];
	int iRec6[2];
	float fConst5;
	float fRec7[2];
	FAUSTFLOAT fHslider2;
	float fConst6;
	float fRec10[2];
	FAUSTFLOAT fHslider3;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider4;
	float fRec11[2];
	FAUSTFLOAT fHslider5;
 public:
	Fd_tabla() {}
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
		fConst1 = std::exp(-(333.33334f / fConst0));
		fConst2 = 3.02f / fConst0;
		fConst3 = std::exp(-(16.666666f / fConst0));
		fConst4 = 2.01f / fConst0;
		fConst5 = std::exp(-(8.333333f / fConst0));
		fConst6 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.12f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(0.5f);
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
			fVec1[l2] = 0.0f;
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
			fRec7[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec10[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec8[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec9[l12] = 0;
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
	virtual Fd_tabla* clone() {
		return new Fd_tabla();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Press", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(-0.4f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0019f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Press time", &fHslider2, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00058f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider4, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00195f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Finger", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = 4.656613e-10f * float(fHslider0);
		float fSlow2 = float(fHslider1);
		float fSlow3 = fConst2 * fSlow2;
		float fSlow4 = 1.0737418e+09f * (fSlow3 - std::rint(fSlow3));
		float fSlow5 = std::floor(fSlow4);
		int iSlow6 = int(16777216.0f * (fSlow4 - fSlow5));
		int iSlow7 = int(fSlow5);
		float fSlow8 = fConst4 * fSlow2;
		float fSlow9 = 1.0737418e+09f * (fSlow8 - std::rint(fSlow8));
		float fSlow10 = std::floor(fSlow9);
		int iSlow11 = int(16777216.0f * (fSlow9 - fSlow10));
		int iSlow12 = int(fSlow10);
		float fSlow13 = float(fHslider2);
		int iSlow14 = std::fabs(fSlow13) < 1.1920929e-07f;
		float fSlow15 = ((iSlow14) ? 0.0f : std::exp(-(fConst6 / ((iSlow14) ? 1.0f : fSlow13))));
		float fSlow16 = float(fHslider3);
		float fSlow17 = fConst6 * fSlow2;
		float fSlow18 = float(fHslider4);
		int iSlow19 = std::fabs(fSlow18) < 1.1920929e-07f;
		float fSlow20 = ((iSlow19) ? 0.0f : std::exp(-(fConst6 / ((iSlow19) ? 1.0f : fSlow18))));
		float fSlow21 = 0.7f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			iRec0[0] = 1103515245 * iRec0[1] + 12345;
			fVec1[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec1[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec1[1]) ? 0.0f : fConst1);
			fRec1[0] = fTemp1 * (1.0f - fTemp2) + fRec1[1] * fTemp2;
			int iTemp3 = 1 - iVec0[1];
			int iTemp4 = iSlow6 + iRec3[1];
			iRec2[0] = ((iTemp3) ? 0 : (iSlow7 + iRec2[1] + (iTemp4 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp3) ? 0 : iTemp4 & 16777215);
			float fTemp5 = 5.9604645e-08f * float(iRec2[0] >> 6);
			float fTemp6 = ((fTemp1 > fRec4[1]) ? 0.0f : fConst3);
			fRec4[0] = fTemp1 * (1.0f - fTemp6) + fRec4[1] * fTemp6;
			int iTemp7 = iSlow11 + iRec6[1];
			iRec5[0] = ((iTemp3) ? 0 : (iSlow12 + iRec5[1] + (iTemp7 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp3) ? 0 : iTemp7 & 16777215);
			float fTemp8 = 5.9604645e-08f * float(iRec5[0] >> 6);
			float fTemp9 = ((fTemp1 > fRec7[1]) ? 0.0f : fConst5);
			fRec7[0] = fTemp1 * (1.0f - fTemp9) + fRec7[1] * fTemp9;
			float fTemp10 = ((fTemp1 > fRec10[1]) ? 0.0f : fSlow15);
			fRec10[0] = fTemp1 * (1.0f - fTemp10) + fRec10[1] * fTemp10;
			float fTemp11 = fSlow17 * (fSlow16 * (1.0f - fRec10[0]) + 1.0f);
			float fTemp12 = 1.0737418e+09f * (fTemp11 - std::rint(fTemp11));
			float fTemp13 = std::floor(fTemp12);
			int iTemp14 = iRec9[1] + int(16777216.0f * (fTemp12 - fTemp13));
			iRec8[0] = ((iTemp3) ? 0 : (iRec8[1] + int(fTemp13) + (iTemp14 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp3) ? 0 : iTemp14 & 16777215);
			float fTemp15 = 5.9604645e-08f * float(iRec8[0] >> 6);
			float fTemp16 = ((fTemp1 > fRec11[1]) ? 0.0f : fSlow20);
			fRec11[0] = fTemp1 * (1.0f - fTemp16) + fRec11[1] * fTemp16;
			output0[i0] = FAUSTFLOAT(fSlow21 * (fRec11[0] * std::sin(6.2831855f * (fTemp15 - std::floor(fTemp15))) + 0.5f * fRec7[0] * std::sin(6.2831855f * (fTemp8 - std::floor(fTemp8))) + 0.4f * fRec4[0] * std::sin(6.2831855f * (fTemp5 - std::floor(fTemp5))) + fSlow1 * fRec1[0] * float(iRec0[0])));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			fVec1[1] = fVec1[0];
			fRec1[1] = fRec1[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			fRec4[1] = fRec4[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fRec7[1] = fRec7[0];
			fRec10[1] = fRec10[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec11[1] = fRec11[0];
		}
	}
};
dsp* makeFd_tabla()    { return new Fd_tabla(); }

static float Fd_cow_faustpower2_f(float value) {
	return value * value;
}
class Fd_cow : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	float fConst2;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	float fConst3;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst4;
	int iRec5[2];
	int iRec6[2];
	int iRec7[2];
	int iRec8[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider4;
 public:
	Fd_cow() {}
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
		fConst2 = std::exp(-(83.333336f / fConst0));
		fConst3 = 11.309733f / fConst0;
		fConst4 = 2.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.12f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(1.6f);
		fHslider3 = FAUSTFLOAT(1.48f);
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
			fRec1[l3] = 0.0f;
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
			iRec8[l7] = 0;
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
	virtual Fd_cow* clone() {
		return new Fd_cow();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Apart", &fHslider3, FAUSTFLOAT(1.48f), FAUSTFLOAT(1.1f), FAUSTFLOAT(2.2f), FAUSTFLOAT(0.0011f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider2, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.5f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0055f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider0, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00098f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		int iSlow2 = std::fabs(fSlow1) < 1.1920929e-07f;
		float fSlow3 = ((iSlow2) ? 0.0f : std::exp(-(fConst1 / ((iSlow2) ? 1.0f : fSlow1))));
		float fSlow4 = float(fHslider1);
		float fSlow5 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow4, 1.5676547f)));
		float fSlow6 = float(fHslider2);
		float fSlow7 = 1.0f / fSlow6;
		float fSlow8 = std::max<float>(std::fabs(fSlow7), 1.0f);
		float fSlow9 = fSlow8 * fSlow5;
		float fSlow10 = 1.0f / Fd_cow_faustpower2_f(fSlow8);
		float fSlow11 = 1.0f / (fSlow6 * fSlow8);
		float fSlow12 = fConst4 * float(fHslider3) * fSlow4;
		float fSlow13 = 1.0737418e+09f * (fSlow12 - std::rint(fSlow12));
		float fSlow14 = std::floor(fSlow13);
		int iSlow15 = int(16777216.0f * (fSlow13 - fSlow14));
		int iSlow16 = int(fSlow14);
		float fSlow17 = fConst4 * fSlow4;
		float fSlow18 = 1.0737418e+09f * (fSlow17 - std::rint(fSlow17));
		float fSlow19 = std::floor(fSlow18);
		int iSlow20 = int(16777216.0f * (fSlow18 - fSlow19));
		int iSlow21 = int(fSlow19);
		float fSlow22 = fSlow9 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow5 * (fSlow7 + fSlow5) + 1.0f));
		float fSlow23 = 1.0f / fSlow8;
		float fSlow24 = 0.8f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec1[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? 0.0f : fSlow3);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			float fTemp3 = ((fTemp1 > fRec1[1]) ? 0.0f : fConst2);
			fRec1[0] = fTemp1 * (1.0f - fTemp3) + fRec1[1] * fTemp3;
			int iTemp4 = 1 - iVec0[1];
			int iTemp5 = iSlow15 + iRec6[1];
			iRec5[0] = ((iTemp4) ? 0 : (iSlow16 + iRec5[1] + (iTemp5 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp4) ? 0 : iTemp5 & 16777215);
			int iTemp6 = iSlow20 + iRec8[1];
			iRec7[0] = ((iTemp4) ? 0 : (iSlow21 + iRec7[1] + (iTemp6 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp4) ? 0 : iTemp6 & 16777215);
			float fTemp7 = fRec2[1] - fSlow22 * (2.0f * (1.0f - (float((5.9604645e-08f * float(iRec7[0] >> 6)) <= 0.5f) + float((5.9604645e-08f * float(iRec5[0] >> 6)) <= 0.5f))) + fSlow11 * fRec2[1] + fSlow10 * (fSlow9 * fRec2[1] + fRec3[1]));
			fRec2[0] = 2.0f * fTemp7 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fSlow9 * fTemp7) - fRec3[1];
			float fRec4 = fSlow23 * fTemp7;
			output0[i0] = FAUSTFLOAT(fSlow24 * fRec4 * (fRec1[0] + 0.4f * fRec0[0]));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFd_cow()    { return new Fd_cow(); }

/* link with : "" */
static float Fd_clave_faustpower2_f(float value) {
	return value * value;
}
class Fd_clave : public dsp {
 private:
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	int iRec2[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fConst3;
	float fRec3[2];
	float fVec1[2];
	float fConst4;
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
 public:
	Fd_clave() {}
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
		fConst1 = 12.566371f / fConst0;
		fConst2 = 3.4538777f / fConst0;
		fConst3 = std::exp(-(2.5e+03f / fConst0));
		fConst4 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.05f);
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
	virtual Fd_clave* clone() {
		return new Fd_clave();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.4f), FAUSTFLOAT(0.00039f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Push", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = tanhf(fConst2 / float(fHslider1));
		float fSlow1 = Fd_clave_faustpower2_f(fSlow0);
		float fSlow2 = fSlow1 + (1.0f - fSlow1) * Fd_clave_faustpower2_f(std::sin(fConst1 * float(fHslider0)));
		float fSlow3 = std::min<float>(fSlow0 / fSlow2, 3.4028235e+38f) + 1.0f;
		float fSlow4 = float(fButton0);
		float fSlow5 = Fd_clave_faustpower2_f(fSlow0 + 1.0f);
		float fSlow6 = std::min<float>(fConst4 * (fSlow5 / fSlow2), 3.4028235e+38f);
		float fSlow7 = std::min<float>(4.0f * (fSlow2 / fSlow5), 3.4028235e+38f);
		float fSlow8 = float(fHslider2) + 1.0f;
		float fSlow9 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = fRec0[1] + fRec1[1];
			iRec2[0] = 1103515245 * iRec2[1] + 12345;
			fVec0[0] = fSlow4;
			float fTemp0 = fSlow4 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec3[1]) ? 0.0f : fConst3);
			fRec3[0] = fTemp1 * (1.0f - fTemp2) + fRec3[1] * fTemp2;
			float fTemp3 = fRec3[0] * (2.7939678e-10f * float(iRec2[0]) + 1.0f);
			fVec1[0] = fTemp3;
			fRec1[0] = fRec1[1] + fSlow7 * (fSlow6 * (fTemp3 + fVec1[1]) - (fRec0[1] + fSlow3 * fRec1[1]));
			output0[i0] = FAUSTFLOAT(fSlow9 * tanhf(fSlow8 * fRec1[0]));
			fRec0[1] = fRec0[0];
			iRec2[1] = iRec2[0];
			fVec0[1] = fVec0[0];
			fRec3[1] = fRec3[0];
			fVec1[1] = fVec1[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFd_clave()    { return new Fd_clave(); }

/* link with : "" */
class Fd_shaker : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fButton0;
	float fVec1[2];
	float fVec2[2];
	int iRec3[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fConst2;
	int iRec5[2];
	int iRec6[2];
	float fVec3[2];
	float fVec4[2];
	int iRec7[2];
	float fRec4[2];
	int iRec8[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider5;
 public:
	Fd_shaker() {}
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
		fConst1 = 3.1415927f / fConst0;
		fConst2 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(18.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.03f);
		fHslider3 = FAUSTFLOAT(0.09f);
		fHslider4 = FAUSTFLOAT(1.4e+03f);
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
			fVec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec3[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec5[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec6[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec7[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec8[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec0[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec1[l12] = 0.0f;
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
	virtual Fd_shaker* clone() {
		return new Fd_shaker();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Beans", &fHslider4, FAUSTFLOAT(1.4e+03f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(6e+03f), FAUSTFLOAT(5.94f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Swing", &fHslider2, FAUSTFLOAT(0.03f), FAUSTFLOAT(0.002f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.000198f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider3, FAUSTFLOAT(0.09f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.00078f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Pod", &fHslider1, FAUSTFLOAT(18.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.034f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::max<float>(1.5e+03f, std::min<float>(1.2e+04f, float(fHslider1) * float(fHslider0))), 1.5676547f)));
		float fSlow1 = -0.33333334f - fSlow0;
		float fSlow2 = float(fButton0);
		float fSlow3 = std::max<float>(1.0f, fConst0 * float(fHslider2));
		float fSlow4 = 1.0f / fSlow3;
		float fSlow5 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider3));
		float fSlow6 = fConst2 * float(fHslider4);
		float fSlow7 = 1.0737418e+09f * (fSlow6 - std::rint(fSlow6));
		float fSlow8 = std::floor(fSlow7);
		int iSlow9 = int(16777216.0f * (fSlow7 - fSlow8));
		int iSlow10 = int(fSlow8);
		float fSlow11 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * (fSlow0 + 0.33333334f) + 1.0f));
		float fSlow12 = 8.0f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow2;
			float fTemp0 = fSlow2 - fVec1[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			fVec2[0] = fTemp1;
			iRec3[0] = (iRec3[1] + (iRec3[1] > 0)) * (fTemp1 <= fVec2[1]) + (fTemp1 > fVec2[1]);
			float fTemp2 = float(iRec3[0]);
			int iTemp3 = 1 - iVec0[1];
			int iTemp4 = iSlow9 + iRec6[1];
			iRec5[0] = ((iTemp3) ? 0 : (iSlow10 + iRec5[1] + (iTemp4 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp3) ? 0 : iTemp4 & 16777215);
			float fTemp5 = float(iRec5[0] >> 6);
			fVec3[0] = fTemp5;
			float fTemp6 = fTemp5 - fVec3[1];
			fVec4[0] = fTemp6;
			iRec7[0] = 1103515245 * iRec7[1] + 12345;
			fRec4[0] = ((((5.9604645e-08f * fVec4[1]) <= 0.0f) & ((5.9604645e-08f * fTemp6) > 0.0f)) ? 4.656613e-10f * float(iRec7[0]) : fRec4[1]);
			float fTemp7 = 0.5f * (fRec4[0] + 1.0f);
			int iTemp8 = 1103515245 * (iRec8[1] + 12345);
			iRec8[0] = 1103515245 * (iTemp8 + 12345);
			int iRec9 = iTemp8;
			float fTemp9 = fRec0[1] + fSlow11 * (4.656613e-10f * float(iRec9) * float(((5.9604645e-08f * fTemp5) >= fTemp7) * ((5.9604645e-08f * fVec3[1]) < fTemp7)) * std::max<float>(0.0f, std::min<float>(fSlow4 * fTemp2, fSlow5 * (fSlow3 - fTemp2) + 1.0f)) + fSlow1 * fRec0[1] - fRec1[1]);
			fRec0[0] = 2.0f * fTemp9 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow0 * fTemp9) - fRec1[1];
			float fRec2 = fTemp9;
			output0[i0] = FAUSTFLOAT(tanhf(fSlow12 * fRec2));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			fVec2[1] = fVec2[0];
			iRec3[1] = iRec3[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fVec3[1] = fVec3[0];
			fVec4[1] = fVec4[0];
			iRec7[1] = iRec7[0];
			fRec4[1] = fRec4[0];
			iRec8[1] = iRec8[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFd_shaker()    { return new Fd_shaker(); }

/* link with : "" */
static float Fd_tamb_faustpower2_f(float value) {
	return value * value;
}
class Fd_tamb : public dsp {
 private:
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	int iRec2[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int IOTA0;
	float fVec1[65536];
	FAUSTFLOAT fHslider2;
	float fConst3;
	float fConst4;
	float fRec3[2];
	float fVec2[2];
	float fConst5;
	float fRec1[2];
	float fRec4[2];
	float fConst6;
	float fRec6[2];
	float fVec3[2];
	float fRec5[2];
	float fRec7[2];
	float fConst7;
	float fRec9[2];
	float fVec4[2];
	float fRec8[2];
	float fRec10[2];
	float fConst8;
	float fRec12[2];
	float fVec5[2];
	float fRec11[2];
	float fRec13[2];
	float fConst9;
	float fRec15[2];
	float fVec6[2];
	float fRec14[2];
	float fRec16[2];
	float fRec18[2];
	float fVec7[2];
	float fRec17[2];
	float fRec19[2];
	float fRec21[2];
	float fVec8[2];
	float fRec20[2];
	FAUSTFLOAT fHslider3;
 public:
	Fd_tamb() {}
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
		fConst1 = 3.1415927f / fConst0;
		fConst2 = 3.4538777f / fConst0;
		fConst3 = 36.0f * fConst0;
		fConst4 = std::exp(-(5e+02f / fConst0));
		fConst5 = 11025.0f / fConst0;
		fConst6 = 25.0f * fConst0;
		fConst7 = 16.0f * fConst0;
		fConst8 = 9.0f * fConst0;
		fConst9 = 4.0f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.14f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.0018f);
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
		IOTA0 = 0;
		for (int l3 = 0; l3 < 65536; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec6[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec3[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec7[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec9[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fVec4[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec8[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec10[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec12[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fVec5[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec11[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec13[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec15[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fVec6[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec14[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec16[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec18[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fVec7[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec17[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec19[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec21[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fVec8[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec20[l30] = 0.0f;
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
	virtual Fd_tamb* clone() {
		return new Fd_tamb();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Rattle", &fHslider2, FAUSTFLOAT(0.0018f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.006f), FAUSTFLOAT(6e-06f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(0.14f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00097f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = tanhf(fConst2 / float(fHslider1));
		float fSlow2 = Fd_tamb_faustpower2_f(fSlow1);
		float fSlow3 = 1.0f - fSlow2;
		float fSlow4 = fSlow2 + fSlow3 * Fd_tamb_faustpower2_f(std::sin(fConst1 * std::min<float>(1.7e+04f, 19.26f * fSlow0)));
		float fSlow5 = std::min<float>(fSlow1 / fSlow4, 3.4028235e+38f) + 1.0f;
		float fSlow6 = float(fButton0);
		float fSlow7 = float(fHslider2);
		int iSlow8 = int(fConst3 * fSlow7);
		float fSlow9 = Fd_tamb_faustpower2_f(fSlow1 + 1.0f);
		float fSlow10 = 4.656613e-10f * std::min<float>(fConst5 * (fSlow9 / fSlow4), 3.4028235e+38f);
		float fSlow11 = std::min<float>(4.0f * (fSlow4 / fSlow9), 3.4028235e+38f);
		float fSlow12 = fSlow2 + fSlow3 * Fd_tamb_faustpower2_f(std::sin(fConst1 * std::min<float>(1.7e+04f, 17.55f * fSlow0)));
		float fSlow13 = std::min<float>(fSlow1 / fSlow12, 3.4028235e+38f) + 1.0f;
		int iSlow14 = int(fConst6 * fSlow7);
		float fSlow15 = 4.656613e-10f * std::min<float>(fConst5 * (fSlow9 / fSlow12), 3.4028235e+38f);
		float fSlow16 = std::min<float>(4.0f * (fSlow12 / fSlow9), 3.4028235e+38f);
		float fSlow17 = fSlow2 + fSlow3 * Fd_tamb_faustpower2_f(std::sin(fConst1 * std::min<float>(1.7e+04f, 15.84f * fSlow0)));
		float fSlow18 = std::min<float>(fSlow1 / fSlow17, 3.4028235e+38f) + 1.0f;
		int iSlow19 = int(fConst7 * fSlow7);
		float fSlow20 = 4.656613e-10f * std::min<float>(fConst5 * (fSlow9 / fSlow17), 3.4028235e+38f);
		float fSlow21 = std::min<float>(4.0f * (fSlow17 / fSlow9), 3.4028235e+38f);
		float fSlow22 = fSlow2 + fSlow3 * Fd_tamb_faustpower2_f(std::sin(fConst1 * std::min<float>(1.7e+04f, 14.13f * fSlow0)));
		float fSlow23 = std::min<float>(fSlow1 / fSlow22, 3.4028235e+38f) + 1.0f;
		int iSlow24 = int(fConst8 * fSlow7);
		float fSlow25 = 4.656613e-10f * std::min<float>(fConst5 * (fSlow9 / fSlow22), 3.4028235e+38f);
		float fSlow26 = std::min<float>(4.0f * (fSlow22 / fSlow9), 3.4028235e+38f);
		float fSlow27 = fSlow2 + fSlow3 * Fd_tamb_faustpower2_f(std::sin(fConst1 * std::min<float>(1.7e+04f, 12.42f * fSlow0)));
		float fSlow28 = std::min<float>(fSlow1 / fSlow27, 3.4028235e+38f) + 1.0f;
		int iSlow29 = int(fConst9 * fSlow7);
		float fSlow30 = 4.656613e-10f * std::min<float>(fConst5 * (fSlow9 / fSlow27), 3.4028235e+38f);
		float fSlow31 = std::min<float>(4.0f * (fSlow27 / fSlow9), 3.4028235e+38f);
		float fSlow32 = fSlow2 + fSlow3 * Fd_tamb_faustpower2_f(std::sin(fConst1 * std::min<float>(1.7e+04f, 10.71f * fSlow0)));
		float fSlow33 = std::min<float>(fSlow1 / fSlow32, 3.4028235e+38f) + 1.0f;
		int iSlow34 = int(fConst0 * fSlow7);
		float fSlow35 = 4.656613e-10f * std::min<float>(fConst5 * (fSlow9 / fSlow32), 3.4028235e+38f);
		float fSlow36 = std::min<float>(4.0f * (fSlow32 / fSlow9), 3.4028235e+38f);
		float fSlow37 = fSlow2 + fSlow3 * Fd_tamb_faustpower2_f(std::sin(fConst1 * std::min<float>(1.7e+04f, 9.0f * fSlow0)));
		float fSlow38 = std::min<float>(fSlow1 / fSlow37, 3.4028235e+38f) + 1.0f;
		float fSlow39 = 4.656613e-10f * std::min<float>(fConst5 * (fSlow9 / fSlow37), 3.4028235e+38f);
		float fSlow40 = std::min<float>(4.0f * (fSlow37 / fSlow9), 3.4028235e+38f);
		float fSlow41 = 1.2f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = fRec0[1] + fRec1[1];
			iRec2[0] = 1103515245 * iRec2[1] + 12345;
			float fTemp0 = float(iRec2[0]);
			fVec0[0] = fSlow6;
			float fTemp1 = fSlow6 - fVec0[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			fVec1[IOTA0 & 65535] = fTemp2;
			float fTemp3 = fVec1[(IOTA0 - iSlow8) & 65535];
			float fTemp4 = ((fTemp3 > fRec3[1]) ? 0.0f : fConst4);
			fRec3[0] = fTemp3 * (1.0f - fTemp4) + fRec3[1] * fTemp4;
			float fTemp5 = fRec3[0] * fTemp0;
			fVec2[0] = fTemp5;
			fRec1[0] = fRec1[1] + fSlow11 * (fSlow10 * (fTemp5 + fVec2[1]) - (fRec0[1] + fSlow5 * fRec1[1]));
			fRec4[0] = fRec4[1] + fRec5[1];
			float fTemp6 = fVec1[(IOTA0 - iSlow14) & 65535];
			float fTemp7 = ((fTemp6 > fRec6[1]) ? 0.0f : fConst4);
			fRec6[0] = fTemp6 * (1.0f - fTemp7) + fRec6[1] * fTemp7;
			float fTemp8 = fRec6[0] * fTemp0;
			fVec3[0] = fTemp8;
			fRec5[0] = fRec5[1] + fSlow16 * (fSlow15 * (fTemp8 + fVec3[1]) - (fRec4[1] + fSlow13 * fRec5[1]));
			fRec7[0] = fRec7[1] + fRec8[1];
			float fTemp9 = fVec1[(IOTA0 - iSlow19) & 65535];
			float fTemp10 = ((fTemp9 > fRec9[1]) ? 0.0f : fConst4);
			fRec9[0] = fTemp9 * (1.0f - fTemp10) + fRec9[1] * fTemp10;
			float fTemp11 = fRec9[0] * fTemp0;
			fVec4[0] = fTemp11;
			fRec8[0] = fRec8[1] + fSlow21 * (fSlow20 * (fTemp11 + fVec4[1]) - (fRec7[1] + fSlow18 * fRec8[1]));
			fRec10[0] = fRec10[1] + fRec11[1];
			float fTemp12 = fVec1[(IOTA0 - iSlow24) & 65535];
			float fTemp13 = ((fTemp12 > fRec12[1]) ? 0.0f : fConst4);
			fRec12[0] = fTemp12 * (1.0f - fTemp13) + fRec12[1] * fTemp13;
			float fTemp14 = fRec12[0] * fTemp0;
			fVec5[0] = fTemp14;
			fRec11[0] = fRec11[1] + fSlow26 * (fSlow25 * (fTemp14 + fVec5[1]) - (fRec10[1] + fSlow23 * fRec11[1]));
			fRec13[0] = fRec13[1] + fRec14[1];
			float fTemp15 = fVec1[(IOTA0 - iSlow29) & 65535];
			float fTemp16 = ((fTemp15 > fRec15[1]) ? 0.0f : fConst4);
			fRec15[0] = fTemp15 * (1.0f - fTemp16) + fRec15[1] * fTemp16;
			float fTemp17 = fRec15[0] * fTemp0;
			fVec6[0] = fTemp17;
			fRec14[0] = fRec14[1] + fSlow31 * (fSlow30 * (fTemp17 + fVec6[1]) - (fRec13[1] + fSlow28 * fRec14[1]));
			fRec16[0] = fRec16[1] + fRec17[1];
			float fTemp18 = fVec1[(IOTA0 - iSlow34) & 65535];
			float fTemp19 = ((fTemp18 > fRec18[1]) ? 0.0f : fConst4);
			fRec18[0] = fTemp18 * (1.0f - fTemp19) + fRec18[1] * fTemp19;
			float fTemp20 = fRec18[0] * fTemp0;
			fVec7[0] = fTemp20;
			fRec17[0] = fRec17[1] + fSlow36 * (fSlow35 * (fTemp20 + fVec7[1]) - (fRec16[1] + fSlow33 * fRec17[1]));
			fRec19[0] = fRec19[1] + fRec20[1];
			float fTemp21 = ((fTemp2 > fRec21[1]) ? 0.0f : fConst4);
			fRec21[0] = fTemp2 * (1.0f - fTemp21) + fRec21[1] * fTemp21;
			float fTemp22 = fRec21[0] * fTemp0;
			fVec8[0] = fTemp22;
			fRec20[0] = fRec20[1] + fSlow40 * (fSlow39 * (fTemp22 + fVec8[1]) - (fRec19[1] + fSlow38 * fRec20[1]));
			output0[i0] = FAUSTFLOAT(fSlow41 * (fRec20[0] + fRec17[0] + fRec14[0] + fRec11[0] + fRec8[0] + fRec5[0] + fRec1[0]));
			fRec0[1] = fRec0[0];
			iRec2[1] = iRec2[0];
			fVec0[1] = fVec0[0];
			IOTA0 = IOTA0 + 1;
			fRec3[1] = fRec3[0];
			fVec2[1] = fVec2[0];
			fRec1[1] = fRec1[0];
			fRec4[1] = fRec4[0];
			fRec6[1] = fRec6[0];
			fVec3[1] = fVec3[0];
			fRec5[1] = fRec5[0];
			fRec7[1] = fRec7[0];
			fRec9[1] = fRec9[0];
			fVec4[1] = fVec4[0];
			fRec8[1] = fRec8[0];
			fRec10[1] = fRec10[0];
			fRec12[1] = fRec12[0];
			fVec5[1] = fVec5[0];
			fRec11[1] = fRec11[0];
			fRec13[1] = fRec13[0];
			fRec15[1] = fRec15[0];
			fVec6[1] = fVec6[0];
			fRec14[1] = fRec14[0];
			fRec16[1] = fRec16[0];
			fRec18[1] = fRec18[0];
			fVec7[1] = fVec7[0];
			fRec17[1] = fRec17[0];
			fRec19[1] = fRec19[0];
			fRec21[1] = fRec21[0];
			fVec8[1] = fVec8[0];
			fRec20[1] = fRec20[0];
		}
	}
};
dsp* makeFd_tamb()    { return new Fd_tamb(); }
