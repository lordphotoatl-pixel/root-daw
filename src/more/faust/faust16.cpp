// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Fd_gated : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec0[2];
	int iRec1[2];
	float fVec1[2];
	float fRec2[2];
	int IOTA0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fRec3[131072];
	FAUSTFLOAT fHslider3;
	float fRec4[131072];
 public:
	Fd_gated() {}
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
		fHslider0 = FAUSTFLOAT(8.0f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(0.8f);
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
		IOTA0 = 0;
		for (int l5 = 0; l5 < 131072; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 131072; l6 = l6 + 1) {
			fRec4[l6] = 0.0f;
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
	virtual Fd_gated* clone() {
		return new Fd_gated();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00145f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Chop", &fHslider0, FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.023f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow14 = float(fHslider2);
		float fSlow15 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow4 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float((5.9604645e-08f * float(iRec0[0] >> 6)) <= 0.5f);
			fVec1[0] = fTemp2;
			fRec2[0] = 0.995f * (fRec2[1] + std::min<float>(3.4028235e+38f, fVec1[1] - fTemp2));
			float fTemp3 = fRec2[0] + fTemp2;
			float fTemp4 = float(input0[i0]);
			fRec3[IOTA0 & 131071] = fTemp4 + fSlow14 * (fSlow13 * fRec3[(IOTA0 - iSlow12) & 131071] + fSlow10 * fRec3[(IOTA0 - iSlow8) & 131071]);
			output0[i0] = FAUSTFLOAT(fTemp4 + fSlow15 * (fSlow13 * fRec3[(IOTA0 - iSlow11) & 131071] + fSlow10 * fRec3[(IOTA0 - iSlow7) & 131071]) * fTemp3);
			float fTemp5 = float(input1[i0]);
			fRec4[IOTA0 & 131071] = fTemp5 + fSlow14 * (fSlow13 * fRec4[(IOTA0 - iSlow12) & 131071] + fSlow10 * fRec4[(IOTA0 - iSlow8) & 131071]);
			output1[i0] = FAUSTFLOAT(fTemp5 + fSlow15 * fTemp3 * (fSlow13 * fRec4[(IOTA0 - iSlow11) & 131071] + fSlow10 * fRec4[(IOTA0 - iSlow7) & 131071]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFd_gated()    { return new Fd_gated(); }

class Fd_infinite : public dsp {
 private:
	FAUSTFLOAT fEntry0;
	float fVec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	int IOTA0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	float fRec0[131072];
	FAUSTFLOAT fHslider2;
	float fRec2[131072];
 public:
	Fd_infinite() {}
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
		fEntry0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 131072; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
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
	virtual Fd_infinite* clone() {
		return new Fd_infinite();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00145f));
		ui_interface->declare(&fEntry0, "4", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Off':0;'On':1}");
		ui_interface->addNumEntry("Freeze", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fEntry0);
		float fSlow1 = float(fHslider0);
		float fSlow2 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider1), 1.31e+05f));
		int iSlow3 = int(std::min<float>(131073.0f, fSlow2));
		int iSlow4 = std::min<int>(131073, std::max<int>(0, iSlow3 + 1));
		int iSlow5 = iSlow4 + 1;
		float fSlow6 = std::floor(fSlow2);
		float fSlow7 = fSlow2 - fSlow6;
		int iSlow8 = std::min<int>(131073, std::max<int>(0, iSlow3));
		int iSlow9 = iSlow8 + 1;
		float fSlow10 = fSlow6 + (1.0f - fSlow2);
		float fSlow11 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			fRec1[0] = 0.999f * (fRec1[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0));
			float fTemp0 = 1.0f - fRec1[0] - fSlow0;
			float fTemp1 = fSlow0 + fRec1[0] + fSlow1 * fTemp0;
			float fTemp2 = float(input0[i0]);
			fRec0[IOTA0 & 131071] = fTemp2 + (fSlow10 * fRec0[(IOTA0 - iSlow9) & 131071] + fSlow7 * fRec0[(IOTA0 - iSlow5) & 131071]) * fTemp0 * fTemp1;
			output0[i0] = FAUSTFLOAT(fTemp2 + fSlow11 * (fSlow10 * fRec0[(IOTA0 - iSlow8) & 131071] + fSlow7 * fRec0[(IOTA0 - iSlow4) & 131071]));
			float fTemp3 = float(input1[i0]);
			fRec2[IOTA0 & 131071] = fTemp3 + fTemp0 * fTemp1 * (fSlow10 * fRec2[(IOTA0 - iSlow9) & 131071] + fSlow7 * fRec2[(IOTA0 - iSlow5) & 131071]);
			output1[i0] = FAUSTFLOAT(fTemp3 + fSlow11 * (fSlow10 * fRec2[(IOTA0 - iSlow8) & 131071] + fSlow7 * fRec2[(IOTA0 - iSlow4) & 131071]));
			fVec0[1] = fVec0[0];
			fRec1[1] = fRec1[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFd_infinite()    { return new Fd_infinite(); }

/* link with : "" */
class Fd_dub : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int IOTA0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fRec4[2];
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider3;
	float fRec0[131072];
	FAUSTFLOAT fHslider4;
	float fRec10[2];
	float fRec7[2];
	float fRec8[2];
	float fRec6[131072];
 public:
	Fd_dub() {}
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
		fHslider0 = FAUSTFLOAT(2.8e+03f);
		fHslider1 = FAUSTFLOAT(0.42f);
		fHslider2 = FAUSTFLOAT(1.8e+02f);
		fHslider3 = FAUSTFLOAT(0.7f);
		fHslider4 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec4[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fRec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec10[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec8[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 131072; l7 = l7 + 1) {
			fRec6[l7] = 0.0f;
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
	virtual Fd_dub* clone() {
		return new Fd_dub();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider1, FAUSTFLOAT(0.42f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00145f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider3, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.15f), FAUSTFLOAT(0.00115f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Low cut", &fHslider2, FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(0.87f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("High cut", &fHslider0, FAUSTFLOAT(2.8e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.5f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Level", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider1), 1.31e+05f));
		int iSlow3 = int(std::min<float>(131073.0f, fSlow2));
		int iSlow4 = std::min<int>(131073, std::max<int>(0, iSlow3 + 1));
		int iSlow5 = iSlow4 + 1;
		float fSlow6 = std::floor(fSlow2);
		float fSlow7 = fSlow2 - fSlow6;
		int iSlow8 = std::min<int>(131073, std::max<int>(0, iSlow3));
		int iSlow9 = iSlow8 + 1;
		float fSlow10 = fSlow6 + (1.0f - fSlow2);
		float fSlow11 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider2), 1.5676547f)));
		float fSlow12 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow11 + 1.0f));
		float fSlow13 = 2.0f * fSlow11 * fSlow12;
		float fSlow14 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow15 = 2.0f * fSlow14;
		float fSlow16 = 2.0f * fSlow0;
		float fSlow17 = float(fHslider3);
		float fSlow18 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow10 * fRec0[(IOTA0 - iSlow9) & 131071] + fSlow7 * fRec0[(IOTA0 - iSlow5) & 131071] - fRec4[1];
			fRec4[0] = fRec4[1] + fSlow13 * fTemp0;
			float fRec5 = fSlow12 * fTemp0;
			float fTemp1 = fRec5 - (fSlow1 * fRec1[1] + fRec2[1]);
			fRec1[0] = fRec1[1] + fSlow15 * fTemp1;
			float fTemp2 = fRec1[1] + fSlow14 * fTemp1;
			fRec2[0] = fRec2[1] + fSlow16 * fTemp2;
			float fRec3 = fRec2[1] + fSlow0 * fTemp2;
			float fTemp3 = float(input0[i0]);
			fRec0[IOTA0 & 131071] = fTemp3 + fSlow17 * tanhf(fRec3);
			output0[i0] = FAUSTFLOAT(fTemp3 + fSlow18 * (fSlow10 * fRec0[(IOTA0 - iSlow8) & 131071] + fSlow7 * fRec0[(IOTA0 - iSlow4) & 131071]));
			float fTemp4 = fSlow10 * fRec6[(IOTA0 - iSlow9) & 131071] + fSlow7 * fRec6[(IOTA0 - iSlow5) & 131071] - fRec10[1];
			fRec10[0] = fRec10[1] + fSlow13 * fTemp4;
			float fRec11 = fSlow12 * fTemp4;
			float fTemp5 = fRec11 - (fSlow1 * fRec7[1] + fRec8[1]);
			fRec7[0] = fRec7[1] + fSlow15 * fTemp5;
			float fTemp6 = fRec7[1] + fSlow14 * fTemp5;
			fRec8[0] = fRec8[1] + fSlow16 * fTemp6;
			float fRec9 = fRec8[1] + fSlow0 * fTemp6;
			float fTemp7 = float(input1[i0]);
			fRec6[IOTA0 & 131071] = fTemp7 + fSlow17 * tanhf(fRec9);
			output1[i0] = FAUSTFLOAT(fTemp7 + fSlow18 * (fSlow10 * fRec6[(IOTA0 - iSlow8) & 131071] + fSlow7 * fRec6[(IOTA0 - iSlow4) & 131071]));
			IOTA0 = IOTA0 + 1;
			fRec4[1] = fRec4[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec10[1] = fRec10[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
		}
	}
};
dsp* makeFd_dub()    { return new Fd_dub(); }

class Fd_haas : public dsp {
 private:
	int IOTA0;
	float fVec0[8192];
	int fSampleRate;
	float fConst0;
	int iConst2;
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fConst4;
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
 public:
	Fd_haas() {}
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
		fHslider0 = FAUSTFLOAT(0.014f);
		fHslider1 = FAUSTFLOAT(1.2e+04f);
		fHslider2 = FAUSTFLOAT(0.95f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 8192; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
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
	virtual Fd_haas* clone() {
		return new Fd_haas();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Delay", &fHslider0, FAUSTFLOAT(0.014f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.04f), FAUSTFLOAT(4e-05f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Softness", &fHslider1, FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(16.5f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider0), fConst4));
		int iSlow1 = int(std::min<float>(fConst3, fSlow0));
		int iSlow2 = std::min<int>(iConst2, std::max<int>(0, iSlow1 + 1));
		float fSlow3 = std::floor(fSlow0);
		float fSlow4 = fSlow0 - fSlow3;
		int iSlow5 = std::min<int>(iConst2, std::max<int>(0, iSlow1));
		float fSlow6 = fSlow3 + (1.0f - fSlow0);
		float fSlow7 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider1), 1.5676547f)));
		float fSlow8 = fSlow7 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow7 + 1.0f));
		float fSlow9 = 2.0f * fSlow8;
		float fSlow10 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			output0[i0] = FAUSTFLOAT(float(input0[i0]));
			float fTemp0 = float(input1[i0]);
			fVec0[IOTA0 & 8191] = fTemp0;
			float fTemp1 = fSlow6 * fVec0[(IOTA0 - iSlow5) & 8191] + fSlow4 * fVec0[(IOTA0 - iSlow2) & 8191] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow9 * fTemp1;
			float fRec1 = fRec0[1] + fSlow8 * fTemp1;
			output1[i0] = FAUSTFLOAT(fSlow10 * fRec1);
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFd_haas()    { return new Fd_haas(); }

class Fd_prime : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int IOTA0;
	float fVec0[131072];
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fRec2[2];
	float fVec1[131072];
	float fConst2;
	float fRec3[2];
	float fVec2[131072];
	float fConst3;
	float fRec4[2];
	float fVec3[65536];
	float fConst4;
	float fRec5[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst5;
	float fRec0[2];
	float fVec4[131072];
	float fConst6;
	float fRec8[2];
	float fVec5[131072];
	float fConst7;
	float fRec9[2];
	float fVec6[131072];
	float fConst8;
	float fRec10[2];
	float fVec7[65536];
	float fConst9;
	float fRec11[2];
	float fRec6[2];
 public:
	Fd_prime() {}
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
		fConst1 = 0.677f * fConst0;
		fConst2 = 0.419f * fConst0;
		fConst3 = 0.233f * fConst0;
		fConst4 = 0.113f * fConst0;
		fConst5 = 3.1415927f / fConst0;
		fConst6 = 0.829f * fConst0;
		fConst7 = 0.541f * fConst0;
		fConst8 = 0.311f * fConst0;
		fConst9 = 0.171f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(0.35f);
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
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 131072; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 65536; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec0[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 131072; l9 = l9 + 1) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec8[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 131072; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec9[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 131072; l13 = l13 + 1) {
			fVec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec10[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 65536; l15 = l15 + 1) {
			fVec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec11[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec6[l17] = 0.0f;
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
	virtual Fd_prime* clone() {
		return new Fd_prime();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Size", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(1.8f), FAUSTFLOAT(0.0016f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.85f), FAUSTFLOAT(0.00085f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider3, FAUSTFLOAT(7e+03f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(1.5e+04f), FAUSTFLOAT(14.2f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = std::max<float>(0.0f, std::min<float>(fConst1 * fSlow1, 1.31e+05f));
		int iSlow3 = int(std::min<float>(131073.0f, fSlow2));
		int iSlow4 = std::min<int>(131073, std::max<int>(0, iSlow3 + 1));
		float fSlow5 = std::floor(fSlow2);
		float fSlow6 = fSlow2 - fSlow5;
		int iSlow7 = std::min<int>(131073, std::max<int>(0, iSlow3));
		float fSlow8 = fSlow5 + (1.0f - fSlow2);
		float fSlow9 = std::max<float>(0.0f, std::min<float>(fConst2 * fSlow1, 1.31e+05f));
		int iSlow10 = int(std::min<float>(131073.0f, fSlow9));
		int iSlow11 = std::min<int>(131073, std::max<int>(0, iSlow10 + 1));
		float fSlow12 = std::floor(fSlow9);
		float fSlow13 = fSlow9 - fSlow12;
		int iSlow14 = std::min<int>(131073, std::max<int>(0, iSlow10));
		float fSlow15 = fSlow12 + (1.0f - fSlow9);
		float fSlow16 = std::max<float>(0.0f, std::min<float>(fConst3 * fSlow1, 1.31e+05f));
		int iSlow17 = int(std::min<float>(131073.0f, fSlow16));
		int iSlow18 = std::min<int>(131073, std::max<int>(0, iSlow17 + 1));
		float fSlow19 = std::floor(fSlow16);
		float fSlow20 = fSlow16 - fSlow19;
		int iSlow21 = std::min<int>(131073, std::max<int>(0, iSlow17));
		float fSlow22 = fSlow19 + (1.0f - fSlow16);
		float fSlow23 = std::max<float>(0.0f, std::min<float>(fConst4 * fSlow1, 1.31e+05f));
		int iSlow24 = int(std::min<float>(131073.0f, fSlow23));
		int iSlow25 = std::min<int>(131073, std::max<int>(0, iSlow24 + 1));
		float fSlow26 = std::floor(fSlow23);
		float fSlow27 = fSlow23 - fSlow26;
		int iSlow28 = std::min<int>(131073, std::max<int>(0, iSlow24));
		float fSlow29 = fSlow26 + (1.0f - fSlow23);
		float fSlow30 = float(fHslider2);
		float fSlow31 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider3), 1.5676547f)));
		float fSlow32 = fSlow31 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow31 + 1.0f));
		float fSlow33 = 2.0f * fSlow32;
		float fSlow34 = std::max<float>(0.0f, std::min<float>(fConst6 * fSlow1, 1.31e+05f));
		int iSlow35 = int(std::min<float>(131073.0f, fSlow34));
		int iSlow36 = std::min<int>(131073, std::max<int>(0, iSlow35 + 1));
		float fSlow37 = std::floor(fSlow34);
		float fSlow38 = fSlow34 - fSlow37;
		int iSlow39 = std::min<int>(131073, std::max<int>(0, iSlow35));
		float fSlow40 = fSlow37 + (1.0f - fSlow34);
		float fSlow41 = std::max<float>(0.0f, std::min<float>(fConst7 * fSlow1, 1.31e+05f));
		int iSlow42 = int(std::min<float>(131073.0f, fSlow41));
		int iSlow43 = std::min<int>(131073, std::max<int>(0, iSlow42 + 1));
		float fSlow44 = std::floor(fSlow41);
		float fSlow45 = fSlow41 - fSlow44;
		int iSlow46 = std::min<int>(131073, std::max<int>(0, iSlow42));
		float fSlow47 = fSlow44 + (1.0f - fSlow41);
		float fSlow48 = std::max<float>(0.0f, std::min<float>(fConst8 * fSlow1, 1.31e+05f));
		int iSlow49 = int(std::min<float>(131073.0f, fSlow48));
		int iSlow50 = std::min<int>(131073, std::max<int>(0, iSlow49 + 1));
		float fSlow51 = std::floor(fSlow48);
		float fSlow52 = fSlow48 - fSlow51;
		int iSlow53 = std::min<int>(131073, std::max<int>(0, iSlow49));
		float fSlow54 = fSlow51 + (1.0f - fSlow48);
		float fSlow55 = std::max<float>(0.0f, std::min<float>(fConst9 * fSlow1, 1.31e+05f));
		int iSlow56 = int(std::min<float>(131073.0f, fSlow55));
		int iSlow57 = std::min<int>(131073, std::max<int>(0, iSlow56 + 1));
		float fSlow58 = std::floor(fSlow55);
		float fSlow59 = fSlow55 - fSlow58;
		int iSlow60 = std::min<int>(131073, std::max<int>(0, iSlow56));
		float fSlow61 = fSlow58 + (1.0f - fSlow55);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = 0.5f * (fTemp1 + fTemp0);
			float fTemp3 = fTemp2 + fSlow0 * fRec2[1];
			fVec0[IOTA0 & 131071] = fTemp3;
			fRec2[0] = fSlow8 * fVec0[(IOTA0 - iSlow7) & 131071] + fSlow6 * fVec0[(IOTA0 - iSlow4) & 131071];
			float fTemp4 = fTemp2 + fSlow0 * fRec3[1];
			fVec1[IOTA0 & 131071] = fTemp4;
			fRec3[0] = fSlow15 * fVec1[(IOTA0 - iSlow14) & 131071] + fSlow13 * fVec1[(IOTA0 - iSlow11) & 131071];
			float fTemp5 = fTemp2 + fSlow0 * fRec4[1];
			fVec2[IOTA0 & 131071] = fTemp5;
			fRec4[0] = fSlow22 * fVec2[(IOTA0 - iSlow21) & 131071] + fSlow20 * fVec2[(IOTA0 - iSlow18) & 131071];
			float fTemp6 = fSlow0 * fRec5[1] + fTemp2;
			fVec3[IOTA0 & 65535] = fTemp6;
			fRec5[0] = fSlow29 * fVec3[(IOTA0 - iSlow28) & 65535] + fSlow27 * fVec3[(IOTA0 - iSlow25) & 65535];
			float fTemp7 = fSlow30 * (fRec5[0] + fRec4[0] + fRec3[0] + fRec2[0]) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow33 * fTemp7;
			float fRec1 = fRec0[1] + fSlow32 * fTemp7;
			output0[i0] = FAUSTFLOAT(fTemp1 + fRec1);
			float fTemp8 = fTemp2 + fSlow0 * fRec8[1];
			fVec4[IOTA0 & 131071] = fTemp8;
			fRec8[0] = fSlow40 * fVec4[(IOTA0 - iSlow39) & 131071] + fSlow38 * fVec4[(IOTA0 - iSlow36) & 131071];
			float fTemp9 = fTemp2 + fSlow0 * fRec9[1];
			fVec5[IOTA0 & 131071] = fTemp9;
			fRec9[0] = fSlow47 * fVec5[(IOTA0 - iSlow46) & 131071] + fSlow45 * fVec5[(IOTA0 - iSlow43) & 131071];
			float fTemp10 = fTemp2 + fSlow0 * fRec10[1];
			fVec6[IOTA0 & 131071] = fTemp10;
			fRec10[0] = fSlow54 * fVec6[(IOTA0 - iSlow53) & 131071] + fSlow52 * fVec6[(IOTA0 - iSlow50) & 131071];
			float fTemp11 = fTemp2 + fSlow0 * fRec11[1];
			fVec7[IOTA0 & 65535] = fTemp11;
			fRec11[0] = fSlow61 * fVec7[(IOTA0 - iSlow60) & 65535] + fSlow59 * fVec7[(IOTA0 - iSlow57) & 65535];
			float fTemp12 = fSlow30 * (fRec11[0] + fRec10[0] + fRec9[0] + fRec8[0]) - fRec6[1];
			fRec6[0] = fRec6[1] + fSlow33 * fTemp12;
			float fRec7 = fRec6[1] + fSlow32 * fTemp12;
			output1[i0] = FAUSTFLOAT(fTemp0 + fRec7);
			IOTA0 = IOTA0 + 1;
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec0[1] = fRec0[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFd_prime()    { return new Fd_prime(); }

class Fb_reeseSIG0 {
  private:
	int iVec2[2];
	int iRec5[2];
  public:
	int getNumInputsFb_reeseSIG0() {
		return 0;
	}
	int getNumOutputsFb_reeseSIG0() {
		return 1;
	}
	void instanceInitFb_reeseSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec5[l5] = 0;
		}
	}
	void fillFb_reeseSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec5[0] = (iVec2[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec2[1] = iVec2[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fb_reeseSIG0* newFb_reeseSIG0() { return (Fb_reeseSIG0*)new Fb_reeseSIG0(); }
static void deleteFb_reeseSIG0(Fb_reeseSIG0* dsp) { delete dsp; }
static float ftbl0Fb_reeseSIG0[65536];
class Fb_reese : public dsp {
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
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider1;
	float fConst6;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	int iRec8[2];
	int iRec9[2];
	int iRec11[2];
	int iRec12[2];
	float fConst7;
	int iRec14[2];
	int iRec15[2];
	FAUSTFLOAT fHslider4;
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider5;
 public:
	Fb_reese() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fb_reeseSIG0* sig0 = newFb_reeseSIG0();
		sig0->instanceInitFb_reeseSIG0(sample_rate);
		sig0->fillFb_reeseSIG0(65536, ftbl0Fb_reeseSIG0);
		deleteFb_reeseSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.15f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.01f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 0.1f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst5 = 1.0f / fConst0;
		fConst6 = 3.1415927f / fConst0;
		fConst7 = 0.5f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(7e+02f);
		fHslider2 = FAUSTFLOAT(0.007f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(0.6f);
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
			iRec11[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec12[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec14[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec15[l13] = 0;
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
	virtual Fb_reese* clone() {
		return new Fb_reese();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Sub", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider1, FAUSTFLOAT(7e+02f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(6e+03f), FAUSTFLOAT(5.92f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Movement", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.03f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00597f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Beating", &fHslider2, FAUSTFLOAT(0.007f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.04f), FAUSTFLOAT(4e-05f));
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
		float fSlow3 = fConst5 * float(fHslider0);
		float fSlow4 = 1.0737418e+09f * (fSlow3 - std::rint(fSlow3));
		float fSlow5 = std::floor(fSlow4);
		int iSlow6 = int(16777216.0f * (fSlow4 - fSlow5));
		int iSlow7 = int(fSlow5);
		float fSlow8 = fConst6 * float(fHslider1);
		float fSlow9 = float(fHslider2);
		float fSlow10 = float(fHslider3);
		float fSlow11 = std::fabs(0.5f * fSlow10 * (fSlow9 + 1.0f));
		float fSlow12 = fConst5 * fSlow11;
		float fSlow13 = 1.0737418e+09f * (fSlow12 - std::floor(fSlow12));
		float fSlow14 = std::floor(fSlow13);
		int iSlow15 = int(16777216.0f * (fSlow13 - fSlow14));
		int iSlow16 = int(fSlow14);
		float fSlow17 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow11));
		float fSlow18 = std::fabs(0.5f * fSlow10 * (1.0f - fSlow9));
		float fSlow19 = fConst5 * fSlow18;
		float fSlow20 = 1.0737418e+09f * (fSlow19 - std::floor(fSlow19));
		float fSlow21 = std::floor(fSlow20);
		int iSlow22 = int(16777216.0f * (fSlow20 - fSlow21));
		int iSlow23 = int(fSlow21);
		float fSlow24 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow18));
		float fSlow25 = fConst5 * (fSlow18 + fSlow11);
		float fSlow26 = fConst7 * fSlow10;
		float fSlow27 = 1.0737418e+09f * (fSlow26 - std::rint(fSlow26));
		float fSlow28 = std::floor(fSlow27);
		int iSlow29 = int(16777216.0f * (fSlow27 - fSlow28));
		int iSlow30 = int(fSlow28);
		float fSlow31 = float(fHslider4);
		float fSlow32 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow6 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow7 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::tan(std::max<float>(0.0f, std::min<float>(fSlow8 * (0.4f * ftbl0Fb_reeseSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))] + 1.0f), 1.5676547f)));
			int iTemp3 = iSlow15 + iRec9[1];
			int iTemp4 = iSlow16 + iRec8[1] + (iTemp3 >> 24);
			iRec8[0] = iTemp4 & 1073741823;
			iRec9[0] = iTemp3 & 16777215;
			int iRec10 = iTemp4;
			float fTemp5 = float(iRec10 & 1073741823);
			int iTemp6 = iSlow22 + iRec12[1];
			int iTemp7 = iSlow23 + iRec11[1] + (iTemp6 >> 24);
			iRec11[0] = iTemp7 & 1073741823;
			iRec12[0] = iTemp6 & 16777215;
			int iRec13 = iTemp7;
			float fTemp8 = float(iRec13 & 1073741823);
			int iTemp9 = iSlow29 + iRec15[1];
			iRec14[0] = ((iTemp0) ? 0 : (iSlow30 + iRec14[1] + (iTemp9 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp0) ? 0 : iTemp9 & 16777215);
			float fTemp10 = fRec2[1] + fTemp2 * (0.4f * (fSlow31 * ftbl0Fb_reeseSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec14[0] >> 6)), 65535))] - (fSlow25 + 2.0f * (1.0f - (((iRec13 > 1073741823) ? fSlow24 * fTemp8 + 1.0f : 9.313226e-10f * fTemp8) + ((iRec10 > 1073741823) ? fSlow17 * fTemp5 + 1.0f : 9.313226e-10f * fTemp5))))) + fRec2[1] * (-0.5f - fTemp2) - fRec3[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp2 * (fTemp2 + 0.5f) + 1.0f));
			fRec2[0] = 2.0f * fTemp10 - fRec2[1];
			float fTemp11 = fRec3[1] + fTemp2 * fTemp10;
			fRec3[0] = 2.0f * fTemp11 - fRec3[1];
			float fRec4 = fTemp11;
			output0[i0] = FAUSTFLOAT(fSlow32 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fConst4 * (fConst2 - fRec1[0]) + 1.0f, 0.9f)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFb_reese()    { return new Fb_reese(); }

/* link with : "" */
static float Fb_acid_faustpower2_f(float value) {
	return value * value;
}
static float Fb_acid_faustpower4_f(float value) {
	return value * value * value * value;
}
static float Fb_acid_faustpower3_f(float value) {
	return value * value * value;
}
class Fb_acid : public dsp {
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
	int iRec7[2];
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst5;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fHslider5;
	float fConst6;
	int iRec8[2];
	int iRec9[2];
	int iRec11[2];
	int iRec12[2];
	float fVec2[2];
	float fConst7;
	int IOTA0;
	float fVec3[4096];
	float fConst8;
	float fRec2[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	FAUSTFLOAT fHslider6;
 public:
	Fb_acid() {}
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.002f * fConst0);
		fConst3 = std::max<float>(1.0f, 0.003f * fConst0);
		fConst4 = 1.0f / fConst3;
		fConst5 = 6.2831855f / fConst0;
		fConst6 = 1.0f / fConst0;
		fConst7 = 0.25f * fConst0;
		fConst8 = 0.5f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.22f);
		fHslider1 = FAUSTFLOAT(0.35f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(0.25f);
		fHslider4 = FAUSTFLOAT(8.0f);
		fEntry0 = FAUSTFLOAT(0.0f);
		fHslider5 = FAUSTFLOAT(2.2e+02f);
		fHslider6 = FAUSTFLOAT(2.0f);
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
			iRec9[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec11[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec12[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec2[l9] = 0.0f;
		}
		IOTA0 = 0;
		for (int l10 = 0; l10 < 4096; l10 = l10 + 1) {
			fVec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec2[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec3[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec4[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec5[l14] = 0.0f;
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
	virtual Fb_acid* clone() {
		return new Fb_acid();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Saw':0;'Square':1}");
		ui_interface->addNumEntry("Wave", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider3, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.00078f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Sweep", &fHslider1, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0007f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider0, FAUSTFLOAT(0.22f), FAUSTFLOAT(0.03f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00197f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Squeak", &fHslider4, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.0143f));
		ui_interface->declare(&fHslider6, "6", "");
		ui_interface->addHorizontalSlider("Dirt", &fHslider6, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.01f));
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
		float fSlow3 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = float(fHslider2);
		float fSlow5 = fSlow4 * float(fHslider1);
		float fSlow6 = float(fHslider3);
		float fSlow7 = float(fHslider4) + -0.70710677f;
		float fSlow8 = 0.0051455377f * fSlow7;
		int iSlow9 = float(fEntry0) >= 1.0f;
		float fSlow10 = float(fHslider5);
		float fSlow11 = std::fabs(fSlow10);
		float fSlow12 = fConst6 * fSlow11;
		float fSlow13 = 1.0737418e+09f * (fSlow12 - std::floor(fSlow12));
		float fSlow14 = std::floor(fSlow13);
		int iSlow15 = int(16777216.0f * (fSlow13 - fSlow14));
		int iSlow16 = int(fSlow14);
		float fSlow17 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow11));
		float fSlow18 = std::max<float>(fSlow10, 23.44895f);
		float fSlow19 = std::max<float>(2e+01f, std::fabs(fSlow18));
		float fSlow20 = fConst6 * fSlow19;
		float fSlow21 = 1.0737418e+09f * (fSlow20 - std::rint(fSlow20));
		float fSlow22 = std::floor(fSlow21);
		int iSlow23 = int(16777216.0f * (fSlow21 - fSlow22));
		int iSlow24 = int(fSlow22);
		float fSlow25 = fConst7 / fSlow19;
		float fSlow26 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst8 / fSlow18));
		int iSlow27 = int(fSlow26);
		int iSlow28 = iSlow27 + 1;
		float fSlow29 = std::floor(fSlow26);
		float fSlow30 = fSlow26 - fSlow29;
		float fSlow31 = fSlow29 + (1.0f - fSlow26);
		float fSlow32 = float(fHslider6) + 1.0f;
		float fSlow33 = 0.8f * fSlow4;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			iRec7[0] = (fSlow0 > fVec1[1]) + (fSlow0 <= fVec1[1]) * (iRec7[1] + (iRec7[1] > 0));
			float fTemp0 = float(iRec7[0]);
			float fTemp1 = std::min<float>(0.95f, fSlow6 + fSlow5 * std::max<float>(0.0f, std::min<float>(fConst4 * fTemp0, fSlow3 * (fConst3 - fTemp0) + 1.0f)));
			float fTemp2 = std::tan(fConst5 * std::pow(1e+01f, 3.0f * fTemp1 + 1.0f));
			float fTemp3 = fTemp2 + 1.0f;
			float fTemp4 = fTemp2 * (1.0f - 0.25f * (fTemp2 / fTemp3)) + 1.0f;
			float fTemp5 = 0.5f * (fRec2[1] * fTemp2 / fTemp3) + fRec3[1];
			float fTemp6 = fTemp2 * fTemp5 / fTemp4;
			float fTemp7 = 0.5f * fTemp6;
			float fTemp8 = fTemp3 * fTemp4;
			float fTemp9 = Fb_acid_faustpower2_f(fTemp2);
			float fTemp10 = fTemp2 * (1.0f - 0.25f * (fTemp2 / fTemp4)) + 1.0f;
			float fTemp11 = fTemp7 + fRec4[1];
			float fTemp12 = fTemp2 * fTemp11 / fTemp10;
			float fTemp13 = fTemp4 * fTemp10;
			float fTemp14 = fTemp2 * (1.0f - 0.5f * (fTemp2 / fTemp10)) + 1.0f;
			float fTemp15 = fTemp12 + fRec5[1];
			float fTemp16 = 17.0f - 9.7f * std::pow(fTemp1, 1e+01f);
			int iTemp17 = iSlow15 + iRec9[1];
			int iTemp18 = iSlow16 + iRec8[1] + (iTemp17 >> 24);
			iRec8[0] = iTemp18 & 1073741823;
			iRec9[0] = iTemp17 & 16777215;
			int iRec10 = iTemp18;
			float fTemp19 = float(iRec10 & 1073741823);
			int iTemp20 = 1 - iVec0[1];
			int iTemp21 = iSlow23 + iRec12[1];
			iRec11[0] = ((iTemp20) ? 0 : (iSlow24 + iRec11[1] + (iTemp21 >> 24)) & 1073741823);
			iRec12[0] = ((iTemp20) ? 0 : iTemp21 & 16777215);
			float fTemp22 = Fb_acid_faustpower2_f(1.1920929e-07f * float(iRec11[0] >> 6) + -1.0f);
			fVec2[0] = fTemp22;
			float fTemp23 = fSlow25 * float(iVec0[1]) * (fTemp22 - fVec2[1]);
			fVec3[IOTA0 & 4095] = fTemp23;
			float fTemp24 = std::max<float>(-1.0f, std::min<float>(1.0f, 1e+02f * ((iSlow9) ? fTemp23 - (fSlow31 * fVec3[(IOTA0 - iSlow27) & 4095] + fSlow30 * fVec3[(IOTA0 - iSlow28) & 4095]) : 2.0f * ((iRec10 > 1073741823) ? fSlow17 * fTemp19 + 1.0f : 9.313226e-10f * fTemp19) + -1.0f - fSlow12)));
			float fTemp25 = fTemp2 * ((1.5f * fTemp24 * (1.0f - 0.33333334f * Fb_acid_faustpower2_f(fTemp24)) - fSlow7 * (fTemp16 * (0.0411643f * fRec2[1] + 0.02058215f * fTemp6 + 0.02058215f * fTemp12 + 0.0051455377f * (Fb_acid_faustpower3_f(fTemp2) * fTemp15 / (fTemp13 * fTemp14))) / fTemp3)) * (0.5f * (fTemp9 / (fTemp10 * fTemp14)) + 1.0f) / (fSlow8 * (Fb_acid_faustpower4_f(fTemp2) * fTemp16 / (fTemp8 * fTemp10 * fTemp14)) + 1.0f) + (fTemp11 + 0.5f * (fTemp2 * fTemp15 / fTemp14)) / fTemp10 - fRec5[1]) / fTemp3;
			float fTemp26 = fTemp2 * (0.5f * ((fRec5[1] + fTemp25) * (0.25f * (fTemp9 / fTemp13) + 1.0f) + (fTemp5 + 0.5f * fTemp12) / fTemp4) - fRec4[1]) / fTemp3;
			float fTemp27 = fTemp2 * (0.5f * ((fRec4[1] + fTemp26) * (0.25f * (fTemp9 / fTemp8) + 1.0f) + (fRec2[1] + fTemp7) / fTemp3) - fRec3[1]) / fTemp3;
			float fTemp28 = fTemp2 * (0.5f * (fRec3[1] + fTemp27) - fRec2[1]) / fTemp3;
			fRec2[0] = fRec2[1] + 2.0f * fTemp28;
			fRec3[0] = fRec3[1] + 2.0f * fTemp27;
			fRec4[0] = fRec4[1] + 2.0f * fTemp26;
			fRec5[0] = fRec5[1] + 2.0f * fTemp25;
			float fRec6 = fRec2[1] + fTemp28;
			output0[i0] = FAUSTFLOAT(fSlow33 * tanhf(fSlow32 * fRec6) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			fVec2[1] = fVec2[0];
			IOTA0 = IOTA0 + 1;
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFb_acid()    { return new Fb_acid(); }

class Fb_slapfm : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	float fConst2;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider0;
	float fConst5;
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst6;
	int iRec3[2];
	int iRec4[2];
	float fConst7;
	float fRec5[2];
	FAUSTFLOAT fHslider2;
	float fConst8;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
 public:
	Fb_slapfm() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.08f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.001f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 0.7f / std::max<float>(1.0f, 1.2f * fConst0);
		fConst5 = 1.0f / fConst0;
		fConst6 = 1.5f / fConst0;
		fConst7 = std::exp(-(2e+01f / fConst0));
		fConst8 = 0.5f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.4f);
		fHslider3 = FAUSTFLOAT(0.35f);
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
			fRec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec3[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec4[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec6[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec7[l9] = 0;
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
	virtual Fb_slapfm* clone() {
		return new Fb_slapfm();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Pop", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Growl", &fHslider3, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0012f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00295f));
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
		int iSlow4 = std::fabs(fSlow3) < 1.1920929e-07f;
		float fSlow5 = ((iSlow4) ? 0.0f : std::exp(-(fConst5 / ((iSlow4) ? 1.0f : fSlow3))));
		float fSlow6 = float(fHslider1);
		float fSlow7 = fConst6 * fSlow6;
		float fSlow8 = 1.0737418e+09f * (fSlow7 - std::rint(fSlow7));
		float fSlow9 = std::floor(fSlow8);
		int iSlow10 = int(16777216.0f * (fSlow8 - fSlow9));
		int iSlow11 = int(fSlow9);
		float fSlow12 = float(fHslider2);
		float fSlow13 = fConst8 * fSlow6;
		float fSlow14 = 1.0737418e+09f * (fSlow13 - std::rint(fSlow13));
		float fSlow15 = std::floor(fSlow14);
		int iSlow16 = int(16777216.0f * (fSlow14 - fSlow15));
		int iSlow17 = int(fSlow15);
		float fSlow18 = float(fHslider3);
		float fSlow19 = float(fHslider4);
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
			int iTemp4 = iSlow10 + iRec4[1];
			iRec3[0] = ((iTemp3) ? 0 : (iSlow11 + iRec3[1] + (iTemp4 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp3) ? 0 : iTemp4 & 16777215);
			float fTemp5 = 5.9604645e-08f * float(iRec3[0] >> 6);
			float fTemp6 = ((fTemp1 > fRec5[1]) ? 0.0f : fConst7);
			fRec5[0] = fTemp1 * (1.0f - fTemp6) + fRec5[1] * fTemp6;
			int iTemp7 = iSlow16 + iRec7[1];
			iRec6[0] = ((iTemp3) ? 0 : (iSlow17 + iRec6[1] + (iTemp7 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp3) ? 0 : iTemp7 & 16777215);
			float fTemp8 = 5.9604645e-08f * float(iRec6[0] >> 6);
			float fTemp9 = fTemp8 + fSlow12 * fRec5[0] * std::sin(6.2831855f * (fTemp5 - std::floor(fTemp5)));
			float fTemp10 = fTemp8 + fSlow18 * std::sin(6.2831855f * (fTemp9 - std::floor(fTemp9))) * (fRec2[0] + 0.2f);
			output0[i0] = FAUSTFLOAT(fSlow19 * std::sin(6.2831855f * (fTemp10 - std::floor(fTemp10))) * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fConst4 * (fConst2 - fRec1[0]) + 1.0f, 0.3f)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fRec5[1] = fRec5[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
		}
	}
};
dsp* makeFb_slapfm()    { return new Fb_slapfm(); }

/* link with : "" */
class Fb_pluck808SIG0 {
  private:
	int iVec2[2];
	int iRec5[2];
  public:
	int getNumInputsFb_pluck808SIG0() {
		return 0;
	}
	int getNumOutputsFb_pluck808SIG0() {
		return 1;
	}
	void instanceInitFb_pluck808SIG0(int sample_rate) {
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iVec2[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec5[l6] = 0;
		}
	}
	void fillFb_pluck808SIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec5[0] = (iVec2[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec2[1] = iVec2[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fb_pluck808SIG0* newFb_pluck808SIG0() { return (Fb_pluck808SIG0*)new Fb_pluck808SIG0(); }
static void deleteFb_pluck808SIG0(Fb_pluck808SIG0* dsp) { delete dsp; }
static float ftbl0Fb_pluck808SIG0[65536];
class Fb_pluck808 : public dsp {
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
	float fRec8[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst5;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fConst6;
	float fRec3[2];
	FAUSTFLOAT fHslider5;
 public:
	Fb_pluck808() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fb_pluck808SIG0* sig0 = newFb_pluck808SIG0();
		sig0->instanceInitFb_pluck808SIG0(sample_rate);
		sig0->fillFb_pluck808SIG0(65536, ftbl0Fb_pluck808SIG0);
		deleteFb_pluck808SIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.08f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.001f * fConst0);
		fConst3 = 1.0f / fConst0;
		fConst4 = std::exp(-(5e+01f / fConst0));
		fConst5 = 0.5f / fConst0;
		fConst6 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.9f);
		fHslider1 = FAUSTFLOAT(1.5f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(2.4e+03f);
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
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec8[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec6[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec7[l9] = 0;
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
	virtual Fb_pluck808* clone() {
		return new Fb_pluck808();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Knock", &fHslider1, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.006f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Dirt", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.014f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider4, FAUSTFLOAT(2.4e+03f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.8f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider0, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.1f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0049f));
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
		float fSlow3 = float(fHslider0);
		int iSlow4 = std::fabs(fSlow3) < 1.1920929e-07f;
		float fSlow5 = ((iSlow4) ? 0.0f : std::exp(-(fConst3 / ((iSlow4) ? 1.0f : fSlow3))));
		float fSlow6 = float(fHslider1);
		float fSlow7 = fConst5 * float(fHslider2);
		float fSlow8 = float(fHslider3) + 1.0f;
		float fSlow9 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * float(fHslider4), 1.5676547f)));
		float fSlow10 = fSlow9 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow9 + 1.0f));
		float fSlow11 = 2.0f * fSlow10;
		float fSlow12 = float(fHslider5);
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
			float fTemp4 = ((fTemp1 > fRec8[1]) ? 0.0f : fConst4);
			fRec8[0] = fTemp1 * (1.0f - fTemp4) + fRec8[1] * fTemp4;
			float fTemp5 = fSlow7 * (fSlow6 * fRec8[0] + 1.0f);
			float fTemp6 = 1.0737418e+09f * (fTemp5 - std::rint(fTemp5));
			float fTemp7 = std::floor(fTemp6);
			int iTemp8 = iRec7[1] + int(16777216.0f * (fTemp6 - fTemp7));
			iRec6[0] = ((iTemp3) ? 0 : (iRec6[1] + int(fTemp7) + (iTemp8 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp3) ? 0 : iTemp8 & 16777215);
			float fTemp9 = tanhf(fSlow8 * ftbl0Fb_pluck808SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))]) - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow11 * fTemp9;
			float fRec4 = fRec3[1] + fSlow10 * fTemp9;
			output0[i0] = FAUSTFLOAT(fSlow12 * fRec4 * fRec2[0] * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec8[1] = fRec8[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFb_pluck808()    { return new Fb_pluck808(); }

static float Fb_rubber_faustpower2_f(float value) {
	return value * value;
}
class Fb_rubber : public dsp {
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
	float fVec3[16384];
	FAUSTFLOAT fHslider3;
	float fRec8[2];
	FAUSTFLOAT fHslider4;
	float fVec4[2];
	float fConst8;
	float fRec5[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider5;
 public:
	Fb_rubber() {}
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
		fConst2 = std::max<float>(1.0f, 0.002f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 0.4f / std::max<float>(1.0f, 0.4f * fConst0);
		fConst5 = 3.1415927f / fConst0;
		fConst6 = 1.0f / fConst0;
		fConst7 = 0.25f * fConst0;
		fConst8 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.2e+03f);
		fHslider1 = FAUSTFLOAT(2.5f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.25f);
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
			iRec6[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec7[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec2[l6] = 0.0f;
		}
		IOTA0 = 0;
		for (int l7 = 0; l7 < 16384; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec8[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec2[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec3[l12] = 0.0f;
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
	virtual Fb_rubber* clone() {
		return new Fb_rubber();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Stretch", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider3, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.02f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00198f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider0, FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(7.85f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Bounce", &fHslider1, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.7f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0083f));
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
		float fSlow8 = std::max<float>(0.5f * float(fHslider2), 23.44895f);
		float fSlow9 = std::max<float>(2e+01f, std::fabs(fSlow8));
		float fSlow10 = fConst6 * fSlow9;
		float fSlow11 = 1.0737418e+09f * (fSlow10 - std::rint(fSlow10));
		float fSlow12 = std::floor(fSlow11);
		int iSlow13 = int(16777216.0f * (fSlow11 - fSlow12));
		int iSlow14 = int(fSlow12);
		float fSlow15 = fConst7 / fSlow9;
		float fSlow16 = float(fHslider3);
		int iSlow17 = std::fabs(fSlow16) < 1.1920929e-07f;
		float fSlow18 = ((iSlow17) ? 0.0f : std::exp(-(fConst6 / ((iSlow17) ? 1.0f : fSlow16))));
		float fSlow19 = 0.45f * float(fHslider4);
		float fSlow20 = fConst0 / fSlow8;
		float fSlow21 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 * (fSlow4 + fSlow3) + 1.0f));
		float fSlow22 = 1.0f / Fb_rubber_faustpower2_f(fSlow5);
		float fSlow23 = 0.8f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow13 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow14 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = Fb_rubber_faustpower2_f(1.1920929e-07f * float(iRec6[0] >> 6) + -1.0f);
			fVec2[0] = fTemp2;
			float fTemp3 = fSlow15 * float(iVec0[1]) * (fTemp2 - fVec2[1]);
			fVec3[IOTA0 & 16383] = fTemp3;
			float fTemp4 = fSlow0 - fVec1[1];
			float fTemp5 = fTemp4 * float(fTemp4 > 0.0f);
			float fTemp6 = ((fTemp5 > fRec8[1]) ? 0.0f : fSlow18);
			fRec8[0] = fTemp5 * (1.0f - fTemp6) + fRec8[1] * fTemp6;
			float fTemp7 = std::max<float>(0.0f, std::min<float>(8191.0f, fSlow20 * (fSlow19 * (1.0f - fRec8[0]) + 0.5f)));
			int iTemp8 = int(fTemp7);
			float fTemp9 = std::floor(fTemp7);
			float fTemp10 = fVec3[(IOTA0 - iTemp8) & 16383] * (fTemp9 + (1.0f - fTemp7)) + (fTemp7 - fTemp9) * fVec3[(IOTA0 - (iTemp8 + 1)) & 16383];
			fVec4[0] = fTemp3 - fTemp10;
			fRec5[0] = fConst8 * fRec5[1] + fTemp3 - (fTemp10 + fVec4[1]);
			float fTemp11 = fRec2[1] + fSlow21 * (fRec5[0] - fSlow7 * (fSlow4 * fRec2[1] + fSlow7 * (fSlow6 * fRec2[1] + fRec3[1])));
			fRec2[0] = 2.0f * fTemp11 - fRec2[1];
			float fTemp12 = fRec3[1] + fSlow6 * fTemp11;
			fRec3[0] = 2.0f * fTemp12 - fRec3[1];
			float fRec4 = fSlow22 * fTemp12;
			output0[i0] = FAUSTFLOAT(fSlow23 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fConst4 * (fConst2 - fRec1[0]) + 1.0f, 0.6f)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fVec2[1] = fVec2[0];
			IOTA0 = IOTA0 + 1;
			fRec8[1] = fRec8[0];
			fVec4[1] = fVec4[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFb_rubber()    { return new Fb_rubber(); }

/* link with : "" */
class Fb_growlSIG0 {
  private:
	int iVec2[2];
	int iRec5[2];
  public:
	int getNumInputsFb_growlSIG0() {
		return 0;
	}
	int getNumOutputsFb_growlSIG0() {
		return 1;
	}
	void instanceInitFb_growlSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec5[l5] = 0;
		}
	}
	void fillFb_growlSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec5[0] = (iVec2[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec2[1] = iVec2[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fb_growlSIG0* newFb_growlSIG0() { return (Fb_growlSIG0*)new Fb_growlSIG0(); }
static void deleteFb_growlSIG0(Fb_growlSIG0* dsp) { delete dsp; }
static float ftbl0Fb_growlSIG0[65536];
static float Fb_growl_faustpower2_f(float value) {
	return value * value;
}
class Fb_growl : public dsp {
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
	float fConst4;
	FAUSTFLOAT fHslider2;
	int iRec8[2];
	int iRec9[2];
	float fVec3[2];
	float fConst5;
	int IOTA0;
	float fVec4[4096];
	float fConst6;
	int iRec10[2];
	int iRec11[2];
	float fRec2[2];
	float fRec3[2];
	float fRec13[2];
	float fRec14[2];
	float fConst7;
	float fRec16[2];
	float fRec17[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
 public:
	Fb_growl() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fb_growlSIG0* sig0 = newFb_growlSIG0();
		sig0->instanceInitFb_growlSIG0(sample_rate);
		sig0->fillFb_growlSIG0(65536, ftbl0Fb_growlSIG0);
		deleteFb_growlSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.08f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.01f * fConst0);
		fConst3 = 1.0f / fConst0;
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 0.25f * fConst0;
		fConst6 = 0.5f * fConst0;
		fConst7 = 942.4778f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(3.0f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(2.0f);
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
			fRec2[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec3[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec13[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec14[l17] = 0.0f;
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
	virtual Fb_growl* clone() {
		return new Fb_growl();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Dirt", &fHslider3, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Yawns", &fHslider0, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0119f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Mouth", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow9 = 1.5e+02f * fSlow8;
		float fSlow10 = 0.5f * float(fHslider2);
		float fSlow11 = std::fabs(fSlow10);
		float fSlow12 = fConst3 * fSlow11;
		float fSlow13 = std::max<float>(fSlow10, 23.44895f);
		float fSlow14 = std::max<float>(2e+01f, std::fabs(fSlow13));
		float fSlow15 = fConst3 * fSlow14;
		float fSlow16 = 1.0737418e+09f * (fSlow15 - std::rint(fSlow15));
		float fSlow17 = std::floor(fSlow16);
		int iSlow18 = int(16777216.0f * (fSlow16 - fSlow17));
		int iSlow19 = int(fSlow17);
		float fSlow20 = fConst5 / fSlow14;
		float fSlow21 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fSlow13));
		int iSlow22 = int(fSlow21);
		int iSlow23 = iSlow22 + 1;
		float fSlow24 = std::floor(fSlow21);
		float fSlow25 = fSlow21 - fSlow24;
		float fSlow26 = fSlow24 + (1.0f - fSlow21);
		float fSlow27 = 1.0737418e+09f * (fSlow12 - std::floor(fSlow12));
		float fSlow28 = std::floor(fSlow27);
		int iSlow29 = int(16777216.0f * (fSlow27 - fSlow28));
		int iSlow30 = int(fSlow28);
		float fSlow31 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow11));
		float fSlow32 = 7.5e+02f * fSlow8;
		float fSlow33 = float(fHslider3) + 1.0f;
		float fSlow34 = 0.8f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow6 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow7 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = ftbl0Fb_growlSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))] + 1.0f;
			float fTemp3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * (2.5e+03f - fSlow9 * fTemp2), 1.5676547f)));
			int iTemp4 = iSlow18 + iRec9[1];
			iRec8[0] = ((iTemp0) ? 0 : (iSlow19 + iRec8[1] + (iTemp4 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp0) ? 0 : iTemp4 & 16777215);
			float fTemp5 = Fb_growl_faustpower2_f(1.1920929e-07f * float(iRec8[0] >> 6) + -1.0f);
			fVec3[0] = fTemp5;
			float fTemp6 = fSlow20 * float(iVec0[1]) * (fTemp5 - fVec3[1]);
			fVec4[IOTA0 & 4095] = fTemp6;
			int iTemp7 = iSlow29 + iRec11[1];
			int iTemp8 = iSlow30 + iRec10[1] + (iTemp7 >> 24);
			iRec10[0] = iTemp8 & 1073741823;
			iRec11[0] = iTemp7 & 16777215;
			int iRec12 = iTemp8;
			float fTemp9 = float(iRec12 & 1073741823);
			float fTemp10 = 0.6f * (2.0f * ((iRec12 > 1073741823) ? fSlow31 * fTemp9 + 1.0f : 9.313226e-10f * fTemp9) + fTemp6 + (-1.0f - (fSlow26 * fVec4[(IOTA0 - iSlow22) & 4095] + fSlow25 * fVec4[(IOTA0 - iSlow23) & 4095])) - fSlow12);
			float fTemp11 = fRec2[1] + fTemp3 * (fTemp10 + fRec2[1] * (-0.14285715f - fTemp3) - fRec3[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp3 * (fTemp3 + 0.14285715f) + 1.0f));
			fRec2[0] = 2.0f * fTemp11 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fTemp3 * fTemp11) - fRec3[1];
			float fRec4 = 0.4f * fTemp11;
			float fTemp12 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * (fSlow32 * fTemp2 + 9e+02f), 1.5676547f)));
			float fTemp13 = fRec13[1] + fTemp12 * (fTemp10 + fRec13[1] * (-0.16666667f - fTemp12) - fRec14[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp12 * (fTemp12 + 0.16666667f) + 1.0f));
			fRec13[0] = 2.0f * fTemp13 - fRec13[1];
			fRec14[0] = 2.0f * (fRec14[1] + fTemp12 * fTemp13) - fRec14[1];
			float fRec15 = 0.8f * fTemp13;
			float fTemp14 = std::tan(std::max<float>(0.0f, std::min<float>(fConst7 * (fSlow8 * fTemp2 + 1.0f), 1.5676547f)));
			float fTemp15 = fRec16[1] + fTemp14 * (fTemp10 + fRec16[1] * (-0.2f - fTemp14) - fRec17[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp14 * (fTemp14 + 0.2f) + 1.0f));
			fRec16[0] = 2.0f * fTemp15 - fRec16[1];
			fRec17[0] = 2.0f * (fRec17[1] + fTemp14 * fTemp15) - fRec17[1];
			float fRec18 = fTemp15;
			output0[i0] = FAUSTFLOAT(fSlow34 * tanhf(fSlow33 * (fRec18 + fRec15 + fRec4)) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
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
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
		}
	}
};
dsp* makeFb_growl()    { return new Fb_growl(); }

class Fb_foldbassSIG0 {
  private:
	int iVec2[2];
	int iRec6[2];
  public:
	int getNumInputsFb_foldbassSIG0() {
		return 0;
	}
	int getNumOutputsFb_foldbassSIG0() {
		return 1;
	}
	void instanceInitFb_foldbassSIG0(int sample_rate) {
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iVec2[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec6[l6] = 0;
		}
	}
	void fillFb_foldbassSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec6[0] = (iVec2[1] + iRec6[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec6[0]));
			iVec2[1] = iVec2[0];
			iRec6[1] = iRec6[0];
		}
	}
};
static Fb_foldbassSIG0* newFb_foldbassSIG0() { return (Fb_foldbassSIG0*)new Fb_foldbassSIG0(); }
static void deleteFb_foldbassSIG0(Fb_foldbassSIG0* dsp) { delete dsp; }
static float ftbl0Fb_foldbassSIG0[65536];
class Fb_foldbass : public dsp {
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
	int iRec5[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst5;
	int iRec7[2];
	int iRec8[2];
	FAUSTFLOAT fHslider3;
	float fVec3[2];
	float fConst6;
	float fRec4[2];
	float fConst8;
	float fConst9;
	float fRec2[2];
	FAUSTFLOAT fHslider4;
 public:
	Fb_foldbass() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fb_foldbassSIG0* sig0 = newFb_foldbassSIG0();
		sig0->instanceInitFb_foldbassSIG0(sample_rate);
		sig0->fillFb_foldbassSIG0(65536, ftbl0Fb_foldbassSIG0);
		deleteFb_foldbassSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.003f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 0.1f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst5 = 0.5f / fConst0;
		fConst6 = std::pow(0.995f, 4.41e+04f / fConst0);
		float fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(15707.963f / fConst0, 1.5676547f)));
		fConst8 = fConst7 * std::min<float>(3.4028235e+38f, 1.0f / (fConst7 + 1.0f));
		fConst9 = 2.0f * fConst8;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.35f);
		fHslider1 = FAUSTFLOAT(4.0f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.15f);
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
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec7[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec8[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec3[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec4[l10] = 0.0f;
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
	virtual Fb_foldbass* clone() {
		return new Fb_foldbass();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Folds", &fHslider1, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.014f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider0, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.03f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00297f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Offset", &fHslider3, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow5 = fConst5 * float(fHslider2);
		float fSlow6 = 1.0737418e+09f * (fSlow5 - std::rint(fSlow5));
		float fSlow7 = std::floor(fSlow6);
		int iSlow8 = int(16777216.0f * (fSlow6 - fSlow7));
		int iSlow9 = int(fSlow7);
		float fSlow10 = float(fHslider3);
		float fSlow11 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			iRec5[0] = (iRec5[1] + (iRec5[1] > 0)) * (fSlow0 <= fVec1[1]) + (fSlow0 > fVec1[1]);
			float fTemp0 = float(iRec5[0]);
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow8 + iRec8[1];
			iRec7[0] = ((iTemp1) ? 0 : (iSlow9 + iRec7[1] + (iTemp2 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = fSlow10 + ftbl0Fb_foldbassSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec7[0] >> 6)), 65535))] * (fSlow4 * (std::max<float>(0.0f, std::min<float>(fConst3 * fTemp0, fSlow3 * (fConst2 - fTemp0) + 1.0f)) + 0.15f) + 0.3f);
			float fTemp4 = std::fabs(0.25f * (fTemp3 + 1.0f) - std::floor(0.25f * fTemp3 + 0.75f)) + -0.25f;
			fVec3[0] = fTemp4;
			fRec4[0] = fConst6 * fRec4[1] + 4.0f * (fTemp4 - fVec3[1]);
			float fTemp5 = fRec4[0] - fRec2[1];
			fRec2[0] = fRec2[1] + fConst9 * fTemp5;
			float fRec3 = fRec2[1] + fConst8 * fTemp5;
			output0[i0] = FAUSTFLOAT(fSlow11 * fRec3 * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fConst4 * (fConst2 - fRec1[0]) + 1.0f, 0.9f)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			fVec3[1] = fVec3[0];
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFb_foldbass()    { return new Fb_foldbass(); }

/* link with : "" */
class Fb_syncSIG0 {
  private:
	int iVec2[2];
	int iRec5[2];
  public:
	int getNumInputsFb_syncSIG0() {
		return 0;
	}
	int getNumOutputsFb_syncSIG0() {
		return 1;
	}
	void instanceInitFb_syncSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec5[l5] = 0;
		}
	}
	void fillFb_syncSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec5[0] = (iVec2[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec2[1] = iVec2[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fb_syncSIG0* newFb_syncSIG0() { return (Fb_syncSIG0*)new Fb_syncSIG0(); }
static void deleteFb_syncSIG0(Fb_syncSIG0* dsp) { delete dsp; }
static float ftbl0Fb_syncSIG0[65536];
class Fb_sync : public dsp {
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
	int iRec6[2];
	int iRec7[2];
	float fVec3[2];
	FAUSTFLOAT fHslider2;
	int iRec10[2];
	float fConst7;
	float fConst8;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	int iRec8[2];
	int iRec9[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider5;
 public:
	Fb_sync() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fb_syncSIG0* sig0 = newFb_syncSIG0();
		sig0->instanceInitFb_syncSIG0(sample_rate);
		sig0->fillFb_syncSIG0(65536, ftbl0Fb_syncSIG0);
		deleteFb_syncSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.08f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.002f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 0.2f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst5 = 3.1415927f / fConst0;
		fConst6 = 0.5f / fConst0;
		fConst7 = std::max<float>(1.0f, 0.001f * fConst0);
		fConst8 = 1.0f / fConst7;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(3.5e+03f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(0.3f);
		fHslider4 = FAUSTFLOAT(3.0f);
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
			fVec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec10[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec8[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec9[l11] = 0;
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
	virtual Fb_sync* clone() {
		return new Fb_sync();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Rip", &fHslider4, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.009f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider3, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.03f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00297f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Sub", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(3.5e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.7f));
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
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider0), 1.5676547f)));
		float fSlow4 = fSlow3 + 1.4142135f;
		float fSlow5 = fConst6 * float(fHslider1);
		float fSlow6 = 1.0737418e+09f * (fSlow5 - std::rint(fSlow5));
		float fSlow7 = std::floor(fSlow6);
		int iSlow8 = int(16777216.0f * (fSlow6 - fSlow7));
		int iSlow9 = int(fSlow7);
		float fSlow10 = float(fHslider2);
		float fSlow11 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider3));
		float fSlow12 = float(fHslider4);
		float fSlow13 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 * fSlow4 + 1.0f));
		float fSlow14 = 2.0f * fSlow13;
		float fSlow15 = 2.0f * fSlow3;
		float fSlow16 = 0.8f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow8 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow9 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec6[0] >> 6);
			fVec3[0] = fTemp2;
			int iTemp3 = iTemp0 | ((5.9604645e-08f * (fTemp2 - fVec3[1])) < 0.0f);
			iRec10[0] = (fSlow0 > fVec1[1]) + (fSlow0 <= fVec1[1]) * (iRec10[1] + (iRec10[1] > 0));
			float fTemp4 = float(iRec10[0]);
			float fTemp5 = fSlow5 * (fSlow12 * std::max<float>(0.0f, std::min<float>(fConst8 * fTemp4, fSlow11 * (fConst7 - fTemp4) + 1.0f)) + 1.0f);
			float fTemp6 = 1.0737418e+09f * (fTemp5 - std::rint(fTemp5));
			float fTemp7 = std::floor(fTemp6);
			int iTemp8 = iRec9[1] + int(16777216.0f * (fTemp6 - fTemp7));
			iRec8[0] = ((iTemp3) ? 0 : (iRec8[1] + int(fTemp7) + (iTemp8 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp3) ? 0 : iTemp8 & 16777215);
			float fTemp9 = tanhf(ftbl0Fb_syncSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec8[0] >> 6)), 65535))] + fSlow10 * ftbl0Fb_syncSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * fTemp2), 65535))]);
			float fTemp10 = fTemp9 - (fSlow4 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fSlow14 * fTemp10;
			float fTemp11 = fRec2[1] + fSlow13 * fTemp10;
			fRec3[0] = fRec3[1] + fSlow15 * fTemp11;
			float fRec4 = fRec3[1] + fSlow3 * fTemp11;
			output0[i0] = FAUSTFLOAT(fSlow16 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fConst4 * (fConst2 - fRec1[0]) + 1.0f, 0.8f)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fVec3[1] = fVec3[0];
			iRec10[1] = iRec10[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFb_sync()    { return new Fb_sync(); }

/* link with : "" */
static float Fb_upright_faustpower2_f(float value) {
	return value * value;
}
class Fb_upright : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	float fConst2;
	float fRec2[2];
	float fConst6;
	int iRec6[2];
	float fRec5[4];
	float fConst7;
	float fRec7[2];
	int IOTA0;
	FAUSTFLOAT fHslider0;
	float fConst8;
	FAUSTFLOAT fHslider1;
	float fVec1[2];
	FAUSTFLOAT fHslider2;
	float fRec4[16384];
	float fConst10;
	float fConst11;
	float fRec3[2];
	float fRec8[2];
	float fConst15;
	float fConst17;
	float fConst18;
	float fRec9[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
 public:
	Fb_upright() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.12f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.001f * fConst0);
		float fConst3 = tanhf(43.17347f / fConst0);
		float fConst4 = Fb_upright_faustpower2_f(fConst3);
		float fConst5 = fConst4 + Fb_upright_faustpower2_f(std::sin(615.75214f / fConst0)) * (1.0f - fConst4);
		fConst6 = std::min<float>(fConst3 / fConst5, 3.4028235e+38f) + 1.0f;
		fConst7 = std::exp(-(166.66667f / fConst0));
		fConst8 = 2.0f * fConst0;
		float fConst9 = Fb_upright_faustpower2_f(fConst3 + 1.0f);
		fConst10 = std::min<float>(1102.5f * (fConst9 / (fConst0 * fConst5)), 3.4028235e+38f);
		fConst11 = std::min<float>(4.0f * (fConst5 / fConst9), 3.4028235e+38f);
		float fConst12 = tanhf(34.538776f / fConst0);
		float fConst13 = Fb_upright_faustpower2_f(fConst12);
		float fConst14 = fConst13 + Fb_upright_faustpower2_f(std::sin(307.87607f / fConst0)) * (1.0f - fConst13);
		fConst15 = std::min<float>(fConst12 / fConst14, 3.4028235e+38f) + 1.0f;
		float fConst16 = Fb_upright_faustpower2_f(fConst12 + 1.0f);
		fConst17 = std::min<float>(1653.75f * (fConst16 / (fConst0 * fConst14)), 3.4028235e+38f);
		fConst18 = std::min<float>(4.0f * (fConst14 / fConst16), 3.4028235e+38f);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.35f);
		fHslider2 = FAUSTFLOAT(1.6f);
		fHslider3 = FAUSTFLOAT(0.8f);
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
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec6[l4] = 0;
		}
		for (int l5 = 0; l5 < 4; l5 = l5 + 1) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
		}
		IOTA0 = 0;
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec1[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 16384; l8 = l8 + 1) {
			fRec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec3[l9] = 0.0f;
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
	virtual Fb_upright* clone() {
		return new Fb_upright();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.2f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0058f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Bright", &fHslider1, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Wood", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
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
		float fSlow4 = float(fHslider1);
		float fSlow5 = std::max<float>(3.0f, fSlow4 + fConst8 / fSlow3 + -3.5f);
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
		float fSlow28 = 0.5f * std::pow(0.001f, 2.0f / (fSlow3 * float(fHslider2)));
		float fSlow29 = float(fHslider3);
		float fSlow30 = 1.6f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			fRec2[0] = fRec2[1] + fRec3[1];
			iRec6[0] = 1103515245 * iRec6[1] + 12345;
			fRec5[0] = 0.5221894f * fRec5[3] + 4.656613e-10f * float(iRec6[0]) + 2.494956f * fRec5[1] - 2.0172658f * fRec5[2];
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec7[1]) ? 0.0f : fConst7);
			fRec7[0] = fTemp1 * (1.0f - fTemp2) + fRec7[1] * fTemp2;
			float fTemp3 = fSlow25 * (fSlow10 * (fSlow11 * (fSlow24 * fRec4[(IOTA0 - iSlow23) & 16383] - fSlow22 * fRec4[(IOTA0 - iSlow21) & 16383]) + fSlow20 * fRec4[(IOTA0 - iSlow19) & 16383]) - fSlow18 * fRec4[(IOTA0 - iSlow17) & 16383]) + fSlow16 * fRec4[(IOTA0 - iSlow8) & 16383];
			fVec1[0] = fTemp3;
			fRec4[IOTA0 & 16383] = fSlow28 * (fSlow27 * fTemp3 + fSlow26 * fVec1[1]) + 2.0f * fRec7[0] * (0.049922034f * fRec5[0] + 0.0506127f * fRec5[2] - (0.095993534f * fRec5[1] + 0.004408786f * fRec5[3]));
			float fTemp4 = fRec4[IOTA0 & 16383];
			float fTemp5 = fTemp4 + fRec4[(IOTA0 - 1) & 16383];
			fRec3[0] = fRec3[1] + fConst11 * (fConst10 * fTemp5 - (fRec2[1] + fConst6 * fRec3[1]));
			fRec8[0] = fRec8[1] + fRec9[1];
			fRec9[0] = fRec9[1] + fConst18 * (fConst17 * fTemp5 - (fRec8[1] + fConst15 * fRec9[1]));
			output0[i0] = FAUSTFLOAT(fSlow30 * (fTemp4 + fSlow29 * (fRec9[0] + fRec3[0])) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			iRec6[1] = iRec6[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec5[j0] = fRec5[j0 - 1];
			}
			fRec7[1] = fRec7[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec3[1] = fRec3[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFb_upright()    { return new Fb_upright(); }

/* link with : "" */
class Fb_organSIG0 {
  private:
	int iVec2[2];
	int iRec4[2];
  public:
	int getNumInputsFb_organSIG0() {
		return 0;
	}
	int getNumOutputsFb_organSIG0() {
		return 1;
	}
	void instanceInitFb_organSIG0(int sample_rate) {
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iVec2[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec4[l7] = 0;
		}
	}
	void fillFb_organSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec4[0] = (iVec2[1] + iRec4[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec4[0]));
			iVec2[1] = iVec2[0];
			iRec4[1] = iRec4[0];
		}
	}
};
static Fb_organSIG0* newFb_organSIG0() { return (Fb_organSIG0*)new Fb_organSIG0(); }
static void deleteFb_organSIG0(Fb_organSIG0* dsp) { delete dsp; }
static float ftbl0Fb_organSIG0[65536];
class Fb_organ : public dsp {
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
	int iRec2[2];
	float fConst4;
	float fRec3[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst5;
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fHslider3;
	float fConst6;
	int iRec7[2];
	int iRec8[2];
	FAUSTFLOAT fHslider4;
	float fConst7;
	int iRec9[2];
	int iRec10[2];
	FAUSTFLOAT fHslider5;
 public:
	Fb_organ() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fb_organSIG0* sig0 = newFb_organSIG0();
		sig0->instanceInitFb_organSIG0(sample_rate);
		sig0->fillFb_organSIG0(65536, ftbl0Fb_organSIG0);
		deleteFb_organSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.05f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.002f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = std::exp(-(2.5e+02f / fConst0));
		fConst5 = 1.5f / fConst0;
		fConst6 = 1.0f / fConst0;
		fConst7 = 0.5f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.3f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(0.5f);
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
			fRec3[l5] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec5[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec6[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec7[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec8[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec9[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec10[l13] = 0;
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
	virtual Fb_organ* clone() {
		return new Fb_organ();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Octave", &fHslider4, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Fifth", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Click", &fHslider1, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00395f));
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
		float fSlow3 = 0.5f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = 4.656613e-10f * float(fHslider1);
		float fSlow5 = float(fHslider2);
		float fSlow6 = fConst5 * fSlow5;
		float fSlow7 = 1.0737418e+09f * (fSlow6 - std::rint(fSlow6));
		float fSlow8 = std::floor(fSlow7);
		int iSlow9 = int(16777216.0f * (fSlow7 - fSlow8));
		int iSlow10 = int(fSlow8);
		float fSlow11 = float(fHslider3);
		float fSlow12 = fConst6 * fSlow5;
		float fSlow13 = 1.0737418e+09f * (fSlow12 - std::rint(fSlow12));
		float fSlow14 = std::floor(fSlow13);
		int iSlow15 = int(16777216.0f * (fSlow13 - fSlow14));
		int iSlow16 = int(fSlow14);
		float fSlow17 = float(fHslider4);
		float fSlow18 = fConst7 * fSlow5;
		float fSlow19 = 1.0737418e+09f * (fSlow18 - std::rint(fSlow18));
		float fSlow20 = std::floor(fSlow19);
		int iSlow21 = int(16777216.0f * (fSlow19 - fSlow20));
		int iSlow22 = int(fSlow20);
		float fSlow23 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			iRec2[0] = 1103515245 * iRec2[1] + 12345;
			float fTemp0 = fSlow0 - fVec1[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec3[1]) ? 0.0f : fConst4);
			fRec3[0] = fTemp1 * (1.0f - fTemp2) + fRec3[1] * fTemp2;
			int iTemp3 = 1 - iVec0[1];
			int iTemp4 = iSlow9 + iRec6[1];
			iRec5[0] = ((iTemp3) ? 0 : (iSlow10 + iRec5[1] + (iTemp4 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp3) ? 0 : iTemp4 & 16777215);
			int iTemp5 = iSlow15 + iRec8[1];
			iRec7[0] = ((iTemp3) ? 0 : (iSlow16 + iRec7[1] + (iTemp5 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp3) ? 0 : iTemp5 & 16777215);
			int iTemp6 = iSlow21 + iRec10[1];
			iRec9[0] = ((iTemp3) ? 0 : (iSlow22 + iRec9[1] + (iTemp6 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp3) ? 0 : iTemp6 & 16777215);
			output0[i0] = FAUSTFLOAT(fSlow23 * tanhf(0.6f * (ftbl0Fb_organSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec9[0] >> 6)), 65535))] + fSlow17 * ftbl0Fb_organSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec7[0] >> 6)), 65535))] + fSlow11 * ftbl0Fb_organSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec5[0] >> 6)), 65535))] + fSlow4 * fRec3[0] * float(iRec2[0]))) * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fSlow3 * (fConst2 - fRec1[0]) + 1.0f, 0.5f)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec2[1] = iRec2[0];
			fRec3[1] = fRec3[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
		}
	}
};
dsp* makeFb_organ()    { return new Fb_organ(); }

class Fb_noisebassSIG0 {
  private:
	int iVec2[2];
	int iRec2[2];
  public:
	int getNumInputsFb_noisebassSIG0() {
		return 0;
	}
	int getNumOutputsFb_noisebassSIG0() {
		return 1;
	}
	void instanceInitFb_noisebassSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
	}
	void fillFb_noisebassSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec2[0] = (iVec2[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fb_noisebassSIG0* newFb_noisebassSIG0() { return (Fb_noisebassSIG0*)new Fb_noisebassSIG0(); }
static void deleteFb_noisebassSIG0(Fb_noisebassSIG0* dsp) { delete dsp; }
static float ftbl0Fb_noisebassSIG0[65536];
class Fb_noisebass : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	float fConst2;
	float fConst3;
	float fConst4;
	int iConst8;
	int iConst9;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst10;
	FAUSTFLOAT fHslider2;
	int iRec8[2];
	float fRec5[2];
	float fRec6[2];
	FAUSTFLOAT fHslider3;
	float fConst11;
	int iRec9[2];
	int iRec10[2];
	FAUSTFLOAT fHslider4;
 public:
	Fb_noisebass() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fb_noisebassSIG0* sig0 = newFb_noisebassSIG0();
		sig0->instanceInitFb_noisebassSIG0(sample_rate);
		sig0->fillFb_noisebassSIG0(65536, ftbl0Fb_noisebassSIG0);
		deleteFb_noisebassSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.12f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.01f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 0.1f / std::max<float>(1.0f, 0.2f * fConst0);
		float fConst5 = 5.0f / fConst0;
		float fConst6 = 1.0737418e+09f * (fConst5 - std::rint(fConst5));
		float fConst7 = std::floor(fConst6);
		iConst8 = int(16777216.0f * (fConst6 - fConst7));
		iConst9 = int(fConst7);
		fConst10 = 3.1415927f / fConst0;
		fConst11 = 0.5f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(6.0f);
		fHslider2 = FAUSTFLOAT(12.0f);
		fHslider3 = FAUSTFLOAT(0.6f);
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
			iRec8[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec5[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec6[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec9[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec10[l12] = 0;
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
	virtual Fb_noisebass* clone() {
		return new Fb_noisebass();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Station", &fHslider1, FAUSTFLOAT(6.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.023f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider2, FAUSTFLOAT(12.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.039f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Static", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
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
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst10 * float(fHslider1) * fSlow3, 1.5676547f)));
		float fSlow5 = 1.0f / float(fHslider2);
		float fSlow6 = std::max<float>(std::fabs(fSlow5), 1.0f);
		float fSlow7 = fSlow6 * fSlow4;
		float fSlow8 = 1.0f / fSlow6;
		float fSlow9 = fSlow7 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 * (fSlow5 + fSlow4) + 1.0f));
		float fSlow10 = float(fHslider3);
		float fSlow11 = fConst11 * fSlow3;
		float fSlow12 = 1.0737418e+09f * (fSlow11 - std::rint(fSlow11));
		float fSlow13 = std::floor(fSlow12);
		int iSlow14 = int(16777216.0f * (fSlow12 - fSlow13));
		int iSlow15 = int(fSlow13);
		float fSlow16 = 0.8f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iConst8 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iConst9 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			float fTemp2 = fRec5[1] + fSlow9 * (4.656613e-10f * float(iRec8[0]) - fSlow8 * (fSlow5 * fRec5[1] + fSlow8 * (fSlow7 * fRec5[1] + fRec6[1])));
			fRec5[0] = 2.0f * fTemp2 - fRec5[1];
			fRec6[0] = 2.0f * (fRec6[1] + fSlow7 * fTemp2) - fRec6[1];
			float fRec7 = fSlow8 * fTemp2;
			int iTemp3 = iSlow14 + iRec10[1];
			iRec9[0] = ((iTemp0) ? 0 : (iSlow15 + iRec9[1] + (iTemp3 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp0) ? 0 : iTemp3 & 16777215);
			output0[i0] = FAUSTFLOAT(fSlow16 * (ftbl0Fb_noisebassSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec9[0] >> 6)), 65535))] + fSlow10 * fRec7 * (0.3f * ftbl0Fb_noisebassSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))] + 0.7f)) * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fConst4 * (fConst2 - fRec1[0]) + 1.0f, 0.9f)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			iRec8[1] = iRec8[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
		}
	}
};
dsp* makeFb_noisebass()    { return new Fb_noisebass(); }

/* link with : "" */
class Fk_epianoSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFk_epianoSIG0() {
		return 0;
	}
	int getNumOutputsFk_epianoSIG0() {
		return 1;
	}
	void instanceInitFk_epianoSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFk_epianoSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fk_epianoSIG0* newFk_epianoSIG0() { return (Fk_epianoSIG0*)new Fk_epianoSIG0(); }
static void deleteFk_epianoSIG0(Fk_epianoSIG0* dsp) { delete dsp; }
static float ftbl0Fk_epianoSIG0[65536];
class Fk_epiano : public dsp {
 private:
	int iVec1[2];
	int fSampleRate;
	float fConst0;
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
	float fConst8;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst9;
	int iRec6[2];
	int iRec7[2];
	float fConst10;
	float fRec8[2];
	int iRec9[2];
	int iRec10[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fVec3[2];
	float fConst11;
	float fRec5[2];
 public:
	Fk_epiano() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fk_epianoSIG0* sig0 = newFk_epianoSIG0();
		sig0->instanceInitFk_epianoSIG0(sample_rate);
		sig0->fillFk_epianoSIG0(65536, ftbl0Fk_epianoSIG0);
		deleteFk_epianoSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 4.7f / fConst0;
		float fConst2 = 1.0737418e+09f * (fConst1 - std::rint(fConst1));
		float fConst3 = std::floor(fConst2);
		iConst4 = int(16777216.0f * (fConst2 - fConst3));
		iConst5 = int(fConst3);
		fConst6 = 1.0f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst7 = std::max<float>(1.0f, 0.001f * fConst0);
		fConst8 = 1.0f / fConst7;
		fConst9 = 1.0f / fConst0;
		fConst10 = std::exp(-(4.0f / fConst0));
		fConst11 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.2f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(2.2f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(7.0f);
		fHslider4 = FAUSTFLOAT(0.8f);
		fHslider5 = FAUSTFLOAT(1.2f);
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
			iRec6[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec7[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec8[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec9[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec10[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fVec3[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec5[l14] = 0.0f;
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
	virtual Fk_epiano* clone() {
		return new Fk_epiano();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Tine", &fHslider3, FAUSTFLOAT(7.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider5, "2", "");
		ui_interface->addHorizontalSlider("Bark", &fHslider5, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.004f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider1, FAUSTFLOAT(2.2f), FAUSTFLOAT(0.2f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0078f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Tremolo", &fHslider0, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow4 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow5 = float(fHslider2);
		float fSlow6 = fConst9 * float(fHslider3) * fSlow5;
		float fSlow7 = 1.0737418e+09f * (fSlow6 - std::rint(fSlow6));
		float fSlow8 = std::floor(fSlow7);
		int iSlow9 = int(16777216.0f * (fSlow7 - fSlow8));
		int iSlow10 = int(fSlow8);
		float fSlow11 = fConst9 * fSlow5;
		float fSlow12 = 1.0737418e+09f * (fSlow11 - std::rint(fSlow11));
		float fSlow13 = std::floor(fSlow12);
		int iSlow14 = int(16777216.0f * (fSlow12 - fSlow13));
		int iSlow15 = int(fSlow13);
		float fSlow16 = float(fHslider4);
		float fSlow17 = float(fHslider5) * fSlow16 + 0.4f;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iConst4 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iConst5 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			fVec2[0] = fSlow1;
			iRec3[0] = iSlow2 * (iRec3[1] + 1);
			fRec4[0] = fSlow3 + fRec4[1] * float(fVec2[1] >= fSlow1);
			int iTemp2 = iSlow9 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow10 + iRec6[1] + (iTemp2 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp2 & 16777215);
			float fTemp3 = 5.9604645e-08f * float(iRec6[0] >> 6);
			float fTemp4 = fSlow1 - fVec2[1];
			float fTemp5 = fTemp4 * float(fTemp4 > 0.0f);
			float fTemp6 = ((fTemp5 > fRec8[1]) ? 0.0f : fConst10);
			fRec8[0] = fTemp5 * (1.0f - fTemp6) + fRec8[1] * fTemp6;
			int iTemp7 = iSlow14 + iRec10[1];
			iRec9[0] = ((iTemp0) ? 0 : (iSlow15 + iRec9[1] + (iTemp7 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp0) ? 0 : iTemp7 & 16777215);
			float fTemp8 = 5.9604645e-08f * float(iRec9[0] >> 6);
			float fTemp9 = tanhf(fSlow17 * (std::sin(6.2831855f * (fTemp8 - std::floor(fTemp8))) + 0.25f * fRec8[0] * std::sin(6.2831855f * (fTemp3 - std::floor(fTemp3)))) + 0.25f);
			fVec3[0] = fTemp9;
			fRec5[0] = fConst11 * fRec5[1] + fTemp9 - fVec3[1];
			output0[i0] = FAUSTFLOAT(fSlow16 * fRec5[0] * std::max<float>(0.0f, std::min<float>(fConst8 * fRec4[0], std::max<float>(fSlow4 * (fConst7 - fRec4[0]) + 1.0f, 0.0f)) * (1.0f - fConst6 * float(iRec3[0]))) * (1.0f - fSlow0 * (ftbl0Fk_epianoSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))] + 1.0f)));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fVec2[1] = fVec2[0];
			iRec3[1] = iRec3[0];
			fRec4[1] = fRec4[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fRec8[1] = fRec8[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			fVec3[1] = fVec3[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFk_epiano()    { return new Fk_epiano(); }

class Fk_reedSIG0 {
  private:
	int iVec2[2];
	int iRec5[2];
  public:
	int getNumInputsFk_reedSIG0() {
		return 0;
	}
	int getNumOutputsFk_reedSIG0() {
		return 1;
	}
	void instanceInitFk_reedSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec5[l5] = 0;
		}
	}
	void fillFk_reedSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec5[0] = (iVec2[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec2[1] = iVec2[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fk_reedSIG0* newFk_reedSIG0() { return (Fk_reedSIG0*)new Fk_reedSIG0(); }
static void deleteFk_reedSIG0(Fk_reedSIG0* dsp) { delete dsp; }
static float ftbl0Fk_reedSIG0[65536];
class Fk_reed : public dsp {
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
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fVec3[2];
	float fConst5;
	float fRec4[2];
	FAUSTFLOAT fHslider4;
	float fConst6;
	float fRec2[2];
 public:
	Fk_reed() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fk_reedSIG0* sig0 = newFk_reedSIG0();
		sig0->instanceInitFk_reedSIG0(sample_rate);
		sig0->fillFk_reedSIG0(65536, ftbl0Fk_reedSIG0);
		deleteFk_reedSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.002f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 1.0f / fConst0;
		fConst5 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst6 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.4f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(2.5f);
		fHslider4 = FAUSTFLOAT(4.5e+03f);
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
			fRec4[l9] = 0.0f;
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
	virtual Fk_reed* clone() {
		return new Fk_reed();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Lean", &fHslider3, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider4, FAUSTFLOAT(4.5e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.3f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider0, FAUSTFLOAT(1.4f), FAUSTFLOAT(0.2f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0058f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = 0.9f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = fConst4 * float(fHslider1);
		float fSlow5 = 1.0737418e+09f * (fSlow4 - std::rint(fSlow4));
		float fSlow6 = std::floor(fSlow5);
		int iSlow7 = int(16777216.0f * (fSlow5 - fSlow6));
		int iSlow8 = int(fSlow6);
		float fSlow9 = float(fHslider2);
		float fSlow10 = float(fHslider3) * fSlow9 + 1.0f;
		float fSlow11 = 0.6f * fSlow10;
		float fSlow12 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * float(fHslider4), 1.5676547f)));
		float fSlow13 = fSlow12 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow12 + 1.0f));
		float fSlow14 = 2.0f * fSlow13;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow7 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow8 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = ftbl0Fk_reedSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))];
			float fTemp3 = std::min<float>(3.0f, std::max<float>(-3.0f, fSlow10 * (fTemp2 / (fSlow11 * fTemp2 + 0.8f * std::fabs(fSlow10 * fTemp2) + 1.0f))));
			fVec3[0] = fTemp3;
			fRec4[0] = fConst5 * fRec4[1] + fTemp3 - fVec3[1];
			float fTemp4 = fRec4[0] - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow14 * fTemp4;
			float fRec3 = fRec2[1] + fSlow13 * fTemp4;
			output0[i0] = FAUSTFLOAT(fSlow9 * fRec3 * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fSlow3 * (fConst2 - fRec1[0]) + 1.0f, 0.1f)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fVec3[1] = fVec3[0];
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFk_reed()    { return new Fk_reed(); }

class Fk_clav : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec1[2];
	float fConst2;
	int iRec6[2];
	float fConst3;
	float fRec7[2];
	int IOTA0;
	FAUSTFLOAT fHslider0;
	float fVec1[2];
	FAUSTFLOAT fHslider1;
	float fRec5[16384];
	int iConst5;
	float fConst6;
	FAUSTFLOAT fHslider2;
	float fConst7;
	FAUSTFLOAT fHslider3;
	float fConst8;
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider4;
 public:
	Fk_clav() {}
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		fConst3 = std::exp(-(833.3333f / fConst0));
		float fConst4 = 0.5f * fConst0;
		iConst5 = int(fConst4) + 1;
		fConst6 = float(iConst5);
		fConst7 = fConst4 + -2.0f;
		fConst8 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(1.4f);
		fHslider2 = FAUSTFLOAT(0.0011f);
		fHslider3 = FAUSTFLOAT(3e+02f);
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
	virtual Fk_clav* clone() {
		return new Fk_clav();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(1.4f), FAUSTFLOAT(0.2f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0048f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Pickup", &fHslider2, FAUSTFLOAT(0.0011f), FAUSTFLOAT(0.0002f), FAUSTFLOAT(0.005f), FAUSTFLOAT(4.8e-06f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Thin", &fHslider3, FAUSTFLOAT(3e+02f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.44f));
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
		float fSlow4 = std::max<float>(3.0f, fConst0 / fSlow3 + -2.65f);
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
		float fSlow26 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider2), fConst7));
		int iSlow27 = int(std::min<float>(fConst6, fSlow26));
		int iSlow28 = std::min<int>(iConst5, std::max<int>(0, iSlow27 + 1));
		float fSlow29 = std::floor(fSlow26);
		float fSlow30 = fSlow26 - fSlow29;
		int iSlow31 = std::min<int>(iConst5, std::max<int>(0, iSlow27));
		float fSlow32 = fSlow29 + (1.0f - fSlow26);
		float fSlow33 = std::tan(std::max<float>(0.0f, std::min<float>(fConst8 * float(fHslider3), 1.5676547f)));
		float fSlow34 = fSlow33 + 1.0f;
		float fSlow35 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow33 * fSlow34 + 1.0f));
		float fSlow36 = fSlow33 * fSlow35;
		float fSlow37 = 2.0f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec6[0] = 1103515245 * iRec6[1] + 12345;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec7[1]) ? 0.0f : fConst3);
			fRec7[0] = fTemp1 * (1.0f - fTemp2) + fRec7[1] * fTemp2;
			float fTemp3 = fSlow24 * (fSlow9 * (fSlow10 * (fSlow23 * fRec5[(IOTA0 - iSlow22) & 16383] - fSlow21 * fRec5[(IOTA0 - iSlow20) & 16383]) + fSlow19 * fRec5[(IOTA0 - iSlow18) & 16383]) - fSlow17 * fRec5[(IOTA0 - iSlow16) & 16383]) + fSlow15 * fRec5[(IOTA0 - iSlow7) & 16383];
			fVec1[0] = fTemp3;
			fRec5[IOTA0 & 16383] = fSlow25 * (0.925f * fTemp3 + 0.075f * fVec1[1]) + 6.9849193e-10f * fRec7[0] * float(iRec6[0]);
			float fTemp4 = fRec5[IOTA0 & 16383] - (fSlow34 * fRec2[1] + fSlow32 * fRec5[(IOTA0 - iSlow31) & 16383] + fSlow30 * fRec5[(IOTA0 - iSlow28) & 16383] + fRec3[1]);
			float fTemp5 = fRec2[1] + fSlow36 * fTemp4;
			fRec2[0] = 2.0f * fTemp5 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fSlow33 * fTemp5) - fRec3[1];
			float fRec4 = fSlow35 * fTemp4;
			output0[i0] = FAUSTFLOAT(fSlow37 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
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
dsp* makeFk_clav()    { return new Fk_clav(); }

class Fk_dx : public dsp {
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
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fRec4[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fConst6;
	int iRec5[2];
	int iRec6[2];
	int iRec7[2];
	int iRec8[2];
	float fConst7;
	float fRec9[2];
	FAUSTFLOAT fHslider5;
 public:
	Fk_dx() {}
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
		fConst2 = std::max<float>(1.0f, 0.001f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 14.0f / fConst0;
		fConst5 = 1.0f / fConst0;
		fConst6 = 1.002f / fConst0;
		fConst7 = std::exp(-(0.8333333f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.5f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.18f);
		fHslider3 = FAUSTFLOAT(0.12f);
		fHslider4 = FAUSTFLOAT(0.8f);
		fHslider5 = FAUSTFLOAT(0.12f);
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
	virtual Fk_dx* clone() {
		return new Fk_dx();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider5, "1", "");
		ui_interface->addHorizontalSlider("Warmth", &fHslider5, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0005f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Glass", &fHslider3, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0005f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Glass time", &fHslider2, FAUSTFLOAT(0.18f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00098f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider0, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.3f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0087f));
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
		float fSlow5 = fConst4 * fSlow4;
		float fSlow6 = 1.0737418e+09f * (fSlow5 - std::rint(fSlow5));
		float fSlow7 = std::floor(fSlow6);
		int iSlow8 = int(16777216.0f * (fSlow6 - fSlow7));
		int iSlow9 = int(fSlow7);
		float fSlow10 = float(fHslider2);
		int iSlow11 = std::fabs(fSlow10) < 1.1920929e-07f;
		float fSlow12 = ((iSlow11) ? 0.0f : std::exp(-(fConst5 / ((iSlow11) ? 1.0f : fSlow10))));
		float fSlow13 = float(fHslider4);
		float fSlow14 = fSlow13 * float(fHslider3);
		float fSlow15 = fConst6 * fSlow4;
		float fSlow16 = 1.0737418e+09f * (fSlow15 - std::rint(fSlow15));
		float fSlow17 = std::floor(fSlow16);
		int iSlow18 = int(16777216.0f * (fSlow16 - fSlow17));
		int iSlow19 = int(fSlow17);
		float fSlow20 = fConst5 * fSlow4;
		float fSlow21 = 1.0737418e+09f * (fSlow20 - std::rint(fSlow20));
		float fSlow22 = std::floor(fSlow21);
		int iSlow23 = int(16777216.0f * (fSlow21 - fSlow22));
		int iSlow24 = int(fSlow22);
		float fSlow25 = float(fHslider5);
		float fSlow26 = 0.5f * fSlow13;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow8 + iRec3[1];
			iRec2[0] = ((iTemp0) ? 0 : (iSlow9 + iRec2[1] + (iTemp1 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec2[0] >> 6);
			float fTemp3 = fSlow0 - fVec1[1];
			float fTemp4 = fTemp3 * float(fTemp3 > 0.0f);
			float fTemp5 = ((fTemp4 > fRec4[1]) ? 0.0f : fSlow12);
			fRec4[0] = fTemp4 * (1.0f - fTemp5) + fRec4[1] * fTemp5;
			int iTemp6 = iSlow18 + iRec6[1];
			iRec5[0] = ((iTemp0) ? 0 : (iSlow19 + iRec5[1] + (iTemp6 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp0) ? 0 : iTemp6 & 16777215);
			float fTemp7 = 5.9604645e-08f * float(iRec5[0] >> 6) + fSlow14 * fRec4[0] * std::sin(6.2831855f * (fTemp2 - std::floor(fTemp2)));
			int iTemp8 = iSlow23 + iRec8[1];
			iRec7[0] = ((iTemp0) ? 0 : (iSlow24 + iRec7[1] + (iTemp8 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp0) ? 0 : iTemp8 & 16777215);
			float fTemp9 = 5.9604645e-08f * float(iRec7[0] >> 6);
			float fTemp10 = ((fTemp4 > fRec9[1]) ? 0.0f : fConst7);
			fRec9[0] = fTemp4 * (1.0f - fTemp10) + fRec9[1] * fTemp10;
			float fTemp11 = fTemp9 + fSlow25 * fRec9[0] * std::sin(6.2831855f * (fTemp9 - std::floor(fTemp9)));
			output0[i0] = FAUSTFLOAT(fSlow26 * (std::sin(6.2831855f * (fTemp11 - std::floor(fTemp11))) + std::sin(6.2831855f * (fTemp7 - std::floor(fTemp7)))) * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fSlow3 * (fConst2 - fRec1[0]) + 1.0f, 0.0f)) * (1.0f - fConst1 * float(iRec0[0]))));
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
dsp* makeFk_dx()    { return new Fk_dx(); }

/* link with : "" */
static float Fk_toy_faustpower2_f(float value) {
	return value * value;
}
class Fk_toy : public dsp {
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
	FAUSTFLOAT fHslider3;
	float fConst5;
	float fRec4[2];
	float fVec1[2];
	FAUSTFLOAT fHslider4;
	float fConst6;
	float fRec3[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	float fRec11[2];
	float fRec12[2];
	FAUSTFLOAT fHslider5;
 public:
	Fk_toy() {}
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
		fConst2 = 0.45f * fConst0;
		fConst3 = 3.1415927f / fConst0;
		fConst4 = 3.4538777f / fConst0;
		fConst5 = 1.0f / fConst0;
		fConst6 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.2f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.7f);
		fHslider3 = FAUSTFLOAT(0.8f);
		fHslider4 = FAUSTFLOAT(0.7f);
		fHslider5 = FAUSTFLOAT(0.8f);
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
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec11[l13] = 0.0f;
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
	virtual Fk_toy* clone() {
		return new Fk_toy();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Hardness", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->addHorizontalSlider("Mellow", &fHslider4, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.1f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0029f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.1f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0039f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Knock", &fHslider0, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow3 = 13.3f * fSlow2;
		float fSlow4 = float(fHslider2);
		float fSlow5 = tanhf(fConst4 / (0.2631579f * fSlow4 * float(fSlow3 < fConst2) + 0.0001f));
		float fSlow6 = Fk_toy_faustpower2_f(fSlow5);
		float fSlow7 = fSlow6 + (1.0f - fSlow6) * Fk_toy_faustpower2_f(std::sin(fConst3 * std::min<float>(fConst2, fSlow3)));
		float fSlow8 = std::min<float>(fSlow5 / fSlow7, 3.4028235e+38f) + 1.0f;
		float fSlow9 = 0.003f * (1.0f - float(fHslider3)) + 0.0004f;
		int iSlow10 = std::fabs(fSlow9) < 1.1920929e-07f;
		float fSlow11 = ((iSlow10) ? 0.0f : std::exp(-(fConst5 / ((iSlow10) ? 1.0f : fSlow9))));
		float fSlow12 = float(fHslider4);
		float fSlow13 = Fk_toy_faustpower2_f(fSlow5 + 1.0f);
		float fSlow14 = std::min<float>(fConst6 * (fSlow13 / (fSlow7 * (4.0f * fSlow12 + 1.0f))), 3.4028235e+38f);
		float fSlow15 = std::min<float>(4.0f * (fSlow7 / fSlow13), 3.4028235e+38f);
		float fSlow16 = 8.93f * fSlow2;
		float fSlow17 = tanhf(fConst4 / (0.32258064f * fSlow4 * float(fSlow16 < fConst2) + 0.0001f));
		float fSlow18 = Fk_toy_faustpower2_f(fSlow17);
		float fSlow19 = fSlow18 + (1.0f - fSlow18) * Fk_toy_faustpower2_f(std::sin(fConst3 * std::min<float>(fConst2, fSlow16)));
		float fSlow20 = std::min<float>(fSlow17 / fSlow19, 3.4028235e+38f) + 1.0f;
		float fSlow21 = Fk_toy_faustpower2_f(fSlow17 + 1.0f);
		float fSlow22 = std::min<float>(fConst6 * (fSlow21 / (fSlow19 * (3.0f * fSlow12 + 1.0f))), 3.4028235e+38f);
		float fSlow23 = std::min<float>(4.0f * (fSlow19 / fSlow21), 3.4028235e+38f);
		float fSlow24 = 5.4f * fSlow2;
		float fSlow25 = tanhf(fConst4 / (0.41666666f * fSlow4 * float(fSlow24 < fConst2) + 0.0001f));
		float fSlow26 = Fk_toy_faustpower2_f(fSlow25);
		float fSlow27 = fSlow26 + (1.0f - fSlow26) * Fk_toy_faustpower2_f(std::sin(fConst3 * std::min<float>(fConst2, fSlow24)));
		float fSlow28 = std::min<float>(fSlow25 / fSlow27, 3.4028235e+38f) + 1.0f;
		float fSlow29 = Fk_toy_faustpower2_f(fSlow25 + 1.0f);
		float fSlow30 = std::min<float>(fConst6 * (fSlow29 / (fSlow27 * (2.0f * fSlow12 + 1.0f))), 3.4028235e+38f);
		float fSlow31 = std::min<float>(4.0f * (fSlow27 / fSlow29), 3.4028235e+38f);
		float fSlow32 = 2.76f * fSlow2;
		float fSlow33 = tanhf(fConst4 / (0.5882353f * fSlow4 * float(fSlow32 < fConst2) + 0.0001f));
		float fSlow34 = Fk_toy_faustpower2_f(fSlow33);
		float fSlow35 = fSlow34 + (1.0f - fSlow34) * Fk_toy_faustpower2_f(std::sin(fConst3 * std::min<float>(fConst2, fSlow32)));
		float fSlow36 = std::min<float>(fSlow33 / fSlow35, 3.4028235e+38f) + 1.0f;
		float fSlow37 = Fk_toy_faustpower2_f(fSlow33 + 1.0f);
		float fSlow38 = std::min<float>(fConst6 * (fSlow37 / (fSlow35 * (fSlow12 + 1.0f))), 3.4028235e+38f);
		float fSlow39 = std::min<float>(4.0f * (fSlow35 / fSlow37), 3.4028235e+38f);
		float fSlow40 = tanhf(fConst4 / (fSlow4 * float(fSlow2 < fConst2) + 0.0001f));
		float fSlow41 = Fk_toy_faustpower2_f(fSlow40);
		float fSlow42 = fSlow41 + (1.0f - fSlow41) * Fk_toy_faustpower2_f(std::sin(fConst3 * std::min<float>(fConst2, fSlow2)));
		float fSlow43 = std::min<float>(fSlow40 / fSlow42, 3.4028235e+38f) + 1.0f;
		float fSlow44 = Fk_toy_faustpower2_f(fSlow40 + 1.0f);
		float fSlow45 = std::min<float>(fConst6 * (fSlow44 / fSlow42), 3.4028235e+38f);
		float fSlow46 = std::min<float>(4.0f * (fSlow42 / fSlow44), 3.4028235e+38f);
		float fSlow47 = 1.3f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iRec0[0] = 1103515245 * iRec0[1] + 12345;
			float fTemp0 = float(iRec0[0]);
			fVec0[0] = fSlow0;
			float fTemp1 = fSlow0 - fVec0[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec1[1]) ? 0.0f : fConst1);
			fRec1[0] = fTemp2 * (1.0f - fTemp3) + fRec1[1] * fTemp3;
			fRec2[0] = fRec2[1] + fRec3[1];
			float fTemp4 = ((fTemp2 > fRec4[1]) ? 0.0f : fSlow11);
			fRec4[0] = fTemp2 * (1.0f - fTemp4) + fRec4[1] * fTemp4;
			float fTemp5 = fRec4[0] * (2.7939678e-10f * fTemp0 + 1.0f);
			fVec1[0] = fTemp5;
			float fTemp6 = fTemp5 + fVec1[1];
			fRec3[0] = fRec3[1] + fSlow15 * (fSlow14 * fTemp6 - (fRec2[1] + fSlow8 * fRec3[1]));
			fRec5[0] = fRec5[1] + fRec6[1];
			fRec6[0] = fRec6[1] + fSlow23 * (fSlow22 * fTemp6 - (fRec5[1] + fSlow20 * fRec6[1]));
			fRec7[0] = fRec7[1] + fRec8[1];
			fRec8[0] = fRec8[1] + fSlow31 * (fSlow30 * fTemp6 - (fRec7[1] + fSlow28 * fRec8[1]));
			fRec9[0] = fRec9[1] + fRec10[1];
			fRec10[0] = fRec10[1] + fSlow39 * (fSlow38 * fTemp6 - (fRec9[1] + fSlow36 * fRec10[1]));
			fRec11[0] = fRec11[1] + fRec12[1];
			fRec12[0] = fRec12[1] + fSlow46 * (fSlow45 * fTemp6 - (fRec11[1] + fSlow43 * fRec12[1]));
			output0[i0] = FAUSTFLOAT(fSlow47 * (fRec12[0] + fRec10[0] + fRec8[0] + fRec6[0] + fRec3[0] + fSlow1 * fRec1[0] * fTemp0));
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
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
		}
	}
};
dsp* makeFk_toy()    { return new Fk_toy(); }

class Fk_harpsi : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec1[2];
	float fConst1;
	int iRec5[2];
	float fConst2;
	float fRec6[2];
	int IOTA0;
	FAUSTFLOAT fHslider1;
	float fConst3;
	float fVec1[2];
	FAUSTFLOAT fHslider2;
	float fRec4[8192];
	FAUSTFLOAT fHslider3;
	float fConst4;
	float fRec8[2];
	float fVec2[2];
	float fRec7[16384];
	FAUSTFLOAT fHslider4;
	float fConst5;
	float fRec2[2];
 public:
	Fk_harpsi() {}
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
		fConst2 = std::exp(-(1666.6666f / fConst0));
		fConst3 = 0.49925113f * fConst0;
		fConst4 = std::exp(-(1.25e+03f / fConst0));
		fConst5 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.08f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(2.5f);
		fHslider3 = FAUSTFLOAT(0.7f);
		fHslider4 = FAUSTFLOAT(2e+02f);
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
		for (int l6 = 0; l6 < 8192; l6 = l6 + 1) {
			fRec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec8[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 16384; l9 = l9 + 1) {
			fRec7[l9] = 0.0f;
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
	virtual Fk_harpsi* clone() {
		return new Fk_harpsi();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.3f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0087f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Upper strings", &fHslider3, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Thin", &fHslider4, FAUSTFLOAT(2e+02f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(0.86f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Damper", &fHslider0, FAUSTFLOAT(0.08f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00098f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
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
		float fSlow5 = std::max<float>(3.0f, fConst3 / fSlow4 + -2.55f);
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
		float fSlow27 = std::pow(0.001f, 0.6240639f / fSlow26);
		float fSlow28 = float(fHslider3);
		float fSlow29 = std::max<float>(3.0f, fConst0 / fSlow4 + -2.55f);
		float fSlow30 = fSlow29 + -1.499995f;
		int iSlow31 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow30)));
		int iSlow32 = std::min<int>(8196, std::max<int>(0, iSlow31 + 4)) + 1;
		float fSlow33 = std::floor(fSlow30);
		float fSlow34 = fSlow29 + (-3.0f - fSlow33);
		float fSlow35 = fSlow29 + (-2.0f - fSlow33);
		float fSlow36 = fSlow29 + (-1.0f - fSlow33);
		float fSlow37 = fSlow29 - fSlow33;
		float fSlow38 = fSlow37 * fSlow36;
		float fSlow39 = fSlow38 * fSlow35;
		float fSlow40 = 0.041666668f * fSlow39 * fSlow34;
		int iSlow41 = std::min<int>(8196, std::max<int>(0, iSlow31 + 3)) + 1;
		float fSlow42 = 0.16666667f * fSlow39;
		int iSlow43 = std::min<int>(8196, std::max<int>(0, iSlow31 + 2)) + 1;
		float fSlow44 = 0.25f * fSlow38;
		int iSlow45 = std::min<int>(8196, std::max<int>(0, iSlow31 + 1)) + 1;
		float fSlow46 = 0.16666667f * fSlow37;
		int iSlow47 = std::min<int>(8196, std::max<int>(0, iSlow31)) + 1;
		float fSlow48 = 0.041666668f * fSlow36;
		float fSlow49 = fSlow29 + (-4.0f - fSlow33);
		float fSlow50 = std::pow(0.001f, 1.0f / fSlow26);
		float fSlow51 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider4), 1.5676547f)));
		float fSlow52 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow51 + 1.0f));
		float fSlow53 = 2.0f * fSlow51 * fSlow52;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp0 = float(iRec5[0]);
			float fTemp1 = fSlow0 - fVec0[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec6[1]) ? 0.0f : fConst2);
			fRec6[0] = fTemp2 * (1.0f - fTemp3) + fRec6[1] * fTemp3;
			float fTemp4 = fSlow25 * (fSlow10 * (fSlow11 * (fSlow24 * fRec4[(IOTA0 - iSlow23) & 8191] - fSlow22 * fRec4[(IOTA0 - iSlow21) & 8191]) + fSlow20 * fRec4[(IOTA0 - iSlow19) & 8191]) - fSlow18 * fRec4[(IOTA0 - iSlow17) & 8191]) + fSlow16 * fRec4[(IOTA0 - iSlow8) & 8191];
			fVec1[0] = fTemp4;
			fRec4[IOTA0 & 8191] = fSlow27 * (0.975f * fTemp4 + 0.025f * fVec1[1]) + 4.656613e-10f * fRec6[0] * fTemp0;
			float fTemp5 = ((fTemp2 > fRec8[1]) ? 0.0f : fConst4);
			fRec8[0] = fTemp2 * (1.0f - fTemp5) + fRec8[1] * fTemp5;
			float fTemp6 = fSlow49 * (fSlow34 * (fSlow35 * (fSlow48 * fRec7[(IOTA0 - iSlow47) & 16383] - fSlow46 * fRec7[(IOTA0 - iSlow45) & 16383]) + fSlow44 * fRec7[(IOTA0 - iSlow43) & 16383]) - fSlow42 * fRec7[(IOTA0 - iSlow41) & 16383]) + fSlow40 * fRec7[(IOTA0 - iSlow32) & 16383];
			fVec2[0] = fTemp6;
			fRec7[IOTA0 & 16383] = fSlow50 * (0.975f * fTemp6 + 0.025f * fVec2[1]) + 4.656613e-10f * fRec8[0] * fTemp0;
			float fTemp7 = fRec7[IOTA0 & 16383] + fSlow28 * fRec4[IOTA0 & 8191] - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow53 * fTemp7;
			float fRec3 = fSlow52 * fTemp7;
			output0[i0] = FAUSTFLOAT(0.9f * fRec3 * std::max<float>(0.0f, std::min<float>(fConst1 * fRec1[0], 1.0f) - fSlow2 * float(iRec0[0])));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			fRec6[1] = fRec6[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec8[1] = fRec8[0];
			fVec2[1] = fVec2[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFk_harpsi()    { return new Fk_harpsi(); }

class Fk_organ3SIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFk_organ3SIG0() {
		return 0;
	}
	int getNumOutputsFk_organ3SIG0() {
		return 1;
	}
	void instanceInitFk_organ3SIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFk_organ3SIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fk_organ3SIG0* newFk_organ3SIG0() { return (Fk_organ3SIG0*)new Fk_organ3SIG0(); }
static void deleteFk_organ3SIG0(Fk_organ3SIG0* dsp) { delete dsp; }
static float ftbl0Fk_organ3SIG0[65536];
class Fk_organ3 : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fEntry0;
	int fSampleRate;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fButton0;
	float fVec2[2];
	int iRec3[2];
	float fConst2;
	float fRec4[2];
	float fConst3;
	int iRec5[2];
	float fConst4;
	float fRec6[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst5;
	int iRec7[2];
	int iRec8[2];
	float fConst6;
	int iRec9[2];
	int iRec10[2];
	float fConst7;
	int iRec11[2];
	int iRec12[2];
	FAUSTFLOAT fHslider2;
	float fConst8;
	int iRec13[2];
	int iRec14[2];
	float fConst9;
	int iRec15[2];
	int iRec16[2];
	float fConst10;
	int iRec17[2];
	int iRec18[2];
	FAUSTFLOAT fHslider3;
	int iRec19[2];
	int iRec20[2];
	float fConst11;
	int iRec21[2];
	int iRec22[2];
	float fConst12;
	int iRec23[2];
	int iRec24[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
 public:
	Fk_organ3() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fk_organ3SIG0* sig0 = newFk_organ3SIG0();
		sig0->instanceInitFk_organ3SIG0(sample_rate);
		sig0->fillFk_organ3SIG0(65536, ftbl0Fk_organ3SIG0);
		deleteFk_organ3SIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 1.0f / std::max<float>(1.0f, 0.03f * fConst0);
		fConst3 = 1.0f / std::max<float>(1.0f, 0.003f * fConst0);
		fConst4 = std::exp(-(5e+02f / fConst0));
		fConst5 = 6.0f / fConst0;
		fConst6 = 5.0f / fConst0;
		fConst7 = 8.0f / fConst0;
		fConst8 = 4.0f / fConst0;
		fConst9 = 3.0f / fConst0;
		fConst10 = 2.0f / fConst0;
		fConst11 = 1.5f / fConst0;
		fConst12 = 0.5f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fEntry0 = FAUSTFLOAT(0.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.3f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(0.7f);
		fHslider5 = FAUSTFLOAT(0.8f);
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
			iRec5[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec6[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec7[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec8[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec9[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec10[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec11[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec12[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec13[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec14[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec15[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec16[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec17[l20] = 0;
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
			iRec22[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec23[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			iRec24[l27] = 0;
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
	virtual Fk_organ3* clone() {
		return new Fk_organ3();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Click", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->addHorizontalSlider("Low", &fHslider4, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Top", &fHslider2, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fEntry0, "5", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Slow':0;'Fast':1}");
		ui_interface->addNumEntry("Rotor", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst1 * (5.9f * float(fEntry0) + 0.7f);
		float fSlow1 = 1.0737418e+09f * (fSlow0 - std::rint(fSlow0));
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(16777216.0f * (fSlow1 - fSlow2));
		int iSlow4 = int(fSlow2);
		float fSlow5 = float(fButton0);
		int iSlow6 = fSlow5 == 0.0f;
		float fSlow7 = float(fSlow5 > 0.0f);
		float fSlow8 = 1.8626452e-10f * float(fHslider0);
		float fSlow9 = float(fHslider1);
		float fSlow10 = fConst5 * fSlow9;
		float fSlow11 = 1.0737418e+09f * (fSlow10 - std::rint(fSlow10));
		float fSlow12 = std::floor(fSlow11);
		int iSlow13 = int(16777216.0f * (fSlow11 - fSlow12));
		int iSlow14 = int(fSlow12);
		float fSlow15 = fConst6 * fSlow9;
		float fSlow16 = 1.0737418e+09f * (fSlow15 - std::rint(fSlow15));
		float fSlow17 = std::floor(fSlow16);
		int iSlow18 = int(16777216.0f * (fSlow16 - fSlow17));
		int iSlow19 = int(fSlow17);
		float fSlow20 = fConst7 * fSlow9;
		float fSlow21 = 1.0737418e+09f * (fSlow20 - std::rint(fSlow20));
		float fSlow22 = std::floor(fSlow21);
		int iSlow23 = int(16777216.0f * (fSlow21 - fSlow22));
		int iSlow24 = int(fSlow22);
		float fSlow25 = float(fHslider2);
		float fSlow26 = fConst8 * fSlow9;
		float fSlow27 = 1.0737418e+09f * (fSlow26 - std::rint(fSlow26));
		float fSlow28 = std::floor(fSlow27);
		int iSlow29 = int(16777216.0f * (fSlow27 - fSlow28));
		int iSlow30 = int(fSlow28);
		float fSlow31 = fConst9 * fSlow9;
		float fSlow32 = 1.0737418e+09f * (fSlow31 - std::rint(fSlow31));
		float fSlow33 = std::floor(fSlow32);
		int iSlow34 = int(16777216.0f * (fSlow32 - fSlow33));
		int iSlow35 = int(fSlow33);
		float fSlow36 = fConst10 * fSlow9;
		float fSlow37 = 1.0737418e+09f * (fSlow36 - std::rint(fSlow36));
		float fSlow38 = std::floor(fSlow37);
		int iSlow39 = int(16777216.0f * (fSlow37 - fSlow38));
		int iSlow40 = int(fSlow38);
		float fSlow41 = float(fHslider3);
		float fSlow42 = fConst1 * fSlow9;
		float fSlow43 = 1.0737418e+09f * (fSlow42 - std::rint(fSlow42));
		float fSlow44 = std::floor(fSlow43);
		int iSlow45 = int(16777216.0f * (fSlow43 - fSlow44));
		int iSlow46 = int(fSlow44);
		float fSlow47 = fConst11 * fSlow9;
		float fSlow48 = 1.0737418e+09f * (fSlow47 - std::rint(fSlow47));
		float fSlow49 = std::floor(fSlow48);
		int iSlow50 = int(16777216.0f * (fSlow48 - fSlow49));
		int iSlow51 = int(fSlow49);
		float fSlow52 = fConst12 * fSlow9;
		float fSlow53 = 1.0737418e+09f * (fSlow52 - std::rint(fSlow52));
		float fSlow54 = std::floor(fSlow53);
		int iSlow55 = int(16777216.0f * (fSlow53 - fSlow54));
		int iSlow56 = int(fSlow54);
		float fSlow57 = float(fHslider4);
		float fSlow58 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 0.25f * ftbl0Fk_organ3SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))];
			fVec2[0] = fSlow5;
			iRec3[0] = iSlow6 * (iRec3[1] + 1);
			fRec4[0] = fSlow7 + fRec4[1] * float(fVec2[1] >= fSlow5);
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp3 = fSlow5 - fVec2[1];
			float fTemp4 = fTemp3 * float(fTemp3 > 0.0f);
			float fTemp5 = ((fTemp4 > fRec6[1]) ? 0.0f : fConst4);
			fRec6[0] = fTemp4 * (1.0f - fTemp5) + fRec6[1] * fTemp5;
			int iTemp6 = iSlow13 + iRec8[1];
			iRec7[0] = ((iTemp0) ? 0 : (iSlow14 + iRec7[1] + (iTemp6 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp0) ? 0 : iTemp6 & 16777215);
			int iTemp7 = iSlow18 + iRec10[1];
			iRec9[0] = ((iTemp0) ? 0 : (iSlow19 + iRec9[1] + (iTemp7 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp0) ? 0 : iTemp7 & 16777215);
			int iTemp8 = iSlow23 + iRec12[1];
			iRec11[0] = ((iTemp0) ? 0 : (iSlow24 + iRec11[1] + (iTemp8 >> 24)) & 1073741823);
			iRec12[0] = ((iTemp0) ? 0 : iTemp8 & 16777215);
			int iTemp9 = iSlow29 + iRec14[1];
			iRec13[0] = ((iTemp0) ? 0 : (iSlow30 + iRec13[1] + (iTemp9 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp0) ? 0 : iTemp9 & 16777215);
			int iTemp10 = iSlow34 + iRec16[1];
			iRec15[0] = ((iTemp0) ? 0 : (iSlow35 + iRec15[1] + (iTemp10 >> 24)) & 1073741823);
			iRec16[0] = ((iTemp0) ? 0 : iTemp10 & 16777215);
			int iTemp11 = iSlow39 + iRec18[1];
			iRec17[0] = ((iTemp0) ? 0 : (iSlow40 + iRec17[1] + (iTemp11 >> 24)) & 1073741823);
			iRec18[0] = ((iTemp0) ? 0 : iTemp11 & 16777215);
			int iTemp12 = iSlow45 + iRec20[1];
			iRec19[0] = ((iTemp0) ? 0 : (iSlow46 + iRec19[1] + (iTemp12 >> 24)) & 1073741823);
			iRec20[0] = ((iTemp0) ? 0 : iTemp12 & 16777215);
			int iTemp13 = iSlow50 + iRec22[1];
			iRec21[0] = ((iTemp0) ? 0 : (iSlow51 + iRec21[1] + (iTemp13 >> 24)) & 1073741823);
			iRec22[0] = ((iTemp0) ? 0 : iTemp13 & 16777215);
			int iTemp14 = iSlow55 + iRec24[1];
			iRec23[0] = ((iTemp0) ? 0 : (iSlow56 + iRec23[1] + (iTemp14 >> 24)) & 1073741823);
			iRec24[0] = ((iTemp0) ? 0 : iTemp14 & 16777215);
			float fTemp15 = (0.18f * (fSlow57 * (ftbl0Fk_organ3SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec23[0] >> 6)), 65535))] + 0.8f * ftbl0Fk_organ3SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec21[0] >> 6)), 65535))]) + ftbl0Fk_organ3SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec19[0] >> 6)), 65535))] + fSlow41 * (ftbl0Fk_organ3SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec17[0] >> 6)), 65535))] + 0.8f * ftbl0Fk_organ3SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec15[0] >> 6)), 65535))] + 0.7f * ftbl0Fk_organ3SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec13[0] >> 6)), 65535))]) + fSlow25 * (ftbl0Fk_organ3SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec11[0] >> 6)), 65535))] + 0.6f * (ftbl0Fk_organ3SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec9[0] >> 6)), 65535))] + ftbl0Fk_organ3SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec7[0] >> 6)), 65535))]))) + fSlow8 * fRec6[0] * float(iRec5[0])) * std::max<float>(0.0f, std::min<float>(fConst3 * fRec4[0], 1.0f) - fConst2 * float(iRec3[0]));
			output0[i0] = FAUSTFLOAT(fSlow58 * fTemp15 * (fTemp2 + 1.0f));
			output1[i0] = FAUSTFLOAT(fSlow58 * fTemp15 * (1.0f - fTemp2));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fVec2[1] = fVec2[0];
			iRec3[1] = iRec3[0];
			fRec4[1] = fRec4[0];
			iRec5[1] = iRec5[0];
			fRec6[1] = fRec6[0];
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
		}
	}
};
dsp* makeFk_organ3()    { return new Fk_organ3(); }

static float Fk_accordion_faustpower2_f(float value) {
	return value * value;
}
class Fk_accordion : public dsp {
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
	FAUSTFLOAT fHslider1;
	float fConst2;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst3;
	int iRec6[2];
	int iRec7[2];
	float fVec2[2];
	float fConst4;
	int IOTA0;
	float fVec3[8192];
	float fConst5;
	int iRec8[2];
	int iRec9[2];
	float fVec4[2];
	float fVec5[8192];
	int iRec10[2];
	int iRec11[2];
	float fVec6[2];
	float fVec7[8192];
	float fConst6;
	FAUSTFLOAT fHslider4;
	float fVec8[2];
	float fConst7;
	float fRec5[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider5;
 public:
	Fk_accordion() {}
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
		fConst2 = 3.1415927f / fConst0;
		fConst3 = 1.0f / fConst0;
		fConst4 = 0.25f * fConst0;
		fConst5 = 0.82f * fConst0;
		fConst6 = 0.78f * fConst0;
		fConst7 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.05f);
		fHslider1 = FAUSTFLOAT(3.8e+03f);
		fHslider2 = FAUSTFLOAT(0.006f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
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
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec8[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec9[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec4[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 8192; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec10[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec11[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fVec6[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 8192; l15 = l15 + 1) {
			fVec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fVec8[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec5[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec2[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec3[l19] = 0.0f;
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
	virtual Fk_accordion* clone() {
		return new Fk_accordion();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Bassoon", &fHslider4, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(3.8e+03f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.2f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Push", &fHslider0, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00059f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Musette", &fHslider2, FAUSTFLOAT(0.006f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.02f), FAUSTFLOAT(2e-05f));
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
		float fSlow3 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider1), 1.5676547f)));
		float fSlow5 = fSlow4 + 1.4142135f;
		float fSlow6 = float(fHslider3);
		float fSlow7 = std::max<float>(fSlow6 * (float(fHslider2) + 1.0f), 23.44895f);
		float fSlow8 = std::max<float>(2e+01f, std::fabs(fSlow7));
		float fSlow9 = fConst3 * fSlow8;
		float fSlow10 = 1.0737418e+09f * (fSlow9 - std::rint(fSlow9));
		float fSlow11 = std::floor(fSlow10);
		int iSlow12 = int(16777216.0f * (fSlow10 - fSlow11));
		int iSlow13 = int(fSlow11);
		float fSlow14 = fConst4 / fSlow8;
		float fSlow15 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst5 / fSlow7));
		int iSlow16 = int(fSlow15);
		float fSlow17 = std::floor(fSlow15);
		float fSlow18 = fSlow17 + (1.0f - fSlow15);
		float fSlow19 = std::max<float>(fSlow6, 23.44895f);
		float fSlow20 = std::max<float>(2e+01f, std::fabs(fSlow19));
		float fSlow21 = fConst3 * fSlow20;
		float fSlow22 = 1.0737418e+09f * (fSlow21 - std::rint(fSlow21));
		float fSlow23 = std::floor(fSlow22);
		int iSlow24 = int(16777216.0f * (fSlow22 - fSlow23));
		int iSlow25 = int(fSlow23);
		float fSlow26 = fConst4 / fSlow20;
		float fSlow27 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst5 / fSlow19));
		int iSlow28 = int(fSlow27);
		int iSlow29 = iSlow28 + 1;
		float fSlow30 = std::floor(fSlow27);
		float fSlow31 = fSlow27 - fSlow30;
		float fSlow32 = fSlow30 + (1.0f - fSlow27);
		int iSlow33 = iSlow16 + 1;
		float fSlow34 = fSlow15 - fSlow17;
		float fSlow35 = std::max<float>(0.5f * fSlow6, 23.44895f);
		float fSlow36 = std::max<float>(2e+01f, std::fabs(fSlow35));
		float fSlow37 = fConst3 * fSlow36;
		float fSlow38 = 1.0737418e+09f * (fSlow37 - std::rint(fSlow37));
		float fSlow39 = std::floor(fSlow38);
		int iSlow40 = int(16777216.0f * (fSlow38 - fSlow39));
		int iSlow41 = int(fSlow39);
		float fSlow42 = fConst4 / fSlow36;
		float fSlow43 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fSlow35));
		int iSlow44 = int(fSlow43);
		int iSlow45 = iSlow44 + 1;
		float fSlow46 = std::floor(fSlow43);
		float fSlow47 = fSlow43 - fSlow46;
		float fSlow48 = fSlow46 + (1.0f - fSlow43);
		float fSlow49 = float(fHslider4);
		float fSlow50 = 1.0f / fSlow8;
		float fSlow51 = 1.0f / fSlow20;
		float fSlow52 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 * fSlow5 + 1.0f));
		float fSlow53 = 2.0f * fSlow52;
		float fSlow54 = 2.0f * fSlow4;
		float fSlow55 = 0.5f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow12 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow13 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = Fk_accordion_faustpower2_f(1.1920929e-07f * float(iRec6[0] >> 6) + -1.0f);
			fVec2[0] = fTemp2;
			float fTemp3 = fTemp2 - fVec2[1];
			float fTemp4 = float(iVec0[1]);
			float fTemp5 = fSlow14 * fTemp4 * fTemp3;
			fVec3[IOTA0 & 8191] = fTemp5;
			int iTemp6 = iSlow24 + iRec9[1];
			iRec8[0] = ((iTemp0) ? 0 : (iSlow25 + iRec8[1] + (iTemp6 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp0) ? 0 : iTemp6 & 16777215);
			float fTemp7 = Fk_accordion_faustpower2_f(1.1920929e-07f * float(iRec8[0] >> 6) + -1.0f);
			fVec4[0] = fTemp7;
			float fTemp8 = fTemp7 - fVec4[1];
			float fTemp9 = fSlow26 * fTemp4 * fTemp8;
			fVec5[IOTA0 & 8191] = fTemp9;
			float fTemp10 = fSlow34 * fVec3[(IOTA0 - iSlow33) & 8191] + fSlow32 * fVec5[(IOTA0 - iSlow28) & 8191] + fSlow31 * fVec5[(IOTA0 - iSlow29) & 8191] + fSlow18 * fVec3[(IOTA0 - iSlow16) & 8191];
			int iTemp11 = iSlow40 + iRec11[1];
			iRec10[0] = ((iTemp0) ? 0 : (iSlow41 + iRec10[1] + (iTemp11 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp0) ? 0 : iTemp11 & 16777215);
			float fTemp12 = Fk_accordion_faustpower2_f(1.1920929e-07f * float(iRec10[0] >> 6) + -1.0f);
			fVec6[0] = fTemp12;
			float fTemp13 = fSlow42 * fTemp4 * (fTemp12 - fVec6[1]);
			fVec7[IOTA0 & 8191] = fTemp13;
			float fTemp14 = fSlow49 * (fTemp13 - (fSlow48 * fVec7[(IOTA0 - iSlow44) & 8191] + fSlow47 * fVec7[(IOTA0 - iSlow45) & 8191]));
			float fTemp15 = fConst4 * fTemp4 * (fSlow51 * fTemp8 + fSlow50 * fTemp3);
			fVec8[0] = fTemp15 + fTemp14 - fTemp10;
			fRec5[0] = fTemp14 + fConst7 * fRec5[1] + fTemp15 - (fTemp10 + fVec8[1]);
			float fTemp16 = fRec5[0] - (fSlow5 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fSlow53 * fTemp16;
			float fTemp17 = fRec2[1] + fSlow52 * fTemp16;
			fRec3[0] = fRec3[1] + fSlow54 * fTemp17;
			float fRec4 = fRec3[1] + fSlow4 * fTemp17;
			output0[i0] = FAUSTFLOAT(fSlow55 * fRec4 * std::max<float>(0.0f, std::min<float>(fSlow3 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fVec2[1] = fVec2[0];
			IOTA0 = IOTA0 + 1;
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fVec4[1] = fVec4[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			fVec6[1] = fVec6[0];
			fVec8[1] = fVec8[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFk_accordion()    { return new Fk_accordion(); }
