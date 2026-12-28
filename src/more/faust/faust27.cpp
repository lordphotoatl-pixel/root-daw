// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Ft_oct : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec3[2];
	float fConst2;
	int IOTA0;
	FAUSTFLOAT fHslider1;
	float fVec0[131072];
	float fConst4;
	float fConst5;
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	float fRec0[131072];
	FAUSTFLOAT fHslider3;
 public:
	Ft_oct() {}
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
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(18849.557f / fConst0, 1.5676547f)));
		fConst4 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = 2.0f * fConst4;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(7.0f);
		fHslider1 = FAUSTFLOAT(0.35f);
		fHslider2 = FAUSTFLOAT(0.55f);
		fHslider3 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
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
	virtual Ft_oct* clone() {
		return new Ft_oct();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider1, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.06f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.00114f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider2, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0009f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Climb", &fHslider0, FAUSTFLOAT(7.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
			fRec3[0] = std::fmod(fConst1 + (fRec3[1] + 1.0f - fSlow0), fConst1);
			float fTemp0 = std::min<float>(fConst2 * fRec3[0], 1.0f);
			float fTemp1 = fSlow9 * fRec0[(IOTA0 - iSlow8) & 131071] + fSlow6 * fRec0[(IOTA0 - iSlow4) & 131071];
			fVec0[IOTA0 & 131071] = fTemp1;
			float fTemp2 = std::max<float>(0.0f, fConst1 + fRec3[0]);
			int iTemp3 = int(std::min<float>(65537.0f, fTemp2));
			float fTemp4 = std::floor(fTemp2);
			float fTemp5 = std::max<float>(0.0f, fRec3[0]);
			int iTemp6 = int(std::min<float>(65537.0f, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			float fTemp8 = (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6))) & 131071] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6 + 1))) & 131071]) * fTemp0 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3))) & 131071] * (fTemp4 + (1.0f - fTemp2)) + (fTemp2 - fTemp4) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3 + 1))) & 131071]) * (1.0f - fTemp0) - fRec1[1];
			fRec1[0] = fRec1[1] + fConst5 * fTemp8;
			float fRec2 = fRec1[1] + fConst4 * fTemp8;
			float fTemp9 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			fRec0[IOTA0 & 131071] = fTemp9 + fSlow10 * fRec2;
			float fTemp10 = fTemp9 + fSlow11 * (fSlow9 * fRec0[(IOTA0 - iSlow7) & 131071] + fSlow6 * fRec0[(IOTA0 - iSlow3) & 131071]);
			output0[i0] = FAUSTFLOAT(fTemp10);
			output1[i0] = FAUSTFLOAT(fTemp10);
			fRec3[1] = fRec3[0];
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFt_oct()    { return new Ft_oct(); }

class Ft_dirt : public dsp {
 private:
	int IOTA0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst2;
	float fConst3;
	float fRec3[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fConst6;
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	float fRec0[131072];
	FAUSTFLOAT fHslider3;
 public:
	Ft_dirt() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(8168.141f / fConst0, 1.5676547f)));
		fConst5 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst6 = 2.0f * fConst5;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.38f);
		fHslider1 = FAUSTFLOAT(2e+01f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 131072; l2 = l2 + 1) {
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
	virtual Ft_dirt* clone() {
		return new Ft_dirt();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider0, FAUSTFLOAT(0.38f), FAUSTFLOAT(0.04f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.00116f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Burn", &fHslider1, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.04f));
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
		float fSlow9 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow10 = 0.6f * float(fHslider2);
		float fSlow11 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow8 * fRec0[(IOTA0 - iSlow7) & 131071] + fSlow5 * fRec0[(IOTA0 - iSlow3) & 131071] - fRec3[1];
			fRec3[0] = fRec3[1] + fConst3 * fTemp0;
			float fRec4 = fConst2 * fTemp0;
			float fTemp1 = fSlow9 * fRec4;
			float fTemp2 = 1.0523957f * float((fTemp1 > 0.0f) - (fTemp1 < 0.0f)) * (1.0f - std::exp(-(3.0f * std::fabs(fTemp1)))) - fRec1[1];
			fRec1[0] = fRec1[1] + fConst6 * fTemp2;
			float fRec2 = fRec1[1] + fConst5 * fTemp2;
			float fTemp3 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			fRec0[IOTA0 & 131071] = fTemp3 + fSlow10 * fRec2;
			float fTemp4 = fTemp3 + fSlow11 * (fSlow8 * fRec0[(IOTA0 - iSlow6) & 131071] + fSlow5 * fRec0[(IOTA0 - iSlow2) & 131071]);
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			IOTA0 = IOTA0 + 1;
			fRec3[1] = fRec3[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFt_dirt()    { return new Ft_dirt(); }

/* link with : "" */
static float Ft_slap_faustpower2_f(float value) {
	return value * value;
}
class Ft_slap : public dsp {
 private:
	float fConst0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	float fConst5;
	int IOTA0;
	float fVec0[65536];
	int iConst7;
	float fConst8;
	FAUSTFLOAT fHslider1;
	float fConst9;
	float fConst10;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider2;
 public:
	Ft_slap() {}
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
		fConst1 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst2 = 3.1415927f / fConst1;
		fConst3 = 2.0f * fConst1;
		fConst4 = 2.0f * fConst1 * std::tan(std::max<float>(0.0f, std::min<float>(439.82297f / fConst1, 1.5676547f)));
		fConst5 = 0.5f / fConst1;
		float fConst6 = 0.5f * fConst1;
		iConst7 = int(fConst6) + 1;
		fConst8 = float(iConst7);
		fConst9 = fConst6 + -2.0f;
		fConst10 = 1.0f / fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.2e+03f);
		fHslider1 = FAUSTFLOAT(0.115f);
		fHslider2 = FAUSTFLOAT(0.65f);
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
	virtual Ft_slap* clone() {
		return new Ft_slap();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider1, FAUSTFLOAT(0.115f), FAUSTFLOAT(0.03f), FAUSTFLOAT(0.25f), FAUSTFLOAT(0.00022f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(3.2e+03f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.1f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Slap", &fHslider2, FAUSTFLOAT(0.65f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fConst3 * fSlow0;
		float fSlow2 = std::sqrt(fConst3 * fSlow0 * std::min<float>(fSlow1, fConst4));
		float fSlow3 = Ft_slap_faustpower2_f(fSlow2);
		float fSlow4 = std::max<float>(std::max<float>(0.0f, fSlow1 - fSlow3 / std::max<float>(fSlow1, 1.1754944e-38f)), 0.0005f * fSlow2);
		float fSlow5 = fSlow4 + fConst5 * fSlow3;
		float fSlow6 = std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider1), fConst9));
		int iSlow7 = int(std::min<float>(fConst8, fSlow6));
		int iSlow8 = std::min<int>(iConst7, std::max<int>(0, iSlow7 + 1));
		float fSlow9 = std::floor(fSlow6);
		float fSlow10 = fSlow6 - fSlow9;
		int iSlow11 = std::min<int>(iConst7, std::max<int>(0, iSlow7));
		float fSlow12 = fSlow9 + (1.0f - fSlow6);
		float fSlow13 = 0.5f * fSlow4;
		float fSlow14 = std::max<float>(1.1754944e-38f, std::max<float>(fSlow2, fSlow4));
		float fSlow15 = 1.0f / fSlow14;
		float fSlow16 = fConst5 * fSlow5 + 1.0f;
		float fSlow17 = fSlow14 / fSlow16;
		float fSlow18 = fConst10 * fSlow17;
		float fSlow19 = fConst5 * fSlow17;
		float fSlow20 = fSlow3 / fSlow14;
		float fSlow21 = fConst10 * fSlow20;
		float fSlow22 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 65535] = fTemp0;
			float fTemp1 = fSlow15 * (fSlow13 * (fSlow12 * fVec0[(IOTA0 - iSlow11) & 65535] + fSlow10 * fVec0[(IOTA0 - iSlow8) & 65535]) - fSlow5 * fRec0[1]) - fRec1[1];
			fRec0[0] = fRec0[1] + fSlow18 * fTemp1;
			float fTemp2 = fRec0[1] + fSlow19 * fTemp1;
			fRec1[0] = fRec1[1] + fSlow21 * fTemp2;
			float fRec2 = fTemp2;
			float fTemp3 = 0.5f * fTemp0 + fSlow22 * (tanhf(fRec2 + 0.1f) - fConst0);
			output0[i0] = FAUSTFLOAT(fTemp3);
			output1[i0] = FAUSTFLOAT(fTemp3);
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFt_slap()    { return new Ft_slap(); }

class Ft_infinite : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int iVec0[2];
	float fRec1[2];
	int IOTA0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	float fRec0[131072];
	FAUSTFLOAT fHslider2;
 public:
	Ft_infinite() {}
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
		fHslider0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(0.7f);
		fHslider2 = FAUSTFLOAT(0.7f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 131072; l2 = l2 + 1) {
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
	virtual Ft_infinite* clone() {
		return new Ft_infinite();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Loop", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.1f), FAUSTFLOAT(2.5f), FAUSTFLOAT(0.0024f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Hold", &fHslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		int iSlow0 = float(fHslider0) > 0.5f;
		float fSlow1 = float(iSlow0);
		float fSlow2 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider1), 1.31e+05f));
		int iSlow3 = int(std::min<float>(131073.0f, fSlow2));
		int iSlow4 = std::min<int>(131073, std::max<int>(0, iSlow3 + 1)) + 1;
		float fSlow5 = std::floor(fSlow2);
		float fSlow6 = fSlow2 - fSlow5;
		int iSlow7 = std::min<int>(131073, std::max<int>(0, iSlow3)) + 1;
		float fSlow8 = fSlow5 + (1.0f - fSlow2);
		float fSlow9 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = iSlow0;
			fRec1[0] = 0.999f * (fRec1[1] + std::min<float>(3.4028235e+38f, float(iVec0[1] - iSlow0)));
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			fRec0[IOTA0 & 131071] = (fSlow8 * fRec0[(IOTA0 - iSlow7) & 131071] + fSlow6 * fRec0[(IOTA0 - iSlow4) & 131071]) * (0.6f * (fSlow1 + fRec1[0]) + 0.4f) + 0.5f * fTemp0 * (1.0f - fRec1[0] - fSlow1);
			float fTemp1 = 0.5f * fTemp0 + fSlow9 * fRec0[IOTA0 & 131071];
			output0[i0] = FAUSTFLOAT(fTemp1);
			output1[i0] = FAUSTFLOAT(fTemp1);
			iVec0[1] = iVec0[0];
			fRec1[1] = fRec1[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFt_infinite()    { return new Ft_infinite(); }

static float Ft_multitap_faustpower6_f(float value) {
	return value * value * value * value * value * value;
}
static float Ft_multitap_faustpower4_f(float value) {
	return value * value * value * value;
}
static float Ft_multitap_faustpower2_f(float value) {
	return value * value;
}
static float Ft_multitap_faustpower7_f(float value) {
	return value * value * value * value * value * value * value;
}
static float Ft_multitap_faustpower5_f(float value) {
	return value * value * value * value * value;
}
static float Ft_multitap_faustpower3_f(float value) {
	return value * value * value;
}
class Ft_multitap : public dsp {
 private:
	int IOTA0;
	float fVec0[131072];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
 public:
	Ft_multitap() {}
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
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(0.6f);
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
	virtual Ft_multitap* clone() {
		return new Ft_multitap();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.1f), FAUSTFLOAT(2.5f), FAUSTFLOAT(0.0024f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Bunching", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0027f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Fade", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.3f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0007f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * std::pow(0.875f, fSlow0), 1.31e+05f));
		int iSlow3 = int(std::min<float>(131073.0f, fSlow2));
		int iSlow4 = std::min<int>(131073, std::max<int>(0, iSlow3 + 1));
		float fSlow5 = std::floor(fSlow2);
		float fSlow6 = fSlow2 - fSlow5;
		int iSlow7 = std::min<int>(131073, std::max<int>(0, iSlow3));
		float fSlow8 = fSlow5 + (1.0f - fSlow2);
		float fSlow9 = float(fHslider2);
		float fSlow10 = Ft_multitap_faustpower6_f(fSlow9);
		float fSlow11 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * std::pow(0.625f, fSlow0), 1.31e+05f));
		int iSlow12 = int(std::min<float>(131073.0f, fSlow11));
		int iSlow13 = std::min<int>(131073, std::max<int>(0, iSlow12 + 1));
		float fSlow14 = std::floor(fSlow11);
		float fSlow15 = fSlow11 - fSlow14;
		int iSlow16 = std::min<int>(131073, std::max<int>(0, iSlow12));
		float fSlow17 = fSlow14 + (1.0f - fSlow11);
		float fSlow18 = Ft_multitap_faustpower4_f(fSlow9);
		float fSlow19 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * std::pow(0.375f, fSlow0), 1.31e+05f));
		int iSlow20 = int(std::min<float>(131073.0f, fSlow19));
		int iSlow21 = std::min<int>(131073, std::max<int>(0, iSlow20 + 1));
		float fSlow22 = std::floor(fSlow19);
		float fSlow23 = fSlow19 - fSlow22;
		int iSlow24 = std::min<int>(131073, std::max<int>(0, iSlow20));
		float fSlow25 = fSlow22 + (1.0f - fSlow19);
		float fSlow26 = Ft_multitap_faustpower2_f(fSlow9);
		float fSlow27 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * std::pow(0.125f, fSlow0), 1.31e+05f));
		int iSlow28 = int(std::min<float>(131073.0f, fSlow27));
		int iSlow29 = std::min<int>(131073, std::max<int>(0, iSlow28 + 1));
		float fSlow30 = std::floor(fSlow27);
		float fSlow31 = fSlow27 - fSlow30;
		int iSlow32 = std::min<int>(131073, std::max<int>(0, iSlow28));
		float fSlow33 = fSlow30 + (1.0f - fSlow27);
		float fSlow34 = 0.5f * float(fHslider3);
		float fSlow35 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * std::pow(1.0f, fSlow0), 1.31e+05f));
		int iSlow36 = int(std::min<float>(131073.0f, fSlow35));
		int iSlow37 = std::min<int>(131073, std::max<int>(0, iSlow36 + 1));
		float fSlow38 = std::floor(fSlow35);
		float fSlow39 = fSlow35 - fSlow38;
		int iSlow40 = std::min<int>(131073, std::max<int>(0, iSlow36));
		float fSlow41 = fSlow38 + (1.0f - fSlow35);
		float fSlow42 = Ft_multitap_faustpower7_f(fSlow9);
		float fSlow43 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * std::pow(0.75f, fSlow0), 1.31e+05f));
		int iSlow44 = int(std::min<float>(131073.0f, fSlow43));
		int iSlow45 = std::min<int>(131073, std::max<int>(0, iSlow44 + 1));
		float fSlow46 = std::floor(fSlow43);
		float fSlow47 = fSlow43 - fSlow46;
		int iSlow48 = std::min<int>(131073, std::max<int>(0, iSlow44));
		float fSlow49 = fSlow46 + (1.0f - fSlow43);
		float fSlow50 = Ft_multitap_faustpower5_f(fSlow9);
		float fSlow51 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * std::pow(0.5f, fSlow0), 1.31e+05f));
		int iSlow52 = int(std::min<float>(131073.0f, fSlow51));
		int iSlow53 = std::min<int>(131073, std::max<int>(0, iSlow52 + 1));
		float fSlow54 = std::floor(fSlow51);
		float fSlow55 = fSlow51 - fSlow54;
		int iSlow56 = std::min<int>(131073, std::max<int>(0, iSlow52));
		float fSlow57 = fSlow54 + (1.0f - fSlow51);
		float fSlow58 = Ft_multitap_faustpower3_f(fSlow9);
		float fSlow59 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow1 * std::pow(0.25f, fSlow0), 1.31e+05f));
		int iSlow60 = int(std::min<float>(131073.0f, fSlow59));
		int iSlow61 = std::min<int>(131073, std::max<int>(0, iSlow60 + 1));
		float fSlow62 = std::floor(fSlow59);
		float fSlow63 = fSlow59 - fSlow62;
		int iSlow64 = std::min<int>(131073, std::max<int>(0, iSlow60));
		float fSlow65 = fSlow62 + (1.0f - fSlow59);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = fTemp1 + fTemp0;
			fVec0[IOTA0 & 131071] = fTemp2;
			output0[i0] = FAUSTFLOAT(fTemp1 + fSlow34 * (fSlow33 * fVec0[(IOTA0 - iSlow32) & 131071] + fSlow31 * fVec0[(IOTA0 - iSlow29) & 131071] + fSlow26 * (fSlow25 * fVec0[(IOTA0 - iSlow24) & 131071] + fSlow23 * fVec0[(IOTA0 - iSlow21) & 131071]) + fSlow18 * (fSlow17 * fVec0[(IOTA0 - iSlow16) & 131071] + fSlow15 * fVec0[(IOTA0 - iSlow13) & 131071]) + fSlow10 * (fSlow8 * fVec0[(IOTA0 - iSlow7) & 131071] + fSlow6 * fVec0[(IOTA0 - iSlow4) & 131071])));
			output1[i0] = FAUSTFLOAT(fTemp0 + fSlow34 * (fSlow9 * (fSlow65 * fVec0[(IOTA0 - iSlow64) & 131071] + fSlow63 * fVec0[(IOTA0 - iSlow61) & 131071]) + fSlow58 * (fSlow57 * fVec0[(IOTA0 - iSlow56) & 131071] + fSlow55 * fVec0[(IOTA0 - iSlow53) & 131071]) + fSlow50 * (fSlow49 * fVec0[(IOTA0 - iSlow48) & 131071] + fSlow47 * fVec0[(IOTA0 - iSlow45) & 131071]) + fSlow42 * (fSlow41 * fVec0[(IOTA0 - iSlow40) & 131071] + fSlow39 * fVec0[(IOTA0 - iSlow37) & 131071])));
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFt_multitap()    { return new Ft_multitap(); }

class Ft_tremSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFt_tremSIG0() {
		return 0;
	}
	int getNumOutputsFt_tremSIG0() {
		return 1;
	}
	void instanceInitFt_tremSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFt_tremSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Ft_tremSIG0* newFt_tremSIG0() { return (Ft_tremSIG0*)new Ft_tremSIG0(); }
static void deleteFt_tremSIG0(Ft_tremSIG0* dsp) { delete dsp; }
static float ftbl0Ft_tremSIG0[65536];
class Ft_trem : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	int IOTA0;
	FAUSTFLOAT fHslider2;
	float fConst3;
	float fConst4;
	float fRec4[2];
	FAUSTFLOAT fHslider3;
	float fRec3[131072];
	FAUSTFLOAT fHslider4;
	float fRec7[2];
	float fRec6[131072];
 public:
	Ft_trem() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ft_tremSIG0* sig0 = newFt_tremSIG0();
		sig0->instanceInitFt_tremSIG0(sample_rate);
		sig0->fillFt_tremSIG0(65536, ftbl0Ft_tremSIG0);
		deleteFt_tremSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		float fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(15707.963f / fConst0, 1.5676547f)));
		fConst3 = fConst2 * std::min<float>(3.4028235e+38f, 1.0f / (fConst2 + 1.0f));
		fConst4 = 2.0f * fConst3;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(6.0f);
		fHslider1 = FAUSTFLOAT(0.9f);
		fHslider2 = FAUSTFLOAT(0.4f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(0.7f);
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
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 131072; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 131072; l8 = l8 + 1) {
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
	virtual Ft_trem* clone() {
		return new Ft_trem();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.3f), FAUSTFLOAT(0.00125f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(16.0f), FAUSTFLOAT(0.0155f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Level", &fHslider4, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow5 = 0.5f * float(fHslider1);
		float fSlow6 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider2), 1.31e+05f));
		int iSlow7 = int(std::min<float>(131073.0f, fSlow6));
		int iSlow8 = std::min<int>(131073, std::max<int>(0, iSlow7 + 1));
		int iSlow9 = iSlow8 + 1;
		float fSlow10 = std::floor(fSlow6);
		float fSlow11 = fSlow6 - fSlow10;
		int iSlow12 = std::min<int>(131073, std::max<int>(0, iSlow7));
		int iSlow13 = iSlow12 + 1;
		float fSlow14 = fSlow10 + (1.0f - fSlow6);
		float fSlow15 = float(fHslider3);
		float fSlow16 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 1.0f - fSlow5 * (ftbl0Ft_tremSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))] + 1.0f);
			float fTemp3 = fSlow14 * fRec3[(IOTA0 - iSlow13) & 131071] + fSlow11 * fRec3[(IOTA0 - iSlow9) & 131071] - fRec4[1];
			fRec4[0] = fRec4[1] + fConst4 * fTemp3;
			float fRec5 = fRec4[1] + fConst3 * fTemp3;
			float fTemp4 = float(input0[i0]);
			fRec3[IOTA0 & 131071] = fTemp4 + fSlow15 * fRec5;
			output0[i0] = FAUSTFLOAT(fTemp4 + fSlow16 * (fSlow14 * fRec3[(IOTA0 - iSlow12) & 131071] + fSlow11 * fRec3[(IOTA0 - iSlow8) & 131071]) * fTemp2);
			float fTemp5 = fSlow14 * fRec6[(IOTA0 - iSlow13) & 131071] + fSlow11 * fRec6[(IOTA0 - iSlow9) & 131071] - fRec7[1];
			fRec7[0] = fRec7[1] + fConst4 * fTemp5;
			float fRec8 = fRec7[1] + fConst3 * fTemp5;
			float fTemp6 = float(input1[i0]);
			fRec6[IOTA0 & 131071] = fTemp6 + fSlow15 * fRec8;
			output1[i0] = FAUSTFLOAT(fTemp6 + fSlow16 * fTemp2 * (fSlow14 * fRec6[(IOTA0 - iSlow12) & 131071] + fSlow11 * fRec6[(IOTA0 - iSlow8) & 131071]));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			IOTA0 = IOTA0 + 1;
			fRec4[1] = fRec4[0];
			fRec7[1] = fRec7[0];
		}
	}
};
dsp* makeFt_trem()    { return new Ft_trem(); }

class Ft_duck : public dsp {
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
 public:
	Ft_duck() {}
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
		fConst2 = std::exp(-(2e+02f / fConst0));
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(17278.76f / fConst0, 1.5676547f)));
		fConst4 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = 2.0f * fConst4;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(8.0f);
		fHslider2 = FAUSTFLOAT(0.4f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(0.9f);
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
	virtual Ft_duck* clone() {
		return new Ft_duck();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Patience", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00147f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Manners", &fHslider1, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.3f), FAUSTFLOAT(0.00125f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Level", &fHslider4, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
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
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? fConst2 : fSlow2);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			float fTemp3 = fSlow12 * fRec1[(IOTA0 - iSlow11) & 131071] + fSlow9 * fRec1[(IOTA0 - iSlow7) & 131071] - fRec2[1];
			fRec2[0] = fRec2[1] + fConst5 * fTemp3;
			float fRec3 = fRec2[1] + fConst4 * fTemp3;
			fRec1[IOTA0 & 131071] = fTemp0 + fSlow13 * fRec3;
			float fTemp4 = fTemp0 + fSlow14 * ((fSlow12 * fRec1[(IOTA0 - iSlow10) & 131071] + fSlow9 * fRec1[(IOTA0 - iSlow6) & 131071]) / (fSlow3 * fRec0[0] + 1.0f));
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFt_duck()    { return new Ft_duck(); }

class Ft_lofi8 : public dsp {
 private:
	int iVec0[2];
	int IOTA0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fConst3;
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst4;
	int iRec4[2];
	int iRec5[2];
	float fVec1[2];
	float fRec3[2];
	float fRec0[131072];
	FAUSTFLOAT fHslider4;
 public:
	Ft_lofi8() {}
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
		fConst4 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.34f);
		fHslider1 = FAUSTFLOAT(8.0f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(9e+03f);
		fHslider4 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec4[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec5[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 131072; l6 = l6 + 1) {
			fRec0[l6] = 0.0f;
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
	virtual Ft_lofi8* clone() {
		return new Ft_lofi8();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider3, FAUSTFLOAT(9e+03f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(2.4e+04f), FAUSTFLOAT(22.0f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider0, FAUSTFLOAT(0.34f), FAUSTFLOAT(0.04f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00096f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.97f), FAUSTFLOAT(0.00097f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Bits", &fHslider1, FAUSTFLOAT(8.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Level", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow9 = std::pow(2.0f, float(fHslider1) + -1.0f);
		float fSlow10 = 1.0f / fSlow9;
		float fSlow11 = float(fHslider2);
		float fSlow12 = fConst4 * float(fHslider3);
		float fSlow13 = 1.0737418e+09f * (fSlow12 - std::rint(fSlow12));
		float fSlow14 = std::floor(fSlow13);
		int iSlow15 = int(16777216.0f * (fSlow13 - fSlow14));
		int iSlow16 = int(fSlow14);
		float fSlow17 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = fSlow10 * std::floor(fSlow9 * (fSlow8 * fRec0[(IOTA0 - iSlow7) & 131071] + fSlow5 * fRec0[(IOTA0 - iSlow3) & 131071]) + 0.5f) - fRec1[1];
			fRec1[0] = fRec1[1] + fConst3 * fTemp0;
			float fRec2 = fRec1[1] + fConst2 * fTemp0;
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow15 + iRec5[1];
			iRec4[0] = ((iTemp1) ? 0 : (iSlow16 + iRec4[1] + (iTemp2 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = float(iRec4[0] >> 6);
			fVec1[0] = fTemp3;
			float fTemp4 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			fRec3[0] = ((float((5.9604645e-08f * (fTemp3 - fVec1[1])) < 0.0f) > 0.5f) ? fTemp4 : fRec3[1]);
			fRec0[IOTA0 & 131071] = fRec3[0] + fSlow11 * fRec2;
			float fTemp5 = fTemp4 + fSlow17 * (fSlow8 * fRec0[(IOTA0 - iSlow6) & 131071] + fSlow5 * fRec0[(IOTA0 - iSlow2) & 131071]);
			output0[i0] = FAUSTFLOAT(fTemp5);
			output1[i0] = FAUSTFLOAT(fTemp5);
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			fVec1[1] = fVec1[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFt_lofi8()    { return new Ft_lofi8(); }

/* link with : "" */
class Fr_springs : public dsp {
 private:
	float fConst0;
	int IOTA0;
	int fSampleRate;
	int iConst8;
	float fConst10;
	int iConst11;
	float fConst12;
	float fVec0[2];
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
	float fRec42[2];
	float fRec41[2];
	float fRec40[2];
	float fRec39[2];
	float fRec38[2];
	float fRec37[2];
	float fRec36[2];
	float fRec35[2];
	float fRec34[2];
	float fRec33[2];
	FAUSTFLOAT fHslider0;
	float fConst13;
	float fRec31[2];
	FAUSTFLOAT fHslider1;
	float fConst15;
	float fConst16;
	float fRec59[2];
	float fConst18;
	float fConst19;
	float fRec57[2];
	float fRec30[8192];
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
	float fRec9[2];
	float fRec8[2];
	float fRec7[2];
	float fRec6[2];
	float fRec5[2];
	float fRec4[2];
	float fRec3[2];
	float fRec2[2];
	float fRec1[2];
	float fRec0[2];
	int iConst22;
	float fConst24;
	int iConst25;
	float fConst26;
	float fVec1[2];
	float fRec117[2];
	float fRec116[2];
	float fRec115[2];
	float fRec114[2];
	float fRec113[2];
	float fRec112[2];
	float fRec111[2];
	float fRec110[2];
	float fRec109[2];
	float fRec108[2];
	float fRec107[2];
	float fRec106[2];
	float fRec105[2];
	float fRec104[2];
	float fRec103[2];
	float fRec102[2];
	float fRec101[2];
	float fRec100[2];
	float fRec99[2];
	float fRec98[2];
	float fRec97[2];
	float fRec96[2];
	float fRec95[2];
	float fRec94[2];
	float fRec92[2];
	float fRec91[8192];
	float fRec90[2];
	float fRec89[2];
	float fRec88[2];
	float fRec87[2];
	float fRec86[2];
	float fRec85[2];
	float fRec84[2];
	float fRec83[2];
	float fRec82[2];
	float fRec81[2];
	float fRec80[2];
	float fRec79[2];
	float fRec78[2];
	float fRec77[2];
	float fRec76[2];
	float fRec75[2];
	float fRec74[2];
	float fRec73[2];
	float fRec72[2];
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
	FAUSTFLOAT fHslider2;
 public:
	Fr_springs() {}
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
		float fConst2 = 0.5f * fConst1;
		int iConst3 = int(fConst2) + 1;
		float fConst4 = float(iConst3);
		float fConst5 = fConst2 + -2.0f;
		float fConst6 = std::max<float>(0.0f, std::min<float>(0.041f * fConst1, fConst5));
		int iConst7 = int(std::min<float>(fConst4, fConst6));
		iConst8 = std::min<int>(iConst3, std::max<int>(0, iConst7 + 1)) + 1;
		float fConst9 = std::floor(fConst6);
		fConst10 = fConst6 - fConst9;
		iConst11 = std::min<int>(iConst3, std::max<int>(0, iConst7)) + 1;
		fConst12 = fConst9 + (1.0f - fConst6);
		fConst13 = 3.1415927f / fConst1;
		float fConst14 = std::tan(std::max<float>(0.0f, std::min<float>(471.2389f / fConst1, 1.5676547f)));
		fConst15 = std::min<float>(3.4028235e+38f, 1.0f / (fConst14 + 1.0f));
		fConst16 = 2.0f * fConst14 * fConst15;
		float fConst17 = std::tan(std::max<float>(0.0f, std::min<float>(14137.167f / fConst1, 1.5676547f)));
		fConst18 = fConst17 * std::min<float>(3.4028235e+38f, 1.0f / (fConst17 + 1.0f));
		fConst19 = 2.0f * fConst18;
		float fConst20 = std::max<float>(0.0f, std::min<float>(0.033f * fConst1, fConst5));
		int iConst21 = int(std::min<float>(fConst4, fConst20));
		iConst22 = std::min<int>(iConst3, std::max<int>(0, iConst21 + 1)) + 1;
		float fConst23 = std::floor(fConst20);
		fConst24 = fConst20 - fConst23;
		iConst25 = std::min<int>(iConst3, std::max<int>(0, iConst21)) + 1;
		fConst26 = fConst23 + (1.0f - fConst20);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.2e+03f);
		fHslider1 = FAUSTFLOAT(0.72f);
		fHslider2 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec56[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec55[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec54[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec53[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec52[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec51[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec50[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec49[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec48[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec47[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec46[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec45[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec44[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec43[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec42[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec41[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec40[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec39[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec38[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec37[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec36[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec35[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec34[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec33[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec31[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec59[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec57[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 8192; l28 = l28 + 1) {
			fRec30[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec29[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec28[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec27[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec26[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec25[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec24[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec23[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec22[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec21[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec20[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec19[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec18[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec17[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec16[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec15[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec14[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec13[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec12[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec11[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec10[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec9[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec8[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec7[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec6[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec5[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec4[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec3[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec2[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec1[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec0[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fVec1[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec117[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec116[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec115[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec114[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec113[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec112[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec111[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec110[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec109[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec108[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec107[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec106[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec105[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fRec104[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec103[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec102[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec101[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec100[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec99[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec98[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec97[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec96[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec95[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec94[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec92[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 8192; l85 = l85 + 1) {
			fRec91[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec90[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec89[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec88[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec87[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec86[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec85[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec84[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec83[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec82[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec81[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			fRec80[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			fRec79[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			fRec78[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 2; l99 = l99 + 1) {
			fRec77[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = l100 + 1) {
			fRec76[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fRec75[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = l102 + 1) {
			fRec74[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 2; l103 = l103 + 1) {
			fRec73[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fRec72[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = l105 + 1) {
			fRec71[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = l106 + 1) {
			fRec70[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec69[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = l108 + 1) {
			fRec68[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 2; l109 = l109 + 1) {
			fRec67[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = l110 + 1) {
			fRec66[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = l111 + 1) {
			fRec65[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fRec64[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = l113 + 1) {
			fRec63[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2; l114 = l114 + 1) {
			fRec62[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = l115 + 1) {
			fRec61[l115] = 0.0f;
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
	virtual Fr_springs* clone() {
		return new Fr_springs();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0012f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(3.2e+03f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(7e+03f), FAUSTFLOAT(6.1f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Dwell", &fHslider1, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.93f), FAUSTFLOAT(0.00093f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst13 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 + 1.0f));
		float fSlow2 = 2.0f * fSlow1;
		float fSlow3 = float(fHslider1);
		float fSlow4 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fConst12 * fRec30[(IOTA0 - iConst11) & 8191] + fConst10 * fRec30[(IOTA0 - iConst8) & 8191];
			fVec0[0] = fTemp0;
			fRec56[0] = fVec0[1] - 0.3355f * (fRec56[1] - fTemp0);
			fRec55[0] = fRec56[1] + 0.3355f * (fRec56[0] - fRec55[1]);
			fRec54[0] = fRec55[1] + 0.3355f * (fRec55[0] - fRec54[1]);
			fRec53[0] = fRec54[1] + 0.3355f * (fRec54[0] - fRec53[1]);
			fRec52[0] = fRec53[1] + 0.3355f * (fRec53[0] - fRec52[1]);
			fRec51[0] = fRec52[1] + 0.3355f * (fRec52[0] - fRec51[1]);
			fRec50[0] = fRec51[1] + 0.3355f * (fRec51[0] - fRec50[1]);
			fRec49[0] = fRec50[1] + 0.3355f * (fRec50[0] - fRec49[1]);
			fRec48[0] = fRec49[1] + 0.3355f * (fRec49[0] - fRec48[1]);
			fRec47[0] = fRec48[1] + 0.3355f * (fRec48[0] - fRec47[1]);
			fRec46[0] = fRec47[1] + 0.3355f * (fRec47[0] - fRec46[1]);
			fRec45[0] = fRec46[1] + 0.3355f * (fRec46[0] - fRec45[1]);
			fRec44[0] = fRec45[1] + 0.3355f * (fRec45[0] - fRec44[1]);
			fRec43[0] = fRec44[1] + 0.3355f * (fRec44[0] - fRec43[1]);
			fRec42[0] = fRec43[1] + 0.3355f * (fRec43[0] - fRec42[1]);
			fRec41[0] = fRec42[1] + 0.3355f * (fRec42[0] - fRec41[1]);
			fRec40[0] = fRec41[1] + 0.3355f * (fRec41[0] - fRec40[1]);
			fRec39[0] = fRec40[1] + 0.3355f * (fRec40[0] - fRec39[1]);
			fRec38[0] = fRec39[1] + 0.3355f * (fRec39[0] - fRec38[1]);
			fRec37[0] = fRec38[1] + 0.3355f * (fRec38[0] - fRec37[1]);
			fRec36[0] = fRec37[1] + 0.3355f * (fRec37[0] - fRec36[1]);
			fRec35[0] = fRec36[1] + 0.3355f * (fRec36[0] - fRec35[1]);
			fRec34[0] = fRec35[1] + 0.3355f * (fRec35[0] - fRec34[1]);
			fRec33[0] = fRec34[1] + 0.3355f * (fRec34[0] - fRec33[1]);
			float fTemp1 = fRec33[0] - fRec31[1];
			fRec31[0] = fRec31[1] + fSlow2 * fTemp1;
			float fRec32 = fRec31[1] + fSlow1 * fTemp1;
			float fTemp2 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp3 = fTemp2 - fRec59[1];
			fRec59[0] = fRec59[1] + fConst16 * fTemp3;
			float fRec60 = fConst15 * fTemp3;
			float fTemp4 = fRec60 - fRec57[1];
			fRec57[0] = fRec57[1] + fConst19 * fTemp4;
			float fRec58 = fRec57[1] + fConst18 * fTemp4;
			float fTemp5 = tanhf(fRec58 + 0.1f);
			fRec30[IOTA0 & 8191] = fTemp5 - fSlow3 * fRec32 - fConst0;
			fRec29[0] = fRec30[(IOTA0 - 1) & 8191] + 0.366f * (fRec30[IOTA0 & 8191] - fRec29[1]);
			fRec28[0] = fRec29[1] + 0.366f * (fRec29[0] - fRec28[1]);
			fRec27[0] = fRec28[1] + 0.366f * (fRec28[0] - fRec27[1]);
			fRec26[0] = fRec27[1] + 0.366f * (fRec27[0] - fRec26[1]);
			fRec25[0] = fRec26[1] + 0.366f * (fRec26[0] - fRec25[1]);
			fRec24[0] = fRec25[1] + 0.366f * (fRec25[0] - fRec24[1]);
			fRec23[0] = fRec24[1] + 0.366f * (fRec24[0] - fRec23[1]);
			fRec22[0] = fRec23[1] + 0.366f * (fRec23[0] - fRec22[1]);
			fRec21[0] = fRec22[1] + 0.366f * (fRec22[0] - fRec21[1]);
			fRec20[0] = fRec21[1] + 0.366f * (fRec21[0] - fRec20[1]);
			fRec19[0] = fRec20[1] + 0.366f * (fRec20[0] - fRec19[1]);
			fRec18[0] = fRec19[1] + 0.366f * (fRec19[0] - fRec18[1]);
			fRec17[0] = fRec18[1] + 0.366f * (fRec18[0] - fRec17[1]);
			fRec16[0] = fRec17[1] + 0.366f * (fRec17[0] - fRec16[1]);
			fRec15[0] = fRec16[1] + 0.366f * (fRec16[0] - fRec15[1]);
			fRec14[0] = fRec15[1] + 0.366f * (fRec15[0] - fRec14[1]);
			fRec13[0] = fRec14[1] + 0.366f * (fRec14[0] - fRec13[1]);
			fRec12[0] = fRec13[1] + 0.366f * (fRec13[0] - fRec12[1]);
			fRec11[0] = fRec12[1] + 0.366f * (fRec12[0] - fRec11[1]);
			fRec10[0] = fRec11[1] + 0.366f * (fRec11[0] - fRec10[1]);
			fRec9[0] = fRec10[1] + 0.366f * (fRec10[0] - fRec9[1]);
			fRec8[0] = fRec9[1] + 0.366f * (fRec9[0] - fRec8[1]);
			fRec7[0] = fRec8[1] + 0.366f * (fRec8[0] - fRec7[1]);
			fRec6[0] = fRec7[1] + 0.366f * (fRec7[0] - fRec6[1]);
			fRec5[0] = fRec6[1] + 0.366f * (fRec6[0] - fRec5[1]);
			fRec4[0] = fRec5[1] + 0.366f * (fRec5[0] - fRec4[1]);
			fRec3[0] = fRec4[1] + 0.366f * (fRec4[0] - fRec3[1]);
			fRec2[0] = fRec3[1] + 0.366f * (fRec3[0] - fRec2[1]);
			fRec1[0] = fRec2[1] + 0.366f * (fRec2[0] - fRec1[1]);
			fRec0[0] = fRec1[1] + 0.366f * (fRec1[0] - fRec0[1]);
			float fTemp6 = fConst26 * fRec91[(IOTA0 - iConst25) & 8191] + fConst24 * fRec91[(IOTA0 - iConst22) & 8191];
			fVec1[0] = fTemp6;
			fRec117[0] = fVec1[1] - 0.374f * (fRec117[1] - fTemp6);
			fRec116[0] = fRec117[1] + 0.374f * (fRec117[0] - fRec116[1]);
			fRec115[0] = fRec116[1] + 0.374f * (fRec116[0] - fRec115[1]);
			fRec114[0] = fRec115[1] + 0.374f * (fRec115[0] - fRec114[1]);
			fRec113[0] = fRec114[1] + 0.374f * (fRec114[0] - fRec113[1]);
			fRec112[0] = fRec113[1] + 0.374f * (fRec113[0] - fRec112[1]);
			fRec111[0] = fRec112[1] + 0.374f * (fRec112[0] - fRec111[1]);
			fRec110[0] = fRec111[1] + 0.374f * (fRec111[0] - fRec110[1]);
			fRec109[0] = fRec110[1] + 0.374f * (fRec110[0] - fRec109[1]);
			fRec108[0] = fRec109[1] + 0.374f * (fRec109[0] - fRec108[1]);
			fRec107[0] = fRec108[1] + 0.374f * (fRec108[0] - fRec107[1]);
			fRec106[0] = fRec107[1] + 0.374f * (fRec107[0] - fRec106[1]);
			fRec105[0] = fRec106[1] + 0.374f * (fRec106[0] - fRec105[1]);
			fRec104[0] = fRec105[1] + 0.374f * (fRec105[0] - fRec104[1]);
			fRec103[0] = fRec104[1] + 0.374f * (fRec104[0] - fRec103[1]);
			fRec102[0] = fRec103[1] + 0.374f * (fRec103[0] - fRec102[1]);
			fRec101[0] = fRec102[1] + 0.374f * (fRec102[0] - fRec101[1]);
			fRec100[0] = fRec101[1] + 0.374f * (fRec101[0] - fRec100[1]);
			fRec99[0] = fRec100[1] + 0.374f * (fRec100[0] - fRec99[1]);
			fRec98[0] = fRec99[1] + 0.374f * (fRec99[0] - fRec98[1]);
			fRec97[0] = fRec98[1] + 0.374f * (fRec98[0] - fRec97[1]);
			fRec96[0] = fRec97[1] + 0.374f * (fRec97[0] - fRec96[1]);
			fRec95[0] = fRec96[1] + 0.374f * (fRec96[0] - fRec95[1]);
			fRec94[0] = fRec95[1] + 0.374f * (fRec95[0] - fRec94[1]);
			float fTemp7 = fRec94[0] - fRec92[1];
			fRec92[0] = fRec92[1] + fSlow2 * fTemp7;
			float fRec93 = fRec92[1] + fSlow1 * fTemp7;
			fRec91[IOTA0 & 8191] = fTemp5 - fSlow3 * fRec93 - fConst0;
			fRec90[0] = fRec91[(IOTA0 - 1) & 8191] + 0.408f * (fRec91[IOTA0 & 8191] - fRec90[1]);
			fRec89[0] = fRec90[1] + 0.408f * (fRec90[0] - fRec89[1]);
			fRec88[0] = fRec89[1] + 0.408f * (fRec89[0] - fRec88[1]);
			fRec87[0] = fRec88[1] + 0.408f * (fRec88[0] - fRec87[1]);
			fRec86[0] = fRec87[1] + 0.408f * (fRec87[0] - fRec86[1]);
			fRec85[0] = fRec86[1] + 0.408f * (fRec86[0] - fRec85[1]);
			fRec84[0] = fRec85[1] + 0.408f * (fRec85[0] - fRec84[1]);
			fRec83[0] = fRec84[1] + 0.408f * (fRec84[0] - fRec83[1]);
			fRec82[0] = fRec83[1] + 0.408f * (fRec83[0] - fRec82[1]);
			fRec81[0] = fRec82[1] + 0.408f * (fRec82[0] - fRec81[1]);
			fRec80[0] = fRec81[1] + 0.408f * (fRec81[0] - fRec80[1]);
			fRec79[0] = fRec80[1] + 0.408f * (fRec80[0] - fRec79[1]);
			fRec78[0] = fRec79[1] + 0.408f * (fRec79[0] - fRec78[1]);
			fRec77[0] = fRec78[1] + 0.408f * (fRec78[0] - fRec77[1]);
			fRec76[0] = fRec77[1] + 0.408f * (fRec77[0] - fRec76[1]);
			fRec75[0] = fRec76[1] + 0.408f * (fRec76[0] - fRec75[1]);
			fRec74[0] = fRec75[1] + 0.408f * (fRec75[0] - fRec74[1]);
			fRec73[0] = fRec74[1] + 0.408f * (fRec74[0] - fRec73[1]);
			fRec72[0] = fRec73[1] + 0.408f * (fRec73[0] - fRec72[1]);
			fRec71[0] = fRec72[1] + 0.408f * (fRec72[0] - fRec71[1]);
			fRec70[0] = fRec71[1] + 0.408f * (fRec71[0] - fRec70[1]);
			fRec69[0] = fRec70[1] + 0.408f * (fRec70[0] - fRec69[1]);
			fRec68[0] = fRec69[1] + 0.408f * (fRec69[0] - fRec68[1]);
			fRec67[0] = fRec68[1] + 0.408f * (fRec68[0] - fRec67[1]);
			fRec66[0] = fRec67[1] + 0.408f * (fRec67[0] - fRec66[1]);
			fRec65[0] = fRec66[1] + 0.408f * (fRec66[0] - fRec65[1]);
			fRec64[0] = fRec65[1] + 0.408f * (fRec65[0] - fRec64[1]);
			fRec63[0] = fRec64[1] + 0.408f * (fRec64[0] - fRec63[1]);
			fRec62[0] = fRec63[1] + 0.408f * (fRec63[0] - fRec62[1]);
			fRec61[0] = fRec62[1] + 0.408f * (fRec62[0] - fRec61[1]);
			float fTemp8 = fTemp2 + fSlow4 * (fRec61[0] + fRec0[0]);
			output0[i0] = FAUSTFLOAT(fTemp8);
			output1[i0] = FAUSTFLOAT(fTemp8);
			IOTA0 = IOTA0 + 1;
			fVec0[1] = fVec0[0];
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
			fRec42[1] = fRec42[0];
			fRec41[1] = fRec41[0];
			fRec40[1] = fRec40[0];
			fRec39[1] = fRec39[0];
			fRec38[1] = fRec38[0];
			fRec37[1] = fRec37[0];
			fRec36[1] = fRec36[0];
			fRec35[1] = fRec35[0];
			fRec34[1] = fRec34[0];
			fRec33[1] = fRec33[0];
			fRec31[1] = fRec31[0];
			fRec59[1] = fRec59[0];
			fRec57[1] = fRec57[0];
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
			fRec9[1] = fRec9[0];
			fRec8[1] = fRec8[0];
			fRec7[1] = fRec7[0];
			fRec6[1] = fRec6[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec2[1] = fRec2[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
			fVec1[1] = fVec1[0];
			fRec117[1] = fRec117[0];
			fRec116[1] = fRec116[0];
			fRec115[1] = fRec115[0];
			fRec114[1] = fRec114[0];
			fRec113[1] = fRec113[0];
			fRec112[1] = fRec112[0];
			fRec111[1] = fRec111[0];
			fRec110[1] = fRec110[0];
			fRec109[1] = fRec109[0];
			fRec108[1] = fRec108[0];
			fRec107[1] = fRec107[0];
			fRec106[1] = fRec106[0];
			fRec105[1] = fRec105[0];
			fRec104[1] = fRec104[0];
			fRec103[1] = fRec103[0];
			fRec102[1] = fRec102[0];
			fRec101[1] = fRec101[0];
			fRec100[1] = fRec100[0];
			fRec99[1] = fRec99[0];
			fRec98[1] = fRec98[0];
			fRec97[1] = fRec97[0];
			fRec96[1] = fRec96[0];
			fRec95[1] = fRec95[0];
			fRec94[1] = fRec94[0];
			fRec92[1] = fRec92[0];
			fRec90[1] = fRec90[0];
			fRec89[1] = fRec89[0];
			fRec88[1] = fRec88[0];
			fRec87[1] = fRec87[0];
			fRec86[1] = fRec86[0];
			fRec85[1] = fRec85[0];
			fRec84[1] = fRec84[0];
			fRec83[1] = fRec83[0];
			fRec82[1] = fRec82[0];
			fRec81[1] = fRec81[0];
			fRec80[1] = fRec80[0];
			fRec79[1] = fRec79[0];
			fRec78[1] = fRec78[0];
			fRec77[1] = fRec77[0];
			fRec76[1] = fRec76[0];
			fRec75[1] = fRec75[0];
			fRec74[1] = fRec74[0];
			fRec73[1] = fRec73[0];
			fRec72[1] = fRec72[0];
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
		}
	}
};
dsp* makeFr_springs()    { return new Fr_springs(); }

class Fr_room : public dsp {
 private:
	int IOTA0;
	float fVec0[512];
	int fSampleRate;
	int iConst3;
	float fConst5;
	int iConst6;
	float fConst7;
	float fRec10[2];
	float fVec1[4096];
	int iConst10;
	float fConst12;
	int iConst13;
	float fConst14;
	FAUSTFLOAT fHslider0;
	float fConst15;
	float fRec8[2];
	FAUSTFLOAT fHslider1;
	float fVec2[1024];
	int iConst18;
	float fConst20;
	int iConst21;
	float fConst22;
	float fRec14[2];
	float fVec3[4096];
	int iConst25;
	float fConst27;
	int iConst28;
	float fConst29;
	float fRec12[2];
	float fVec4[1024];
	int iConst32;
	float fConst34;
	int iConst35;
	float fConst36;
	float fRec18[2];
	float fVec5[8192];
	int iConst39;
	float fConst41;
	int iConst42;
	float fConst43;
	float fRec16[2];
	float fVec6[256];
	int iConst46;
	float fConst48;
	int iConst49;
	float fConst50;
	float fRec22[2];
	float fVec7[4096];
	int iConst53;
	float fConst55;
	int iConst56;
	float fConst57;
	float fRec20[2];
	float fVec8[2048];
	int iConst60;
	float fConst62;
	int iConst63;
	float fConst64;
	float fRec26[2];
	float fVec9[8192];
	int iConst67;
	float fConst69;
	int iConst70;
	float fConst71;
	float fRec24[2];
	float fVec10[2048];
	int iConst74;
	float fConst76;
	int iConst77;
	float fConst78;
	float fRec30[2];
	float fVec11[8192];
	int iConst81;
	float fConst83;
	int iConst84;
	float fConst85;
	float fRec28[2];
	float fVec12[1024];
	int iConst88;
	float fConst90;
	int iConst91;
	float fConst92;
	float fRec34[2];
	float fVec13[4096];
	int iConst95;
	float fConst97;
	int iConst98;
	float fConst99;
	float fRec32[2];
	float fVec14[2048];
	int iConst102;
	float fConst104;
	int iConst105;
	float fConst106;
	float fRec38[2];
	float fVec15[8192];
	int iConst109;
	float fConst111;
	int iConst112;
	float fConst113;
	float fRec36[2];
	float fRec0[2];
	float fRec1[2];
	float fRec2[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	FAUSTFLOAT fHslider2;
 public:
	Fr_room() {}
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
		float fConst8 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.013656788f * fConst0));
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
		float fConst23 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.015798662f * fConst0));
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
		float fConst37 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.02177883f * fConst0));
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
		float fConst51 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.01146f * fConst0));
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
		float fConst65 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.03002117f * fConst0));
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
		float fConst79 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.025193293f * fConst0));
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
		float fConst93 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.018824726f * fConst0));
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
		float fConst107 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.03473061f * fConst0));
		int iConst108 = int(std::min<float>(65537.0f, fConst107));
		iConst109 = std::min<int>(65537, std::max<int>(0, iConst108 + 1));
		float fConst110 = std::floor(fConst107);
		fConst111 = fConst107 - fConst110;
		iConst112 = std::min<int>(65537, std::max<int>(0, iConst108));
		fConst113 = fConst110 + (1.0f - fConst107);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.5e+03f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 512; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec10[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 4096; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec8[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 1024; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec14[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 4096; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec12[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 1024; l8 = l8 + 1) {
			fVec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec18[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 8192; l10 = l10 + 1) {
			fVec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec16[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 256; l12 = l12 + 1) {
			fVec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec22[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 4096; l14 = l14 + 1) {
			fVec7[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec20[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2048; l16 = l16 + 1) {
			fVec8[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec26[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 8192; l18 = l18 + 1) {
			fVec9[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec24[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2048; l20 = l20 + 1) {
			fVec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec30[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 8192; l22 = l22 + 1) {
			fVec11[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec28[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 1024; l24 = l24 + 1) {
			fVec12[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec34[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 4096; l26 = l26 + 1) {
			fVec13[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec32[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2048; l28 = l28 + 1) {
			fVec14[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec38[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 8192; l30 = l30 + 1) {
			fVec15[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec36[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec0[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec1[l33] = 0.0f;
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
	virtual Fr_room* clone() {
		return new Fr_room();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0019f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(3.5e+03f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(1e+04f), FAUSTFLOAT(9.1f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0012f));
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
		float fSlow4 = std::pow(0.001f, 0.013656788f / fSlow3);
		float fSlow5 = std::pow(0.001f, 0.015798662f / fSlow3);
		float fSlow6 = std::pow(0.001f, 0.02177883f / fSlow3);
		float fSlow7 = std::pow(0.001f, 0.01146f / fSlow3);
		float fSlow8 = std::pow(0.001f, 0.03002117f / fSlow3);
		float fSlow9 = std::pow(0.001f, 0.025193293f / fSlow3);
		float fSlow10 = std::pow(0.001f, 0.018824726f / fSlow3);
		float fSlow11 = std::pow(0.001f, 0.03473061f / fSlow3);
		float fSlow12 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = fTemp0 - 0.6f * fRec10[1];
			fVec0[IOTA0 & 511] = fTemp1;
			fRec10[0] = fConst7 * fVec0[(IOTA0 - iConst6) & 511] + fConst5 * fVec0[(IOTA0 - iConst3) & 511];
			float fRec11 = 0.6f * fTemp1;
			float fTemp2 = fRec10[1] + fRec11 + fRec1[1];
			fVec1[IOTA0 & 4095] = fTemp2;
			float fTemp3 = fConst14 * fVec1[(IOTA0 - iConst13) & 4095] + fConst12 * fVec1[(IOTA0 - iConst10) & 4095] - fRec8[1];
			fRec8[0] = fRec8[1] + fSlow2 * fTemp3;
			float fRec9 = fRec8[1] + fSlow1 * fTemp3;
			float fTemp4 = fSlow4 * fRec9;
			float fTemp5 = float(input0[i0]);
			float fTemp6 = fTemp5 - 0.6f * fRec14[1];
			fVec2[IOTA0 & 1023] = fTemp6;
			fRec14[0] = fConst22 * fVec2[(IOTA0 - iConst21) & 1023] + fConst20 * fVec2[(IOTA0 - iConst18) & 1023];
			float fRec15 = 0.6f * fTemp6;
			float fTemp7 = fRec14[1] + fRec15 + fRec2[1];
			fVec3[IOTA0 & 4095] = fTemp7;
			float fTemp8 = fConst29 * fVec3[(IOTA0 - iConst28) & 4095] + fConst27 * fVec3[(IOTA0 - iConst25) & 4095] - fRec12[1];
			fRec12[0] = fRec12[1] + fSlow2 * fTemp8;
			float fRec13 = fRec12[1] + fSlow1 * fTemp8;
			float fTemp9 = fSlow5 * fRec13;
			float fTemp10 = fTemp5 - 0.6f * fRec18[1];
			fVec4[IOTA0 & 1023] = fTemp10;
			fRec18[0] = fConst36 * fVec4[(IOTA0 - iConst35) & 1023] + fConst34 * fVec4[(IOTA0 - iConst32) & 1023];
			float fRec19 = 0.6f * fTemp10;
			float fTemp11 = fRec18[1] + fRec19 + fRec4[1];
			fVec5[IOTA0 & 8191] = fTemp11;
			float fTemp12 = fConst43 * fVec5[(IOTA0 - iConst42) & 8191] + fConst41 * fVec5[(IOTA0 - iConst39) & 8191] - fRec16[1];
			fRec16[0] = fRec16[1] + fSlow2 * fTemp12;
			float fRec17 = fRec16[1] + fSlow1 * fTemp12;
			float fTemp13 = fSlow6 * fRec17;
			float fTemp14 = fTemp5 - 0.6f * fRec22[1];
			fVec6[IOTA0 & 255] = fTemp14;
			fRec22[0] = fConst50 * fVec6[(IOTA0 - iConst49) & 255] + fConst48 * fVec6[(IOTA0 - iConst46) & 255];
			float fRec23 = 0.6f * fTemp14;
			float fTemp15 = fRec22[1] + fRec23 + fRec0[1];
			fVec7[IOTA0 & 4095] = fTemp15;
			float fTemp16 = fConst57 * fVec7[(IOTA0 - iConst56) & 4095] + fConst55 * fVec7[(IOTA0 - iConst53) & 4095] - fRec20[1];
			fRec20[0] = fRec20[1] + fSlow2 * fTemp16;
			float fRec21 = fRec20[1] + fSlow1 * fTemp16;
			float fTemp17 = fSlow7 * fRec21;
			float fTemp18 = fTemp17 + fTemp13;
			float fTemp19 = fTemp5 - 0.6f * fRec26[1];
			fVec8[IOTA0 & 2047] = fTemp19;
			fRec26[0] = fConst64 * fVec8[(IOTA0 - iConst63) & 2047] + fConst62 * fVec8[(IOTA0 - iConst60) & 2047];
			float fRec27 = 0.6f * fTemp19;
			float fTemp20 = fRec26[1] + fRec27 + fRec6[1];
			fVec9[IOTA0 & 8191] = fTemp20;
			float fTemp21 = fConst71 * fVec9[(IOTA0 - iConst70) & 8191] + fConst69 * fVec9[(IOTA0 - iConst67) & 8191] - fRec24[1];
			fRec24[0] = fRec24[1] + fSlow2 * fTemp21;
			float fRec25 = fRec24[1] + fSlow1 * fTemp21;
			float fTemp22 = fSlow8 * fRec25;
			float fTemp23 = fTemp22 + fTemp18 + fTemp9;
			float fTemp24 = fTemp0 - 0.6f * fRec30[1];
			fVec10[IOTA0 & 2047] = fTemp24;
			fRec30[0] = fConst78 * fVec10[(IOTA0 - iConst77) & 2047] + fConst76 * fVec10[(IOTA0 - iConst74) & 2047];
			float fRec31 = 0.6f * fTemp24;
			float fTemp25 = fRec30[1] + fRec31 + fRec5[1];
			fVec11[IOTA0 & 8191] = fTemp25;
			float fTemp26 = fConst85 * fVec11[(IOTA0 - iConst84) & 8191] + fConst83 * fVec11[(IOTA0 - iConst81) & 8191] - fRec28[1];
			fRec28[0] = fRec28[1] + fSlow2 * fTemp26;
			float fRec29 = fRec28[1] + fSlow1 * fTemp26;
			float fTemp27 = fSlow9 * fRec29;
			float fTemp28 = fTemp0 - 0.6f * fRec34[1];
			fVec12[IOTA0 & 1023] = fTemp28;
			fRec34[0] = fConst92 * fVec12[(IOTA0 - iConst91) & 1023] + fConst90 * fVec12[(IOTA0 - iConst88) & 1023];
			float fRec35 = 0.6f * fTemp28;
			float fTemp29 = fRec34[1] + fRec35 + fRec3[1];
			fVec13[IOTA0 & 4095] = fTemp29;
			float fTemp30 = fConst99 * fVec13[(IOTA0 - iConst98) & 4095] + fConst97 * fVec13[(IOTA0 - iConst95) & 4095] - fRec32[1];
			fRec32[0] = fRec32[1] + fSlow2 * fTemp30;
			float fRec33 = fRec32[1] + fSlow1 * fTemp30;
			float fTemp31 = fSlow10 * fRec33;
			float fTemp32 = fTemp0 - 0.6f * fRec38[1];
			fVec14[IOTA0 & 2047] = fTemp32;
			fRec38[0] = fConst106 * fVec14[(IOTA0 - iConst105) & 2047] + fConst104 * fVec14[(IOTA0 - iConst102) & 2047];
			float fRec39 = 0.6f * fTemp32;
			float fTemp33 = fRec38[1] + fRec39 + fRec7[1];
			fVec15[IOTA0 & 8191] = fTemp33;
			float fTemp34 = fConst113 * fVec15[(IOTA0 - iConst112) & 8191] + fConst111 * fVec15[(IOTA0 - iConst109) & 8191] - fRec36[1];
			fRec36[0] = fRec36[1] + fSlow2 * fTemp34;
			float fRec37 = fRec36[1] + fSlow1 * fTemp34;
			float fTemp35 = fSlow11 * fRec37;
			fRec0[0] = 0.35355338f * (fTemp35 + fTemp31 + fTemp27 + fTemp23 + fTemp4);
			fRec1[0] = 0.35355338f * (fTemp23 - (fTemp35 + fTemp4 + fTemp27 + fTemp31));
			float fTemp36 = fTemp9 + fTemp22;
			fRec2[0] = 0.35355338f * (fTemp27 + fTemp18 + fTemp4 - (fTemp35 + fTemp36 + fTemp31));
			fRec3[0] = 0.35355338f * (fTemp35 + fTemp18 + fTemp31 - (fTemp27 + fTemp36 + fTemp4));
			float fTemp37 = fTemp13 + fTemp22;
			float fTemp38 = fTemp17 + fTemp9;
			fRec4[0] = 0.35355338f * (fTemp31 + fTemp4 + fTemp38 - (fTemp35 + fTemp27 + fTemp37));
			fRec5[0] = 0.35355338f * (fTemp35 + fTemp27 + fTemp38 - (fTemp31 + fTemp4 + fTemp37));
			float fTemp39 = fTemp13 + fTemp9;
			float fTemp40 = fTemp17 + fTemp22;
			fRec6[0] = 0.35355338f * (fTemp35 + fTemp4 + fTemp40 - (fTemp31 + fTemp27 + fTemp39));
			fRec7[0] = 0.35355338f * (fTemp31 + fTemp27 + fTemp40 - (fTemp35 + fTemp4 + fTemp39));
			output0[i0] = FAUSTFLOAT(fTemp5 + fSlow12 * (fRec0[0] + fRec2[0] + fRec4[0] + fRec6[0]));
			output1[i0] = FAUSTFLOAT(fTemp0 + fSlow12 * (fRec1[0] + fRec3[0] + fRec5[0] + fRec7[0]));
			IOTA0 = IOTA0 + 1;
			fRec10[1] = fRec10[0];
			fRec8[1] = fRec8[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
			fRec18[1] = fRec18[0];
			fRec16[1] = fRec16[0];
			fRec22[1] = fRec22[0];
			fRec20[1] = fRec20[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec30[1] = fRec30[0];
			fRec28[1] = fRec28[0];
			fRec34[1] = fRec34[0];
			fRec32[1] = fRec32[0];
			fRec38[1] = fRec38[0];
			fRec36[1] = fRec36[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
		}
	}
};
dsp* makeFr_room()    { return new Fr_room(); }

class Fr_hall : public dsp {
 private:
	int IOTA0;
	float fVec0[512];
	int fSampleRate;
	int iConst3;
	float fConst5;
	int iConst6;
	float fConst7;
	float fRec18[2];
	float fVec1[8192];
	int iConst10;
	float fConst12;
	int iConst13;
	float fConst14;
	FAUSTFLOAT fHslider0;
	float fConst15;
	float fRec16[2];
	FAUSTFLOAT fHslider1;
	float fVec2[1024];
	int iConst18;
	float fConst20;
	int iConst21;
	float fConst22;
	float fRec22[2];
	float fVec3[16384];
	int iConst25;
	float fConst27;
	int iConst28;
	float fConst29;
	float fRec20[2];
	float fVec4[1024];
	int iConst32;
	float fConst34;
	int iConst35;
	float fConst36;
	float fRec26[2];
	float fVec5[16384];
	int iConst39;
	float fConst41;
	int iConst42;
	float fConst43;
	float fRec24[2];
	float fVec6[2048];
	int iConst46;
	float fConst48;
	int iConst49;
	float fConst50;
	float fRec30[2];
	float fVec7[32768];
	int iConst53;
	float fConst55;
	int iConst56;
	float fConst57;
	float fRec28[2];
	float fVec8[256];
	int iConst60;
	float fConst62;
	int iConst63;
	float fConst64;
	float fRec34[2];
	float fVec9[8192];
	int iConst67;
	float fConst69;
	int iConst70;
	float fConst71;
	float fRec32[2];
	float fVec10[4096];
	int iConst74;
	float fConst76;
	int iConst77;
	float fConst78;
	float fRec38[2];
	float fVec11[65536];
	int iConst81;
	float fConst83;
	int iConst84;
	float fConst85;
	float fRec36[2];
	float fVec12[4096];
	int iConst88;
	float fConst90;
	int iConst91;
	float fConst92;
	float fRec42[2];
	float fVec13[32768];
	int iConst95;
	float fConst97;
	int iConst98;
	float fConst99;
	float fRec40[2];
	float fVec14[2048];
	int iConst102;
	float fConst104;
	int iConst105;
	float fConst106;
	float fRec46[2];
	float fVec15[16384];
	int iConst109;
	float fConst111;
	int iConst112;
	float fConst113;
	float fRec44[2];
	float fVec16[4096];
	int iConst116;
	float fConst118;
	int iConst119;
	float fConst120;
	float fRec50[2];
	float fVec17[65536];
	int iConst123;
	float fConst125;
	int iConst126;
	float fConst127;
	float fRec48[2];
	float fVec18[4096];
	int iConst130;
	float fConst132;
	int iConst133;
	float fConst134;
	float fRec54[2];
	float fVec19[32768];
	int iConst137;
	float fConst139;
	int iConst140;
	float fConst141;
	float fRec52[2];
	float fVec20[2048];
	int iConst144;
	float fConst146;
	int iConst147;
	float fConst148;
	float fRec58[2];
	float fVec21[16384];
	int iConst151;
	float fConst153;
	int iConst154;
	float fConst155;
	float fRec56[2];
	float fVec22[4096];
	int iConst158;
	float fConst160;
	int iConst161;
	float fConst162;
	float fRec62[2];
	float fVec23[65536];
	int iConst165;
	float fConst167;
	int iConst168;
	float fConst169;
	float fRec60[2];
	float fVec24[1024];
	int iConst172;
	float fConst174;
	int iConst175;
	float fConst176;
	float fRec66[2];
	float fVec25[16384];
	int iConst179;
	float fConst181;
	int iConst182;
	float fConst183;
	float fRec64[2];
	float fVec26[4096];
	int iConst186;
	float fConst188;
	int iConst189;
	float fConst190;
	float fRec70[2];
	float fVec27[65536];
	int iConst193;
	float fConst195;
	int iConst196;
	float fConst197;
	float fRec68[2];
	float fVec28[2048];
	int iConst200;
	float fConst202;
	int iConst203;
	float fConst204;
	float fRec74[2];
	float fVec29[32768];
	int iConst207;
	float fConst209;
	int iConst210;
	float fConst211;
	float fRec72[2];
	float fVec30[4096];
	int iConst214;
	float fConst216;
	int iConst217;
	float fConst218;
	float fRec78[2];
	float fVec31[65536];
	int iConst221;
	float fConst223;
	int iConst224;
	float fConst225;
	float fRec76[2];
	float fRec0[2];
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
	FAUSTFLOAT fHslider2;
 public:
	Fr_hall() {}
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
		float fConst8 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.038694233f * fConst0));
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
		float fConst23 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.044762876f * fConst0));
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
		float fConst37 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.061706685f * fConst0));
		int iConst38 = int(std::min<float>(65537.0f, fConst37));
		iConst39 = std::min<int>(65537, std::max<int>(0, iConst38 + 1));
		float fConst40 = std::floor(fConst37);
		fConst41 = fConst37 - fConst40;
		iConst42 = std::min<int>(65537, std::max<int>(0, iConst38));
		fConst43 = fConst40 + (1.0f - fConst37);
		float fConst44 = std::max<float>(0.0f, 0.009604166f * fConst0 + -1.0f);
		int iConst45 = int(std::min<float>(4097.0f, fConst44));
		iConst46 = std::min<int>(4097, std::max<int>(0, iConst45 + 1));
		float fConst47 = std::floor(fConst44);
		fConst48 = fConst44 - fConst47;
		iConst49 = std::min<int>(4097, std::max<int>(0, iConst45));
		fConst50 = fConst47 + (1.0f - fConst44);
		float fConst51 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.117245845f * fConst0));
		int iConst52 = int(std::min<float>(65537.0f, fConst51));
		iConst53 = std::min<int>(65537, std::max<int>(0, iConst52 + 1));
		float fConst54 = std::floor(fConst51);
		fConst55 = fConst51 - fConst54;
		iConst56 = std::min<int>(65537, std::max<int>(0, iConst52));
		fConst57 = fConst54 + (1.0f - fConst51);
		float fConst58 = std::max<float>(0.0f, 0.00077083334f * fConst0 + -1.0f);
		int iConst59 = int(std::min<float>(4097.0f, fConst58));
		iConst60 = std::min<int>(4097, std::max<int>(0, iConst59 + 1));
		float fConst61 = std::floor(fConst58);
		fConst62 = fConst58 - fConst61;
		iConst63 = std::min<int>(4097, std::max<int>(0, iConst59));
		fConst64 = fConst61 + (1.0f - fConst58);
		float fConst65 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.03247f * fConst0));
		int iConst66 = int(std::min<float>(65537.0f, fConst65));
		iConst67 = std::min<int>(65537, std::max<int>(0, iConst66 + 1));
		float fConst68 = std::floor(fConst65);
		fConst69 = fConst65 - fConst68;
		iConst70 = std::min<int>(65537, std::max<int>(0, iConst66));
		fConst71 = fConst68 + (1.0f - fConst65);
		float fConst72 = std::max<float>(0.0f, 0.014020833f * fConst0 + -1.0f);
		int iConst73 = int(std::min<float>(4097.0f, fConst72));
		iConst74 = std::min<int>(4097, std::max<int>(0, iConst73 + 1));
		float fConst75 = std::floor(fConst72);
		fConst76 = fConst72 - fConst75;
		iConst77 = std::min<int>(4097, std::max<int>(0, iConst73));
		fConst78 = fConst75 + (1.0f - fConst72);
		float fConst79 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.2163212f * fConst0));
		int iConst80 = int(std::min<float>(65537.0f, fConst79));
		iConst81 = std::min<int>(65537, std::max<int>(0, iConst80 + 1));
		float fConst82 = std::floor(fConst79);
		fConst83 = fConst79 - fConst82;
		iConst84 = std::min<int>(65537, std::max<int>(0, iConst80));
		fConst85 = fConst82 + (1.0f - fConst79);
		float fConst86 = std::max<float>(0.0f, 0.0118125f * fConst0 + -1.0f);
		int iConst87 = int(std::min<float>(4097.0f, fConst86));
		iConst88 = std::min<int>(4097, std::max<int>(0, iConst87 + 1));
		float fConst89 = std::floor(fConst86);
		fConst90 = fConst86 - fConst89;
		iConst91 = std::min<int>(4097, std::max<int>(0, iConst87));
		fConst92 = fConst89 + (1.0f - fConst86);
		float fConst93 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.15692054f * fConst0));
		int iConst94 = int(std::min<float>(65537.0f, fConst93));
		iConst95 = std::min<int>(65537, std::max<int>(0, iConst94 + 1));
		float fConst96 = std::floor(fConst93);
		fConst97 = fConst93 - fConst96;
		iConst98 = std::min<int>(65537, std::max<int>(0, iConst94));
		fConst99 = fConst96 + (1.0f - fConst93);
		float fConst100 = std::max<float>(0.0f, 0.0073958333f * fConst0 + -1.0f);
		int iConst101 = int(std::min<float>(4097.0f, fConst100));
		iConst102 = std::min<int>(4097, std::max<int>(0, iConst101 + 1));
		float fConst103 = std::floor(fConst100);
		fConst104 = fConst100 - fConst103;
		iConst105 = std::min<int>(4097, std::max<int>(0, iConst101));
		fConst106 = fConst103 + (1.0f - fConst100);
		float fConst107 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.08505998f * fConst0));
		int iConst108 = int(std::min<float>(65537.0f, fConst107));
		iConst109 = std::min<int>(65537, std::max<int>(0, iConst108 + 1));
		float fConst110 = std::floor(fConst107);
		fConst111 = fConst107 - fConst110;
		iConst112 = std::min<int>(65537, std::max<int>(0, iConst108));
		fConst113 = fConst110 + (1.0f - fConst107);
		float fConst114 = std::max<float>(0.0f, 0.016229168f * fConst0 + -1.0f);
		int iConst115 = int(std::min<float>(4097.0f, fConst114));
		iConst116 = std::min<int>(4097, std::max<int>(0, iConst115 + 1));
		float fConst117 = std::floor(fConst114);
		fConst118 = fConst114 - fConst117;
		iConst119 = std::min<int>(4097, std::max<int>(0, iConst115));
		fConst120 = fConst117 + (1.0f - fConst114);
		float fConst121 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.2981928f * fConst0));
		int iConst122 = int(std::min<float>(65537.0f, fConst121));
		iConst123 = std::min<int>(65537, std::max<int>(0, iConst122 + 1));
		float fConst124 = std::floor(fConst121);
		fConst125 = fConst121 - fConst124;
		iConst126 = std::min<int>(65537, std::max<int>(0, iConst122));
		fConst127 = fConst124 + (1.0f - fConst121);
		float fConst128 = std::max<float>(0.0f, 0.010708333f * fConst0 + -1.0f);
		int iConst129 = int(std::min<float>(4097.0f, fConst128));
		iConst130 = std::min<int>(4097, std::max<int>(0, iConst129 + 1));
		float fConst131 = std::floor(fConst128);
		fConst132 = fConst128 - fConst131;
		iConst133 = std::min<int>(4097, std::max<int>(0, iConst129));
		fConst134 = fConst131 + (1.0f - fConst128);
		float fConst135 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.13564888f * fConst0));
		int iConst136 = int(std::min<float>(65537.0f, fConst135));
		iConst137 = std::min<int>(65537, std::max<int>(0, iConst136 + 1));
		float fConst138 = std::floor(fConst135);
		fConst139 = fConst135 - fConst138;
		iConst140 = std::min<int>(65537, std::max<int>(0, iConst136));
		fConst141 = fConst138 + (1.0f - fConst135);
		float fConst142 = std::max<float>(0.0f, 0.0062916665f * fConst0 + -1.0f);
		int iConst143 = int(std::min<float>(4097.0f, fConst142));
		iConst144 = std::min<int>(4097, std::max<int>(0, iConst143 + 1));
		float fConst145 = std::floor(fConst142);
		fConst146 = fConst142 - fConst145;
		iConst147 = std::min<int>(4097, std::max<int>(0, iConst143));
		fConst148 = fConst145 + (1.0f - fConst142);
		float fConst149 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.071380995f * fConst0));
		int iConst150 = int(std::min<float>(65537.0f, fConst149));
		iConst151 = std::min<int>(65537, std::max<int>(0, iConst150 + 1));
		float fConst152 = std::floor(fConst149);
		fConst153 = fConst149 - fConst152;
		iConst154 = std::min<int>(65537, std::max<int>(0, iConst150));
		fConst155 = fConst152 + (1.0f - fConst149);
		float fConst156 = std::max<float>(0.0f, 0.015125f * fConst0 + -1.0f);
		int iConst157 = int(std::min<float>(4097.0f, fConst156));
		iConst158 = std::min<int>(4097, std::max<int>(0, iConst157 + 1));
		float fConst159 = std::floor(fConst156);
		fConst160 = fConst156 - fConst159;
		iConst161 = std::min<int>(4097, std::max<int>(0, iConst157));
		fConst162 = fConst159 + (1.0f - fConst156);
		float fConst163 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.2502311f * fConst0));
		int iConst164 = int(std::min<float>(65537.0f, fConst163));
		iConst165 = std::min<int>(65537, std::max<int>(0, iConst164 + 1));
		float fConst166 = std::floor(fConst163);
		fConst167 = fConst163 - fConst166;
		iConst168 = std::min<int>(65537, std::max<int>(0, iConst164));
		fConst169 = fConst166 + (1.0f - fConst163);
		float fConst170 = std::max<float>(0.0f, 0.0040833335f * fConst0 + -1.0f);
		int iConst171 = int(std::min<float>(4097.0f, fConst170));
		iConst172 = std::min<int>(4097, std::max<int>(0, iConst171 + 1));
		float fConst173 = std::floor(fConst170);
		fConst174 = fConst170 - fConst173;
		iConst175 = std::min<int>(4097, std::max<int>(0, iConst171));
		fConst176 = fConst173 + (1.0f - fConst170);
		float fConst177 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.053336725f * fConst0));
		int iConst178 = int(std::min<float>(65537.0f, fConst177));
		iConst179 = std::min<int>(65537, std::max<int>(0, iConst178 + 1));
		float fConst180 = std::floor(fConst177);
		fConst181 = fConst177 - fConst180;
		iConst182 = std::min<int>(65537, std::max<int>(0, iConst178));
		fConst183 = fConst180 + (1.0f - fConst177);
		float fConst184 = std::max<float>(0.0f, 0.012916666f * fConst0 + -1.0f);
		int iConst185 = int(std::min<float>(4097.0f, fConst184));
		iConst186 = std::min<int>(4097, std::max<int>(0, iConst185 + 1));
		float fConst187 = std::floor(fConst184);
		fConst188 = fConst184 - fConst187;
		iConst189 = std::min<int>(4097, std::max<int>(0, iConst185));
		fConst190 = fConst187 + (1.0f - fConst184);
		float fConst191 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.18698263f * fConst0));
		int iConst192 = int(std::min<float>(65537.0f, fConst191));
		iConst193 = std::min<int>(65537, std::max<int>(0, iConst192 + 1));
		float fConst194 = std::floor(fConst191);
		fConst195 = fConst191 - fConst194;
		iConst196 = std::min<int>(65537, std::max<int>(0, iConst192));
		fConst197 = fConst194 + (1.0f - fConst191);
		float fConst198 = std::max<float>(0.0f, 0.0085f * fConst0 + -1.0f);
		int iConst199 = int(std::min<float>(4097.0f, fConst198));
		iConst200 = std::min<int>(4097, std::max<int>(0, iConst199 + 1));
		float fConst201 = std::floor(fConst198);
		fConst202 = fConst198 - fConst201;
		iConst203 = std::min<int>(4097, std::max<int>(0, iConst199));
		fConst204 = fConst201 + (1.0f - fConst198);
		float fConst205 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.098403394f * fConst0));
		int iConst206 = int(std::min<float>(65537.0f, fConst205));
		iConst207 = std::min<int>(65537, std::max<int>(0, iConst206 + 1));
		float fConst208 = std::floor(fConst205);
		fConst209 = fConst205 - fConst208;
		iConst210 = std::min<int>(65537, std::max<int>(0, iConst206));
		fConst211 = fConst208 + (1.0f - fConst205);
		float fConst212 = std::max<float>(0.0f, 0.017333332f * fConst0 + -1.0f);
		int iConst213 = int(std::min<float>(4097.0f, fConst212));
		iConst214 = std::min<int>(4097, std::max<int>(0, iConst213 + 1));
		float fConst215 = std::floor(fConst212);
		fConst216 = fConst212 - fConst215;
		iConst217 = std::min<int>(4097, std::max<int>(0, iConst213));
		fConst218 = fConst215 + (1.0f - fConst212);
		float fConst219 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.34496406f * fConst0));
		int iConst220 = int(std::min<float>(65537.0f, fConst219));
		iConst221 = std::min<int>(65537, std::max<int>(0, iConst220 + 1));
		float fConst222 = std::floor(fConst219);
		fConst223 = fConst219 - fConst222;
		iConst224 = std::min<int>(65537, std::max<int>(0, iConst220));
		fConst225 = fConst222 + (1.0f - fConst219);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4.2e+03f);
		fHslider1 = FAUSTFLOAT(3.0f);
		fHslider2 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 512; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec18[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 8192; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec16[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 1024; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec22[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 16384; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec20[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 1024; l8 = l8 + 1) {
			fVec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec26[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 16384; l10 = l10 + 1) {
			fVec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec24[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2048; l12 = l12 + 1) {
			fVec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec30[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 32768; l14 = l14 + 1) {
			fVec7[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec28[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 256; l16 = l16 + 1) {
			fVec8[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec34[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 8192; l18 = l18 + 1) {
			fVec9[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec32[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 4096; l20 = l20 + 1) {
			fVec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec38[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 65536; l22 = l22 + 1) {
			fVec11[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec36[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 4096; l24 = l24 + 1) {
			fVec12[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec42[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 32768; l26 = l26 + 1) {
			fVec13[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec40[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2048; l28 = l28 + 1) {
			fVec14[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec46[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 16384; l30 = l30 + 1) {
			fVec15[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec44[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 4096; l32 = l32 + 1) {
			fVec16[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec50[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 65536; l34 = l34 + 1) {
			fVec17[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec48[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 4096; l36 = l36 + 1) {
			fVec18[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec54[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 32768; l38 = l38 + 1) {
			fVec19[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec52[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2048; l40 = l40 + 1) {
			fVec20[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec58[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 16384; l42 = l42 + 1) {
			fVec21[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec56[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 4096; l44 = l44 + 1) {
			fVec22[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec62[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 65536; l46 = l46 + 1) {
			fVec23[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec60[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 1024; l48 = l48 + 1) {
			fVec24[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec66[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 16384; l50 = l50 + 1) {
			fVec25[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec64[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 4096; l52 = l52 + 1) {
			fVec26[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec70[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 65536; l54 = l54 + 1) {
			fVec27[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec68[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2048; l56 = l56 + 1) {
			fVec28[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec74[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 32768; l58 = l58 + 1) {
			fVec29[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec72[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 4096; l60 = l60 + 1) {
			fVec30[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec78[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 65536; l62 = l62 + 1) {
			fVec31[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec76[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec0[l64] = 0.0f;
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
	virtual Fr_hall* clone() {
		return new Fr_hall();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0115f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(4.2e+03f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.1f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0012f));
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
		float fSlow4 = std::pow(0.001f, 0.038694233f / fSlow3);
		float fSlow5 = std::pow(0.001f, 0.044762876f / fSlow3);
		float fSlow6 = std::pow(0.001f, 0.061706685f / fSlow3);
		float fSlow7 = std::pow(0.001f, 0.117245845f / fSlow3);
		float fSlow8 = std::pow(0.001f, 0.03247f / fSlow3);
		float fSlow9 = std::pow(0.001f, 0.2163212f / fSlow3);
		float fSlow10 = std::pow(0.001f, 0.15692054f / fSlow3);
		float fSlow11 = std::pow(0.001f, 0.08505998f / fSlow3);
		float fSlow12 = std::pow(0.001f, 0.2981928f / fSlow3);
		float fSlow13 = std::pow(0.001f, 0.13564888f / fSlow3);
		float fSlow14 = std::pow(0.001f, 0.071380995f / fSlow3);
		float fSlow15 = std::pow(0.001f, 0.2502311f / fSlow3);
		float fSlow16 = std::pow(0.001f, 0.053336725f / fSlow3);
		float fSlow17 = std::pow(0.001f, 0.18698263f / fSlow3);
		float fSlow18 = std::pow(0.001f, 0.098403394f / fSlow3);
		float fSlow19 = std::pow(0.001f, 0.34496406f / fSlow3);
		float fSlow20 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = fTemp0 - 0.6f * fRec18[1];
			fVec0[IOTA0 & 511] = fTemp1;
			fRec18[0] = fConst7 * fVec0[(IOTA0 - iConst6) & 511] + fConst5 * fVec0[(IOTA0 - iConst3) & 511];
			float fRec19 = 0.6f * fTemp1;
			float fTemp2 = fRec18[1] + fRec19 + fRec1[1];
			fVec1[IOTA0 & 8191] = fTemp2;
			float fTemp3 = fConst14 * fVec1[(IOTA0 - iConst13) & 8191] + fConst12 * fVec1[(IOTA0 - iConst10) & 8191] - fRec16[1];
			fRec16[0] = fRec16[1] + fSlow2 * fTemp3;
			float fRec17 = fRec16[1] + fSlow1 * fTemp3;
			float fTemp4 = fSlow4 * fRec17;
			float fTemp5 = float(input0[i0]);
			float fTemp6 = fTemp5 - 0.6f * fRec22[1];
			fVec2[IOTA0 & 1023] = fTemp6;
			fRec22[0] = fConst22 * fVec2[(IOTA0 - iConst21) & 1023] + fConst20 * fVec2[(IOTA0 - iConst18) & 1023];
			float fRec23 = 0.6f * fTemp6;
			float fTemp7 = fRec22[1] + fRec23 + fRec2[1];
			fVec3[IOTA0 & 16383] = fTemp7;
			float fTemp8 = fConst29 * fVec3[(IOTA0 - iConst28) & 16383] + fConst27 * fVec3[(IOTA0 - iConst25) & 16383] - fRec20[1];
			fRec20[0] = fRec20[1] + fSlow2 * fTemp8;
			float fRec21 = fRec20[1] + fSlow1 * fTemp8;
			float fTemp9 = fSlow5 * fRec21;
			float fTemp10 = fTemp5 - 0.6f * fRec26[1];
			fVec4[IOTA0 & 1023] = fTemp10;
			fRec26[0] = fConst36 * fVec4[(IOTA0 - iConst35) & 1023] + fConst34 * fVec4[(IOTA0 - iConst32) & 1023];
			float fRec27 = 0.6f * fTemp10;
			float fTemp11 = fRec26[1] + fRec27 + fRec4[1];
			fVec5[IOTA0 & 16383] = fTemp11;
			float fTemp12 = fConst43 * fVec5[(IOTA0 - iConst42) & 16383] + fConst41 * fVec5[(IOTA0 - iConst39) & 16383] - fRec24[1];
			fRec24[0] = fRec24[1] + fSlow2 * fTemp12;
			float fRec25 = fRec24[1] + fSlow1 * fTemp12;
			float fTemp13 = fSlow6 * fRec25;
			float fTemp14 = fTemp5 - 0.6f * fRec30[1];
			fVec6[IOTA0 & 2047] = fTemp14;
			fRec30[0] = fConst50 * fVec6[(IOTA0 - iConst49) & 2047] + fConst48 * fVec6[(IOTA0 - iConst46) & 2047];
			float fRec31 = 0.6f * fTemp14;
			float fTemp15 = fRec30[1] + fRec31 + fRec8[1];
			fVec7[IOTA0 & 32767] = fTemp15;
			float fTemp16 = fConst57 * fVec7[(IOTA0 - iConst56) & 32767] + fConst55 * fVec7[(IOTA0 - iConst53) & 32767] - fRec28[1];
			fRec28[0] = fRec28[1] + fSlow2 * fTemp16;
			float fRec29 = fRec28[1] + fSlow1 * fTemp16;
			float fTemp17 = fSlow7 * fRec29;
			float fTemp18 = fTemp5 - 0.6f * fRec34[1];
			fVec8[IOTA0 & 255] = fTemp18;
			fRec34[0] = fConst64 * fVec8[(IOTA0 - iConst63) & 255] + fConst62 * fVec8[(IOTA0 - iConst60) & 255];
			float fRec35 = 0.6f * fTemp18;
			float fTemp19 = fRec34[1] + fRec35 + fRec0[1];
			fVec9[IOTA0 & 8191] = fTemp19;
			float fTemp20 = fConst71 * fVec9[(IOTA0 - iConst70) & 8191] + fConst69 * fVec9[(IOTA0 - iConst67) & 8191] - fRec32[1];
			fRec32[0] = fRec32[1] + fSlow2 * fTemp20;
			float fRec33 = fRec32[1] + fSlow1 * fTemp20;
			float fTemp21 = fSlow8 * fRec33;
			float fTemp22 = fTemp21 + fTemp17;
			float fTemp23 = fTemp5 - 0.6f * fRec38[1];
			fVec10[IOTA0 & 4095] = fTemp23;
			fRec38[0] = fConst78 * fVec10[(IOTA0 - iConst77) & 4095] + fConst76 * fVec10[(IOTA0 - iConst74) & 4095];
			float fRec39 = 0.6f * fTemp23;
			float fTemp24 = fRec38[1] + fRec39 + fRec12[1];
			fVec11[IOTA0 & 65535] = fTemp24;
			float fTemp25 = fConst85 * fVec11[(IOTA0 - iConst84) & 65535] + fConst83 * fVec11[(IOTA0 - iConst81) & 65535] - fRec36[1];
			fRec36[0] = fRec36[1] + fSlow2 * fTemp25;
			float fRec37 = fRec36[1] + fSlow1 * fTemp25;
			float fTemp26 = fSlow9 * fRec37;
			float fTemp27 = fTemp26 + fTemp22 + fTemp13;
			float fTemp28 = fTemp5 - 0.6f * fRec42[1];
			fVec12[IOTA0 & 4095] = fTemp28;
			fRec42[0] = fConst92 * fVec12[(IOTA0 - iConst91) & 4095] + fConst90 * fVec12[(IOTA0 - iConst88) & 4095];
			float fRec43 = 0.6f * fTemp28;
			float fTemp29 = fRec42[1] + fRec43 + fRec10[1];
			fVec13[IOTA0 & 32767] = fTemp29;
			float fTemp30 = fConst99 * fVec13[(IOTA0 - iConst98) & 32767] + fConst97 * fVec13[(IOTA0 - iConst95) & 32767] - fRec40[1];
			fRec40[0] = fRec40[1] + fSlow2 * fTemp30;
			float fRec41 = fRec40[1] + fSlow1 * fTemp30;
			float fTemp31 = fSlow10 * fRec41;
			float fTemp32 = fTemp5 - 0.6f * fRec46[1];
			fVec14[IOTA0 & 2047] = fTemp32;
			fRec46[0] = fConst106 * fVec14[(IOTA0 - iConst105) & 2047] + fConst104 * fVec14[(IOTA0 - iConst102) & 2047];
			float fRec47 = 0.6f * fTemp32;
			float fTemp33 = fRec46[1] + fRec47 + fRec6[1];
			fVec15[IOTA0 & 16383] = fTemp33;
			float fTemp34 = fConst113 * fVec15[(IOTA0 - iConst112) & 16383] + fConst111 * fVec15[(IOTA0 - iConst109) & 16383] - fRec44[1];
			fRec44[0] = fRec44[1] + fSlow2 * fTemp34;
			float fRec45 = fRec44[1] + fSlow1 * fTemp34;
			float fTemp35 = fSlow11 * fRec45;
			float fTemp36 = fTemp5 - 0.6f * fRec50[1];
			fVec16[IOTA0 & 4095] = fTemp36;
			fRec50[0] = fConst120 * fVec16[(IOTA0 - iConst119) & 4095] + fConst118 * fVec16[(IOTA0 - iConst116) & 4095];
			float fRec51 = 0.6f * fTemp36;
			float fTemp37 = fRec50[1] + fRec51 + fRec14[1];
			fVec17[IOTA0 & 65535] = fTemp37;
			float fTemp38 = fConst127 * fVec17[(IOTA0 - iConst126) & 65535] + fConst125 * fVec17[(IOTA0 - iConst123) & 65535] - fRec48[1];
			fRec48[0] = fRec48[1] + fSlow2 * fTemp38;
			float fRec49 = fRec48[1] + fSlow1 * fTemp38;
			float fTemp39 = fSlow12 * fRec49;
			float fTemp40 = fTemp39 + fTemp35 + fTemp31 + fTemp27 + fTemp9;
			float fTemp41 = fTemp0 - 0.6f * fRec54[1];
			fVec18[IOTA0 & 4095] = fTemp41;
			fRec54[0] = fConst134 * fVec18[(IOTA0 - iConst133) & 4095] + fConst132 * fVec18[(IOTA0 - iConst130) & 4095];
			float fRec55 = 0.6f * fTemp41;
			float fTemp42 = fRec54[1] + fRec55 + fRec9[1];
			fVec19[IOTA0 & 32767] = fTemp42;
			float fTemp43 = fConst141 * fVec19[(IOTA0 - iConst140) & 32767] + fConst139 * fVec19[(IOTA0 - iConst137) & 32767] - fRec52[1];
			fRec52[0] = fRec52[1] + fSlow2 * fTemp43;
			float fRec53 = fRec52[1] + fSlow1 * fTemp43;
			float fTemp44 = fSlow13 * fRec53;
			float fTemp45 = fTemp0 - 0.6f * fRec58[1];
			fVec20[IOTA0 & 2047] = fTemp45;
			fRec58[0] = fConst148 * fVec20[(IOTA0 - iConst147) & 2047] + fConst146 * fVec20[(IOTA0 - iConst144) & 2047];
			float fRec59 = 0.6f * fTemp45;
			float fTemp46 = fRec58[1] + fRec59 + fRec5[1];
			fVec21[IOTA0 & 16383] = fTemp46;
			float fTemp47 = fConst155 * fVec21[(IOTA0 - iConst154) & 16383] + fConst153 * fVec21[(IOTA0 - iConst151) & 16383] - fRec56[1];
			fRec56[0] = fRec56[1] + fSlow2 * fTemp47;
			float fRec57 = fRec56[1] + fSlow1 * fTemp47;
			float fTemp48 = fSlow14 * fRec57;
			float fTemp49 = fTemp0 - 0.6f * fRec62[1];
			fVec22[IOTA0 & 4095] = fTemp49;
			fRec62[0] = fConst162 * fVec22[(IOTA0 - iConst161) & 4095] + fConst160 * fVec22[(IOTA0 - iConst158) & 4095];
			float fRec63 = 0.6f * fTemp49;
			float fTemp50 = fRec62[1] + fRec63 + fRec13[1];
			fVec23[IOTA0 & 65535] = fTemp50;
			float fTemp51 = fConst169 * fVec23[(IOTA0 - iConst168) & 65535] + fConst167 * fVec23[(IOTA0 - iConst165) & 65535] - fRec60[1];
			fRec60[0] = fRec60[1] + fSlow2 * fTemp51;
			float fRec61 = fRec60[1] + fSlow1 * fTemp51;
			float fTemp52 = fSlow15 * fRec61;
			float fTemp53 = fTemp0 - 0.6f * fRec66[1];
			fVec24[IOTA0 & 1023] = fTemp53;
			fRec66[0] = fConst176 * fVec24[(IOTA0 - iConst175) & 1023] + fConst174 * fVec24[(IOTA0 - iConst172) & 1023];
			float fRec67 = 0.6f * fTemp53;
			float fTemp54 = fRec66[1] + fRec67 + fRec3[1];
			fVec25[IOTA0 & 16383] = fTemp54;
			float fTemp55 = fConst183 * fVec25[(IOTA0 - iConst182) & 16383] + fConst181 * fVec25[(IOTA0 - iConst179) & 16383] - fRec64[1];
			fRec64[0] = fRec64[1] + fSlow2 * fTemp55;
			float fRec65 = fRec64[1] + fSlow1 * fTemp55;
			float fTemp56 = fSlow16 * fRec65;
			float fTemp57 = fTemp0 - 0.6f * fRec70[1];
			fVec26[IOTA0 & 4095] = fTemp57;
			fRec70[0] = fConst190 * fVec26[(IOTA0 - iConst189) & 4095] + fConst188 * fVec26[(IOTA0 - iConst186) & 4095];
			float fRec71 = 0.6f * fTemp57;
			float fTemp58 = fRec70[1] + fRec71 + fRec11[1];
			fVec27[IOTA0 & 65535] = fTemp58;
			float fTemp59 = fConst197 * fVec27[(IOTA0 - iConst196) & 65535] + fConst195 * fVec27[(IOTA0 - iConst193) & 65535] - fRec68[1];
			fRec68[0] = fRec68[1] + fSlow2 * fTemp59;
			float fRec69 = fRec68[1] + fSlow1 * fTemp59;
			float fTemp60 = fSlow17 * fRec69;
			float fTemp61 = fTemp0 - 0.6f * fRec74[1];
			fVec28[IOTA0 & 2047] = fTemp61;
			fRec74[0] = fConst204 * fVec28[(IOTA0 - iConst203) & 2047] + fConst202 * fVec28[(IOTA0 - iConst200) & 2047];
			float fRec75 = 0.6f * fTemp61;
			float fTemp62 = fRec74[1] + fRec75 + fRec7[1];
			fVec29[IOTA0 & 32767] = fTemp62;
			float fTemp63 = fConst211 * fVec29[(IOTA0 - iConst210) & 32767] + fConst209 * fVec29[(IOTA0 - iConst207) & 32767] - fRec72[1];
			fRec72[0] = fRec72[1] + fSlow2 * fTemp63;
			float fRec73 = fRec72[1] + fSlow1 * fTemp63;
			float fTemp64 = fSlow18 * fRec73;
			float fTemp65 = fTemp0 - 0.6f * fRec78[1];
			fVec30[IOTA0 & 4095] = fTemp65;
			fRec78[0] = fConst218 * fVec30[(IOTA0 - iConst217) & 4095] + fConst216 * fVec30[(IOTA0 - iConst214) & 4095];
			float fRec79 = 0.6f * fTemp65;
			float fTemp66 = fRec78[1] + fRec79 + fRec15[1];
			fVec31[IOTA0 & 65535] = fTemp66;
			float fTemp67 = fConst225 * fVec31[(IOTA0 - iConst224) & 65535] + fConst223 * fVec31[(IOTA0 - iConst221) & 65535] - fRec76[1];
			fRec76[0] = fRec76[1] + fSlow2 * fTemp67;
			float fRec77 = fRec76[1] + fSlow1 * fTemp67;
			float fTemp68 = fSlow19 * fRec77;
			fRec0[0] = 0.25f * (fTemp68 + fTemp64 + fTemp60 + fTemp56 + fTemp52 + fTemp48 + fTemp44 + fTemp40 + fTemp4);
			fRec1[0] = 0.25f * (fTemp40 - (fTemp68 + fTemp64 + fTemp60 + fTemp52 + fTemp4 + fTemp44 + fTemp48 + fTemp56));
			float fTemp69 = fTemp39 + fTemp9 + fTemp31 + fTemp35;
			fRec2[0] = 0.25f * (fTemp52 + fTemp48 + fTemp44 + fTemp27 + fTemp4 - (fTemp68 + fTemp64 + fTemp60 + fTemp69 + fTemp56));
			fRec3[0] = 0.25f * (fTemp68 + fTemp64 + fTemp60 + fTemp27 + fTemp56 - (fTemp52 + fTemp48 + fTemp44 + fTemp69 + fTemp4));
			float fTemp70 = fTemp13 + fTemp26;
			float fTemp71 = fTemp39 + fTemp70 + fTemp35;
			float fTemp72 = fTemp31 + fTemp22 + fTemp9;
			fRec4[0] = 0.25f * (fTemp60 + fTemp56 + fTemp44 + fTemp4 + fTemp72 - (fTemp68 + fTemp64 + fTemp52 + fTemp48 + fTemp71));
			fRec5[0] = 0.25f * (fTemp68 + fTemp64 + fTemp52 + fTemp48 + fTemp72 - (fTemp60 + fTemp56 + fTemp44 + fTemp4 + fTemp71));
			float fTemp73 = fTemp31 + fTemp70 + fTemp9;
			float fTemp74 = fTemp39 + fTemp22 + fTemp35;
			fRec6[0] = 0.25f * (fTemp68 + fTemp64 + fTemp44 + fTemp4 + fTemp74 - (fTemp60 + fTemp56 + fTemp52 + fTemp48 + fTemp73));
			fRec7[0] = 0.25f * (fTemp60 + fTemp56 + fTemp52 + fTemp48 + fTemp74 - (fTemp68 + fTemp64 + fTemp44 + fTemp4 + fTemp73));
			float fTemp75 = fTemp17 + fTemp26;
			float fTemp76 = fTemp39 + fTemp31 + fTemp75;
			float fTemp77 = fTemp21 + fTemp13;
			float fTemp78 = fTemp35 + fTemp9 + fTemp77;
			fRec8[0] = 0.25f * (fTemp64 + fTemp56 + fTemp48 + fTemp4 + fTemp78 - (fTemp68 + fTemp60 + fTemp52 + fTemp44 + fTemp76));
			fRec9[0] = 0.25f * (fTemp68 + fTemp60 + fTemp52 + fTemp44 + fTemp78 - (fTemp64 + fTemp56 + fTemp48 + fTemp4 + fTemp76));
			float fTemp79 = fTemp35 + fTemp9 + fTemp75;
			float fTemp80 = fTemp39 + fTemp31 + fTemp77;
			fRec10[0] = 0.25f * (fTemp68 + fTemp60 + fTemp48 + fTemp4 + fTemp80 - (fTemp64 + fTemp56 + fTemp52 + fTemp44 + fTemp79));
			fRec11[0] = 0.25f * (fTemp64 + fTemp56 + fTemp52 + fTemp44 + fTemp80 - (fTemp68 + fTemp60 + fTemp48 + fTemp4 + fTemp79));
			float fTemp81 = fTemp17 + fTemp13;
			float fTemp82 = fTemp35 + fTemp31 + fTemp81;
			float fTemp83 = fTemp21 + fTemp26;
			float fTemp84 = fTemp39 + fTemp9 + fTemp83;
			fRec12[0] = 0.25f * (fTemp68 + fTemp56 + fTemp52 + fTemp4 + fTemp84 - (fTemp64 + fTemp60 + fTemp48 + fTemp44 + fTemp82));
			fRec13[0] = 0.25f * (fTemp64 + fTemp60 + fTemp48 + fTemp44 + fTemp84 - (fTemp68 + fTemp56 + fTemp52 + fTemp4 + fTemp82));
			float fTemp85 = fTemp39 + fTemp9 + fTemp81;
			float fTemp86 = fTemp35 + fTemp31 + fTemp83;
			fRec14[0] = 0.25f * (fTemp64 + fTemp60 + fTemp52 + fTemp4 + fTemp86 - (fTemp68 + fTemp56 + fTemp48 + fTemp44 + fTemp85));
			fRec15[0] = 0.25f * (fTemp68 + fTemp56 + fTemp48 + fTemp44 + fTemp86 - (fTemp64 + fTemp60 + fTemp52 + fTemp4 + fTemp85));
			output0[i0] = FAUSTFLOAT(fTemp5 + fSlow20 * (fRec0[0] + fRec2[0] + fRec4[0] + fRec6[0] + fRec8[0] + fRec10[0] + fRec12[0] + fRec14[0]));
			output1[i0] = FAUSTFLOAT(fTemp0 + fSlow20 * (fRec1[0] + fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0] + fRec11[0] + fRec13[0] + fRec15[0]));
			IOTA0 = IOTA0 + 1;
			fRec18[1] = fRec18[0];
			fRec16[1] = fRec16[0];
			fRec22[1] = fRec22[0];
			fRec20[1] = fRec20[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec30[1] = fRec30[0];
			fRec28[1] = fRec28[0];
			fRec34[1] = fRec34[0];
			fRec32[1] = fRec32[0];
			fRec38[1] = fRec38[0];
			fRec36[1] = fRec36[0];
			fRec42[1] = fRec42[0];
			fRec40[1] = fRec40[0];
			fRec46[1] = fRec46[0];
			fRec44[1] = fRec44[0];
			fRec50[1] = fRec50[0];
			fRec48[1] = fRec48[0];
			fRec54[1] = fRec54[0];
			fRec52[1] = fRec52[0];
			fRec58[1] = fRec58[0];
			fRec56[1] = fRec56[0];
			fRec62[1] = fRec62[0];
			fRec60[1] = fRec60[0];
			fRec66[1] = fRec66[0];
			fRec64[1] = fRec64[0];
			fRec70[1] = fRec70[0];
			fRec68[1] = fRec68[0];
			fRec74[1] = fRec74[0];
			fRec72[1] = fRec72[0];
			fRec78[1] = fRec78[0];
			fRec76[1] = fRec76[0];
			fRec0[1] = fRec0[0];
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
		}
	}
};
dsp* makeFr_hall()    { return new Fr_hall(); }

class Fr_plate : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec28[2];
	int IOTA0;
	float fVec0[128];
	float fRec26[2];
	float fVec1[256];
	float fRec24[2];
	float fVec2[512];
	float fRec22[2];
	float fVec3[512];
	float fRec20[2];
	float fVec4[512];
	int iConst4;
	float fConst6;
	int iConst7;
	float fConst8;
	float fRec18[2];
	float fVec5[2048];
	int iConst11;
	float fConst13;
	int iConst14;
	float fConst15;
	FAUSTFLOAT fHslider1;
	float fRec16[2];
	FAUSTFLOAT fHslider2;
	float fRec42[2];
	float fVec6[128];
	float fRec40[2];
	float fVec7[256];
	float fRec38[2];
	float fVec8[512];
	float fRec36[2];
	float fVec9[512];
	float fRec34[2];
	float fVec10[1024];
	int iConst18;
	float fConst20;
	int iConst21;
	float fConst22;
	float fRec32[2];
	float fVec11[4096];
	int iConst25;
	float fConst27;
	int iConst28;
	float fConst29;
	float fRec30[2];
	float fVec12[1024];
	int iConst32;
	float fConst34;
	int iConst35;
	float fConst36;
	float fRec46[2];
	float fVec13[4096];
	int iConst39;
	float fConst41;
	int iConst42;
	float fConst43;
	float fRec44[2];
	float fVec14[2048];
	int iConst46;
	float fConst48;
	int iConst49;
	float fConst50;
	float fRec50[2];
	float fVec15[8192];
	int iConst53;
	float fConst55;
	int iConst56;
	float fConst57;
	float fRec48[2];
	float fVec16[256];
	int iConst60;
	float fConst62;
	int iConst63;
	float fConst64;
	float fRec54[2];
	float fVec17[2048];
	int iConst67;
	float fConst69;
	int iConst70;
	float fConst71;
	float fRec52[2];
	float fVec18[4096];
	int iConst74;
	float fConst76;
	int iConst77;
	float fConst78;
	float fRec58[2];
	float fVec19[16384];
	int iConst81;
	float fConst83;
	int iConst84;
	float fConst85;
	float fRec56[2];
	float fVec20[4096];
	int iConst88;
	float fConst90;
	int iConst91;
	float fConst92;
	float fRec62[2];
	float fVec21[8192];
	int iConst95;
	float fConst97;
	int iConst98;
	float fConst99;
	float fRec60[2];
	float fVec22[2048];
	int iConst102;
	float fConst104;
	int iConst105;
	float fConst106;
	float fRec66[2];
	float fVec23[8192];
	int iConst109;
	float fConst111;
	int iConst112;
	float fConst113;
	float fRec64[2];
	float fVec24[4096];
	int iConst116;
	float fConst118;
	int iConst119;
	float fConst120;
	float fRec70[2];
	float fVec25[16384];
	int iConst123;
	float fConst125;
	int iConst126;
	float fConst127;
	float fRec68[2];
	float fVec26[4096];
	int iConst130;
	float fConst132;
	int iConst133;
	float fConst134;
	float fRec74[2];
	float fVec27[8192];
	int iConst137;
	float fConst139;
	int iConst140;
	float fConst141;
	float fRec72[2];
	float fVec28[2048];
	int iConst144;
	float fConst146;
	int iConst147;
	float fConst148;
	float fRec78[2];
	float fVec29[4096];
	int iConst151;
	float fConst153;
	int iConst154;
	float fConst155;
	float fRec76[2];
	float fVec30[4096];
	int iConst158;
	float fConst160;
	int iConst161;
	float fConst162;
	float fRec82[2];
	float fVec31[16384];
	int iConst165;
	float fConst167;
	int iConst168;
	float fConst169;
	float fRec80[2];
	float fVec32[1024];
	int iConst172;
	float fConst174;
	int iConst175;
	float fConst176;
	float fRec86[2];
	float fVec33[4096];
	int iConst179;
	float fConst181;
	int iConst182;
	float fConst183;
	float fRec84[2];
	float fVec34[4096];
	int iConst186;
	float fConst188;
	int iConst189;
	float fConst190;
	float fRec90[2];
	float fVec35[16384];
	int iConst193;
	float fConst195;
	int iConst196;
	float fConst197;
	float fRec88[2];
	float fVec36[2048];
	int iConst200;
	float fConst202;
	int iConst203;
	float fConst204;
	float fRec94[2];
	float fVec37[8192];
	int iConst207;
	float fConst209;
	int iConst210;
	float fConst211;
	float fRec92[2];
	float fVec38[4096];
	int iConst214;
	float fConst216;
	int iConst217;
	float fConst218;
	float fRec98[2];
	float fVec39[32768];
	int iConst221;
	float fConst223;
	int iConst224;
	float fConst225;
	float fRec96[2];
	float fRec0[2];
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
	FAUSTFLOAT fHslider3;
 public:
	Fr_plate() {}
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
		float fConst2 = std::max<float>(0.0f, 0.001875f * fConst0 + -1.0f);
		int iConst3 = int(std::min<float>(4097.0f, fConst2));
		iConst4 = std::min<int>(4097, std::max<int>(0, iConst3 + 1));
		float fConst5 = std::floor(fConst2);
		fConst6 = fConst2 - fConst5;
		iConst7 = std::min<int>(4097, std::max<int>(0, iConst3));
		fConst8 = fConst5 + (1.0f - fConst2);
		float fConst9 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.010242591f * fConst0));
		int iConst10 = int(std::min<float>(65537.0f, fConst9));
		iConst11 = std::min<int>(65537, std::max<int>(0, iConst10 + 1));
		float fConst12 = std::floor(fConst9);
		fConst13 = fConst9 - fConst12;
		iConst14 = std::min<int>(65537, std::max<int>(0, iConst10));
		fConst15 = fConst12 + (1.0f - fConst9);
		float fConst16 = std::max<float>(0.0f, 0.0029791666f * fConst0 + -1.0f);
		int iConst17 = int(std::min<float>(4097.0f, fConst16));
		iConst18 = std::min<int>(4097, std::max<int>(0, iConst17 + 1));
		float fConst19 = std::floor(fConst16);
		fConst20 = fConst16 - fConst19;
		iConst21 = std::min<int>(4097, std::max<int>(0, iConst17));
		fConst22 = fConst19 + (1.0f - fConst16);
		float fConst23 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.011848996f * fConst0));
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
		float fConst37 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.016334122f * fConst0));
		int iConst38 = int(std::min<float>(65537.0f, fConst37));
		iConst39 = std::min<int>(65537, std::max<int>(0, iConst38 + 1));
		float fConst40 = std::floor(fConst37);
		fConst41 = fConst37 - fConst40;
		iConst42 = std::min<int>(65537, std::max<int>(0, iConst38));
		fConst43 = fConst40 + (1.0f - fConst37);
		float fConst44 = std::max<float>(0.0f, 0.009604166f * fConst0 + -1.0f);
		int iConst45 = int(std::min<float>(4097.0f, fConst44));
		iConst46 = std::min<int>(4097, std::max<int>(0, iConst45 + 1));
		float fConst47 = std::floor(fConst44);
		fConst48 = fConst44 - fConst47;
		iConst49 = std::min<int>(4097, std::max<int>(0, iConst45));
		fConst50 = fConst47 + (1.0f - fConst44);
		float fConst51 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.031035665f * fConst0));
		int iConst52 = int(std::min<float>(65537.0f, fConst51));
		iConst53 = std::min<int>(65537, std::max<int>(0, iConst52 + 1));
		float fConst54 = std::floor(fConst51);
		fConst55 = fConst51 - fConst54;
		iConst56 = std::min<int>(65537, std::max<int>(0, iConst52));
		fConst57 = fConst54 + (1.0f - fConst51);
		float fConst58 = std::max<float>(0.0f, 0.00077083334f * fConst0 + -1.0f);
		int iConst59 = int(std::min<float>(4097.0f, fConst58));
		iConst60 = std::min<int>(4097, std::max<int>(0, iConst59 + 1));
		float fConst61 = std::floor(fConst58);
		fConst62 = fConst58 - fConst61;
		iConst63 = std::min<int>(4097, std::max<int>(0, iConst59));
		fConst64 = fConst61 + (1.0f - fConst58);
		float fConst65 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.008595f * fConst0));
		int iConst66 = int(std::min<float>(65537.0f, fConst65));
		iConst67 = std::min<int>(65537, std::max<int>(0, iConst66 + 1));
		float fConst68 = std::floor(fConst65);
		fConst69 = fConst65 - fConst68;
		iConst70 = std::min<int>(65537, std::max<int>(0, iConst66));
		fConst71 = fConst68 + (1.0f - fConst65);
		float fConst72 = std::max<float>(0.0f, 0.014020833f * fConst0 + -1.0f);
		int iConst73 = int(std::min<float>(4097.0f, fConst72));
		iConst74 = std::min<int>(4097, std::max<int>(0, iConst73 + 1));
		float fConst75 = std::floor(fConst72);
		fConst76 = fConst72 - fConst75;
		iConst77 = std::min<int>(4097, std::max<int>(0, iConst73));
		fConst78 = fConst75 + (1.0f - fConst72);
		float fConst79 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.057261493f * fConst0));
		int iConst80 = int(std::min<float>(65537.0f, fConst79));
		iConst81 = std::min<int>(65537, std::max<int>(0, iConst80 + 1));
		float fConst82 = std::floor(fConst79);
		fConst83 = fConst79 - fConst82;
		iConst84 = std::min<int>(65537, std::max<int>(0, iConst80));
		fConst85 = fConst82 + (1.0f - fConst79);
		float fConst86 = std::max<float>(0.0f, 0.0118125f * fConst0 + -1.0f);
		int iConst87 = int(std::min<float>(4097.0f, fConst86));
		iConst88 = std::min<int>(4097, std::max<int>(0, iConst87 + 1));
		float fConst89 = std::floor(fConst86);
		fConst90 = fConst86 - fConst89;
		iConst91 = std::min<int>(4097, std::max<int>(0, iConst87));
		fConst92 = fConst89 + (1.0f - fConst86);
		float fConst93 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.041537788f * fConst0));
		int iConst94 = int(std::min<float>(65537.0f, fConst93));
		iConst95 = std::min<int>(65537, std::max<int>(0, iConst94 + 1));
		float fConst96 = std::floor(fConst93);
		fConst97 = fConst93 - fConst96;
		iConst98 = std::min<int>(65537, std::max<int>(0, iConst94));
		fConst99 = fConst96 + (1.0f - fConst93);
		float fConst100 = std::max<float>(0.0f, 0.0073958333f * fConst0 + -1.0f);
		int iConst101 = int(std::min<float>(4097.0f, fConst100));
		iConst102 = std::min<int>(4097, std::max<int>(0, iConst101 + 1));
		float fConst103 = std::floor(fConst100);
		fConst104 = fConst100 - fConst103;
		iConst105 = std::min<int>(4097, std::max<int>(0, iConst101));
		fConst106 = fConst103 + (1.0f - fConst100);
		float fConst107 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.022515876f * fConst0));
		int iConst108 = int(std::min<float>(65537.0f, fConst107));
		iConst109 = std::min<int>(65537, std::max<int>(0, iConst108 + 1));
		float fConst110 = std::floor(fConst107);
		fConst111 = fConst107 - fConst110;
		iConst112 = std::min<int>(65537, std::max<int>(0, iConst108));
		fConst113 = fConst110 + (1.0f - fConst107);
		float fConst114 = std::max<float>(0.0f, 0.016229168f * fConst0 + -1.0f);
		int iConst115 = int(std::min<float>(4097.0f, fConst114));
		iConst116 = std::min<int>(4097, std::max<int>(0, iConst115 + 1));
		float fConst117 = std::floor(fConst114);
		fConst118 = fConst114 - fConst117;
		iConst119 = std::min<int>(4097, std::max<int>(0, iConst115));
		fConst120 = fConst117 + (1.0f - fConst114);
		float fConst121 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.07893339f * fConst0));
		int iConst122 = int(std::min<float>(65537.0f, fConst121));
		iConst123 = std::min<int>(65537, std::max<int>(0, iConst122 + 1));
		float fConst124 = std::floor(fConst121);
		fConst125 = fConst121 - fConst124;
		iConst126 = std::min<int>(65537, std::max<int>(0, iConst122));
		fConst127 = fConst124 + (1.0f - fConst121);
		float fConst128 = std::max<float>(0.0f, 0.010708333f * fConst0 + -1.0f);
		int iConst129 = int(std::min<float>(4097.0f, fConst128));
		iConst130 = std::min<int>(4097, std::max<int>(0, iConst129 + 1));
		float fConst131 = std::floor(fConst128);
		fConst132 = fConst128 - fConst131;
		iConst133 = std::min<int>(4097, std::max<int>(0, iConst129));
		fConst134 = fConst131 + (1.0f - fConst128);
		float fConst135 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.035907056f * fConst0));
		int iConst136 = int(std::min<float>(65537.0f, fConst135));
		iConst137 = std::min<int>(65537, std::max<int>(0, iConst136 + 1));
		float fConst138 = std::floor(fConst135);
		fConst139 = fConst135 - fConst138;
		iConst140 = std::min<int>(65537, std::max<int>(0, iConst136));
		fConst141 = fConst138 + (1.0f - fConst135);
		float fConst142 = std::max<float>(0.0f, 0.0062916665f * fConst0 + -1.0f);
		int iConst143 = int(std::min<float>(4097.0f, fConst142));
		iConst144 = std::min<int>(4097, std::max<int>(0, iConst143 + 1));
		float fConst145 = std::floor(fConst142);
		fConst146 = fConst142 - fConst145;
		iConst147 = std::min<int>(4097, std::max<int>(0, iConst143));
		fConst148 = fConst145 + (1.0f - fConst142);
		float fConst149 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.01889497f * fConst0));
		int iConst150 = int(std::min<float>(65537.0f, fConst149));
		iConst151 = std::min<int>(65537, std::max<int>(0, iConst150 + 1));
		float fConst152 = std::floor(fConst149);
		fConst153 = fConst149 - fConst152;
		iConst154 = std::min<int>(65537, std::max<int>(0, iConst150));
		fConst155 = fConst152 + (1.0f - fConst149);
		float fConst156 = std::max<float>(0.0f, 0.015125f * fConst0 + -1.0f);
		int iConst157 = int(std::min<float>(4097.0f, fConst156));
		iConst158 = std::min<int>(4097, std::max<int>(0, iConst157 + 1));
		float fConst159 = std::floor(fConst156);
		fConst160 = fConst156 - fConst159;
		iConst161 = std::min<int>(4097, std::max<int>(0, iConst157));
		fConst162 = fConst159 + (1.0f - fConst156);
		float fConst163 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.066237636f * fConst0));
		int iConst164 = int(std::min<float>(65537.0f, fConst163));
		iConst165 = std::min<int>(65537, std::max<int>(0, iConst164 + 1));
		float fConst166 = std::floor(fConst163);
		fConst167 = fConst163 - fConst166;
		iConst168 = std::min<int>(65537, std::max<int>(0, iConst164));
		fConst169 = fConst166 + (1.0f - fConst163);
		float fConst170 = std::max<float>(0.0f, 0.0040833335f * fConst0 + -1.0f);
		int iConst171 = int(std::min<float>(4097.0f, fConst170));
		iConst172 = std::min<int>(4097, std::max<int>(0, iConst171 + 1));
		float fConst173 = std::floor(fConst170);
		fConst174 = fConst170 - fConst173;
		iConst175 = std::min<int>(4097, std::max<int>(0, iConst171));
		fConst176 = fConst173 + (1.0f - fConst170);
		float fConst177 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.014118545f * fConst0));
		int iConst178 = int(std::min<float>(65537.0f, fConst177));
		iConst179 = std::min<int>(65537, std::max<int>(0, iConst178 + 1));
		float fConst180 = std::floor(fConst177);
		fConst181 = fConst177 - fConst180;
		iConst182 = std::min<int>(65537, std::max<int>(0, iConst178));
		fConst183 = fConst180 + (1.0f - fConst177);
		float fConst184 = std::max<float>(0.0f, 0.012916666f * fConst0 + -1.0f);
		int iConst185 = int(std::min<float>(4097.0f, fConst184));
		iConst186 = std::min<int>(4097, std::max<int>(0, iConst185 + 1));
		float fConst187 = std::floor(fConst184);
		fConst188 = fConst184 - fConst187;
		iConst189 = std::min<int>(4097, std::max<int>(0, iConst185));
		fConst190 = fConst187 + (1.0f - fConst184);
		float fConst191 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.049495403f * fConst0));
		int iConst192 = int(std::min<float>(65537.0f, fConst191));
		iConst193 = std::min<int>(65537, std::max<int>(0, iConst192 + 1));
		float fConst194 = std::floor(fConst191);
		fConst195 = fConst191 - fConst194;
		iConst196 = std::min<int>(65537, std::max<int>(0, iConst192));
		fConst197 = fConst194 + (1.0f - fConst191);
		float fConst198 = std::max<float>(0.0f, 0.0085f * fConst0 + -1.0f);
		int iConst199 = int(std::min<float>(4097.0f, fConst198));
		iConst200 = std::min<int>(4097, std::max<int>(0, iConst199 + 1));
		float fConst201 = std::floor(fConst198);
		fConst202 = fConst198 - fConst201;
		iConst203 = std::min<int>(4097, std::max<int>(0, iConst199));
		fConst204 = fConst201 + (1.0f - fConst198);
		float fConst205 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.026047958f * fConst0));
		int iConst206 = int(std::min<float>(65537.0f, fConst205));
		iConst207 = std::min<int>(65537, std::max<int>(0, iConst206 + 1));
		float fConst208 = std::floor(fConst205);
		fConst209 = fConst205 - fConst208;
		iConst210 = std::min<int>(65537, std::max<int>(0, iConst206));
		fConst211 = fConst208 + (1.0f - fConst205);
		float fConst212 = std::max<float>(0.0f, 0.017333332f * fConst0 + -1.0f);
		int iConst213 = int(std::min<float>(4097.0f, fConst212));
		iConst214 = std::min<int>(4097, std::max<int>(0, iConst213 + 1));
		float fConst215 = std::floor(fConst212);
		fConst216 = fConst212 - fConst215;
		iConst217 = std::min<int>(4097, std::max<int>(0, iConst213));
		fConst218 = fConst215 + (1.0f - fConst212);
		float fConst219 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.09131401f * fConst0));
		int iConst220 = int(std::min<float>(65537.0f, fConst219));
		iConst221 = std::min<int>(65537, std::max<int>(0, iConst220 + 1));
		float fConst222 = std::floor(fConst219);
		fConst223 = fConst219 - fConst222;
		iConst224 = std::min<int>(65537, std::max<int>(0, iConst220));
		fConst225 = fConst222 + (1.0f - fConst219);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.8e+02f);
		fHslider1 = FAUSTFLOAT(8e+03f);
		fHslider2 = FAUSTFLOAT(1.8f);
		fHslider3 = FAUSTFLOAT(0.35f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec28[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 128; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec26[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 256; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec24[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 512; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec22[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 512; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec20[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 512; l9 = l9 + 1) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec18[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2048; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec16[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec42[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 128; l14 = l14 + 1) {
			fVec6[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec40[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 256; l16 = l16 + 1) {
			fVec7[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec38[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 512; l18 = l18 + 1) {
			fVec8[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec36[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 512; l20 = l20 + 1) {
			fVec9[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec34[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 1024; l22 = l22 + 1) {
			fVec10[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec32[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 4096; l24 = l24 + 1) {
			fVec11[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec30[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 1024; l26 = l26 + 1) {
			fVec12[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec46[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 4096; l28 = l28 + 1) {
			fVec13[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec44[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2048; l30 = l30 + 1) {
			fVec14[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec50[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 8192; l32 = l32 + 1) {
			fVec15[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec48[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 256; l34 = l34 + 1) {
			fVec16[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec54[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2048; l36 = l36 + 1) {
			fVec17[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec52[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 4096; l38 = l38 + 1) {
			fVec18[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec58[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 16384; l40 = l40 + 1) {
			fVec19[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec56[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 4096; l42 = l42 + 1) {
			fVec20[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec62[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 8192; l44 = l44 + 1) {
			fVec21[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec60[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2048; l46 = l46 + 1) {
			fVec22[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec66[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 8192; l48 = l48 + 1) {
			fVec23[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec64[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 4096; l50 = l50 + 1) {
			fVec24[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec70[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 16384; l52 = l52 + 1) {
			fVec25[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec68[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 4096; l54 = l54 + 1) {
			fVec26[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec74[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 8192; l56 = l56 + 1) {
			fVec27[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec72[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2048; l58 = l58 + 1) {
			fVec28[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec78[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 4096; l60 = l60 + 1) {
			fVec29[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec76[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 4096; l62 = l62 + 1) {
			fVec30[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec82[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 16384; l64 = l64 + 1) {
			fVec31[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec80[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 1024; l66 = l66 + 1) {
			fVec32[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec86[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 4096; l68 = l68 + 1) {
			fVec33[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec84[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 4096; l70 = l70 + 1) {
			fVec34[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec90[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 16384; l72 = l72 + 1) {
			fVec35[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fRec88[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2048; l74 = l74 + 1) {
			fVec36[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec94[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 8192; l76 = l76 + 1) {
			fVec37[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec92[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 4096; l78 = l78 + 1) {
			fVec38[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec98[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 32768; l80 = l80 + 1) {
			fVec39[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec96[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec0[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec1[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec2[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fRec3[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec4[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec5[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec6[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec7[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec8[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec9[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec10[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec11[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec12[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec13[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			fRec14[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			fRec15[l97] = 0.0f;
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
	virtual Fr_plate* clone() {
		return new Fr_plate();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Low cut", &fHslider0, FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(0.87f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider2, FAUSTFLOAT(1.8f), FAUSTFLOAT(0.3f), FAUSTFLOAT(7.0f), FAUSTFLOAT(0.0067f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(8e+03f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.5e+04f), FAUSTFLOAT(13.5f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 + 1.0f));
		float fSlow2 = 2.0f * fSlow0 * fSlow1;
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider1), 1.5676547f)));
		float fSlow4 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 + 1.0f));
		float fSlow5 = 2.0f * fSlow4;
		float fSlow6 = float(fHslider2);
		float fSlow7 = std::pow(0.001f, 0.010242591f / fSlow6);
		float fSlow8 = std::pow(0.001f, 0.011848996f / fSlow6);
		float fSlow9 = std::pow(0.001f, 0.016334122f / fSlow6);
		float fSlow10 = std::pow(0.001f, 0.031035665f / fSlow6);
		float fSlow11 = std::pow(0.001f, 0.008595f / fSlow6);
		float fSlow12 = std::pow(0.001f, 0.057261493f / fSlow6);
		float fSlow13 = std::pow(0.001f, 0.041537788f / fSlow6);
		float fSlow14 = std::pow(0.001f, 0.022515876f / fSlow6);
		float fSlow15 = std::pow(0.001f, 0.07893339f / fSlow6);
		float fSlow16 = std::pow(0.001f, 0.035907056f / fSlow6);
		float fSlow17 = std::pow(0.001f, 0.01889497f / fSlow6);
		float fSlow18 = std::pow(0.001f, 0.066237636f / fSlow6);
		float fSlow19 = std::pow(0.001f, 0.014118545f / fSlow6);
		float fSlow20 = std::pow(0.001f, 0.049495403f / fSlow6);
		float fSlow21 = std::pow(0.001f, 0.026047958f / fSlow6);
		float fSlow22 = std::pow(0.001f, 0.09131401f / fSlow6);
		float fSlow23 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = fTemp0 - fRec28[1];
			fRec28[0] = fRec28[1] + fSlow2 * fTemp1;
			float fRec29 = fSlow1 * fTemp1;
			float fTemp2 = fRec29 - 0.7f * fRec26[1];
			fVec0[IOTA0 & 127] = fTemp2;
			fRec26[0] = fVec0[(IOTA0 - 112) & 127];
			float fRec27 = 0.7f * fTemp2;
			float fTemp3 = fRec27 + fRec26[1] - 0.7f * fRec24[1];
			fVec1[IOTA0 & 255] = fTemp3;
			fRec24[0] = fVec1[(IOTA0 - 209) & 255];
			float fRec25 = 0.7f * fTemp3;
			float fTemp4 = fRec25 + fRec24[1] - 0.7f * fRec22[1];
			fVec2[IOTA0 & 511] = fTemp4;
			fRec22[0] = fVec2[(IOTA0 - 306) & 511];
			float fRec23 = 0.7f * fTemp4;
			float fTemp5 = fRec23 + fRec22[1] - 0.7f * fRec20[1];
			fVec3[IOTA0 & 511] = fTemp5;
			fRec20[0] = fVec3[(IOTA0 - 403) & 511];
			float fRec21 = 0.7f * fTemp5;
			float fTemp6 = fRec21 + fRec20[1];
			float fTemp7 = fTemp6 - 0.6f * fRec18[1];
			fVec4[IOTA0 & 511] = fTemp7;
			fRec18[0] = fConst8 * fVec4[(IOTA0 - iConst7) & 511] + fConst6 * fVec4[(IOTA0 - iConst4) & 511];
			float fRec19 = 0.6f * fTemp7;
			float fTemp8 = fRec18[1] + fRec19 + fRec1[1];
			fVec5[IOTA0 & 2047] = fTemp8;
			float fTemp9 = fConst15 * fVec5[(IOTA0 - iConst14) & 2047] + fConst13 * fVec5[(IOTA0 - iConst11) & 2047] - fRec16[1];
			fRec16[0] = fRec16[1] + fSlow5 * fTemp9;
			float fRec17 = fRec16[1] + fSlow4 * fTemp9;
			float fTemp10 = fSlow7 * fRec17;
			float fTemp11 = float(input0[i0]);
			float fTemp12 = fTemp11 - fRec42[1];
			fRec42[0] = fRec42[1] + fSlow2 * fTemp12;
			float fRec43 = fSlow1 * fTemp12;
			float fTemp13 = fRec43 - 0.7f * fRec40[1];
			fVec6[IOTA0 & 127] = fTemp13;
			fRec40[0] = fVec6[(IOTA0 - 112) & 127];
			float fRec41 = 0.7f * fTemp13;
			float fTemp14 = fRec41 + fRec40[1] - 0.7f * fRec38[1];
			fVec7[IOTA0 & 255] = fTemp14;
			fRec38[0] = fVec7[(IOTA0 - 209) & 255];
			float fRec39 = 0.7f * fTemp14;
			float fTemp15 = fRec39 + fRec38[1] - 0.7f * fRec36[1];
			fVec8[IOTA0 & 511] = fTemp15;
			fRec36[0] = fVec8[(IOTA0 - 306) & 511];
			float fRec37 = 0.7f * fTemp15;
			float fTemp16 = fRec37 + fRec36[1] - 0.7f * fRec34[1];
			fVec9[IOTA0 & 511] = fTemp16;
			fRec34[0] = fVec9[(IOTA0 - 403) & 511];
			float fRec35 = 0.7f * fTemp16;
			float fTemp17 = fRec35 + fRec34[1];
			float fTemp18 = fTemp17 - 0.6f * fRec32[1];
			fVec10[IOTA0 & 1023] = fTemp18;
			fRec32[0] = fConst22 * fVec10[(IOTA0 - iConst21) & 1023] + fConst20 * fVec10[(IOTA0 - iConst18) & 1023];
			float fRec33 = 0.6f * fTemp18;
			float fTemp19 = fRec32[1] + fRec33 + fRec2[1];
			fVec11[IOTA0 & 4095] = fTemp19;
			float fTemp20 = fConst29 * fVec11[(IOTA0 - iConst28) & 4095] + fConst27 * fVec11[(IOTA0 - iConst25) & 4095] - fRec30[1];
			fRec30[0] = fRec30[1] + fSlow5 * fTemp20;
			float fRec31 = fRec30[1] + fSlow4 * fTemp20;
			float fTemp21 = fSlow8 * fRec31;
			float fTemp22 = fTemp17 - 0.6f * fRec46[1];
			fVec12[IOTA0 & 1023] = fTemp22;
			fRec46[0] = fConst36 * fVec12[(IOTA0 - iConst35) & 1023] + fConst34 * fVec12[(IOTA0 - iConst32) & 1023];
			float fRec47 = 0.6f * fTemp22;
			float fTemp23 = fRec46[1] + fRec47 + fRec4[1];
			fVec13[IOTA0 & 4095] = fTemp23;
			float fTemp24 = fConst43 * fVec13[(IOTA0 - iConst42) & 4095] + fConst41 * fVec13[(IOTA0 - iConst39) & 4095] - fRec44[1];
			fRec44[0] = fRec44[1] + fSlow5 * fTemp24;
			float fRec45 = fRec44[1] + fSlow4 * fTemp24;
			float fTemp25 = fSlow9 * fRec45;
			float fTemp26 = fTemp17 - 0.6f * fRec50[1];
			fVec14[IOTA0 & 2047] = fTemp26;
			fRec50[0] = fConst50 * fVec14[(IOTA0 - iConst49) & 2047] + fConst48 * fVec14[(IOTA0 - iConst46) & 2047];
			float fRec51 = 0.6f * fTemp26;
			float fTemp27 = fRec50[1] + fRec51 + fRec8[1];
			fVec15[IOTA0 & 8191] = fTemp27;
			float fTemp28 = fConst57 * fVec15[(IOTA0 - iConst56) & 8191] + fConst55 * fVec15[(IOTA0 - iConst53) & 8191] - fRec48[1];
			fRec48[0] = fRec48[1] + fSlow5 * fTemp28;
			float fRec49 = fRec48[1] + fSlow4 * fTemp28;
			float fTemp29 = fSlow10 * fRec49;
			float fTemp30 = fTemp17 - 0.6f * fRec54[1];
			fVec16[IOTA0 & 255] = fTemp30;
			fRec54[0] = fConst64 * fVec16[(IOTA0 - iConst63) & 255] + fConst62 * fVec16[(IOTA0 - iConst60) & 255];
			float fRec55 = 0.6f * fTemp30;
			float fTemp31 = fRec54[1] + fRec55 + fRec0[1];
			fVec17[IOTA0 & 2047] = fTemp31;
			float fTemp32 = fConst71 * fVec17[(IOTA0 - iConst70) & 2047] + fConst69 * fVec17[(IOTA0 - iConst67) & 2047] - fRec52[1];
			fRec52[0] = fRec52[1] + fSlow5 * fTemp32;
			float fRec53 = fRec52[1] + fSlow4 * fTemp32;
			float fTemp33 = fSlow11 * fRec53;
			float fTemp34 = fTemp33 + fTemp29;
			float fTemp35 = fTemp17 - 0.6f * fRec58[1];
			fVec18[IOTA0 & 4095] = fTemp35;
			fRec58[0] = fConst78 * fVec18[(IOTA0 - iConst77) & 4095] + fConst76 * fVec18[(IOTA0 - iConst74) & 4095];
			float fRec59 = 0.6f * fTemp35;
			float fTemp36 = fRec58[1] + fRec59 + fRec12[1];
			fVec19[IOTA0 & 16383] = fTemp36;
			float fTemp37 = fConst85 * fVec19[(IOTA0 - iConst84) & 16383] + fConst83 * fVec19[(IOTA0 - iConst81) & 16383] - fRec56[1];
			fRec56[0] = fRec56[1] + fSlow5 * fTemp37;
			float fRec57 = fRec56[1] + fSlow4 * fTemp37;
			float fTemp38 = fSlow12 * fRec57;
			float fTemp39 = fTemp38 + fTemp34 + fTemp25;
			float fTemp40 = fTemp17 - 0.6f * fRec62[1];
			fVec20[IOTA0 & 4095] = fTemp40;
			fRec62[0] = fConst92 * fVec20[(IOTA0 - iConst91) & 4095] + fConst90 * fVec20[(IOTA0 - iConst88) & 4095];
			float fRec63 = 0.6f * fTemp40;
			float fTemp41 = fRec62[1] + fRec63 + fRec10[1];
			fVec21[IOTA0 & 8191] = fTemp41;
			float fTemp42 = fConst99 * fVec21[(IOTA0 - iConst98) & 8191] + fConst97 * fVec21[(IOTA0 - iConst95) & 8191] - fRec60[1];
			fRec60[0] = fRec60[1] + fSlow5 * fTemp42;
			float fRec61 = fRec60[1] + fSlow4 * fTemp42;
			float fTemp43 = fSlow13 * fRec61;
			float fTemp44 = fTemp17 - 0.6f * fRec66[1];
			fVec22[IOTA0 & 2047] = fTemp44;
			fRec66[0] = fConst106 * fVec22[(IOTA0 - iConst105) & 2047] + fConst104 * fVec22[(IOTA0 - iConst102) & 2047];
			float fRec67 = 0.6f * fTemp44;
			float fTemp45 = fRec66[1] + fRec67 + fRec6[1];
			fVec23[IOTA0 & 8191] = fTemp45;
			float fTemp46 = fConst113 * fVec23[(IOTA0 - iConst112) & 8191] + fConst111 * fVec23[(IOTA0 - iConst109) & 8191] - fRec64[1];
			fRec64[0] = fRec64[1] + fSlow5 * fTemp46;
			float fRec65 = fRec64[1] + fSlow4 * fTemp46;
			float fTemp47 = fSlow14 * fRec65;
			float fTemp48 = fTemp17 - 0.6f * fRec70[1];
			fVec24[IOTA0 & 4095] = fTemp48;
			fRec70[0] = fConst120 * fVec24[(IOTA0 - iConst119) & 4095] + fConst118 * fVec24[(IOTA0 - iConst116) & 4095];
			float fRec71 = 0.6f * fTemp48;
			float fTemp49 = fRec70[1] + fRec71 + fRec14[1];
			fVec25[IOTA0 & 16383] = fTemp49;
			float fTemp50 = fConst127 * fVec25[(IOTA0 - iConst126) & 16383] + fConst125 * fVec25[(IOTA0 - iConst123) & 16383] - fRec68[1];
			fRec68[0] = fRec68[1] + fSlow5 * fTemp50;
			float fRec69 = fRec68[1] + fSlow4 * fTemp50;
			float fTemp51 = fSlow15 * fRec69;
			float fTemp52 = fTemp51 + fTemp47 + fTemp43 + fTemp39 + fTemp21;
			float fTemp53 = fTemp6 - 0.6f * fRec74[1];
			fVec26[IOTA0 & 4095] = fTemp53;
			fRec74[0] = fConst134 * fVec26[(IOTA0 - iConst133) & 4095] + fConst132 * fVec26[(IOTA0 - iConst130) & 4095];
			float fRec75 = 0.6f * fTemp53;
			float fTemp54 = fRec74[1] + fRec75 + fRec9[1];
			fVec27[IOTA0 & 8191] = fTemp54;
			float fTemp55 = fConst141 * fVec27[(IOTA0 - iConst140) & 8191] + fConst139 * fVec27[(IOTA0 - iConst137) & 8191] - fRec72[1];
			fRec72[0] = fRec72[1] + fSlow5 * fTemp55;
			float fRec73 = fRec72[1] + fSlow4 * fTemp55;
			float fTemp56 = fSlow16 * fRec73;
			float fTemp57 = fTemp6 - 0.6f * fRec78[1];
			fVec28[IOTA0 & 2047] = fTemp57;
			fRec78[0] = fConst148 * fVec28[(IOTA0 - iConst147) & 2047] + fConst146 * fVec28[(IOTA0 - iConst144) & 2047];
			float fRec79 = 0.6f * fTemp57;
			float fTemp58 = fRec78[1] + fRec79 + fRec5[1];
			fVec29[IOTA0 & 4095] = fTemp58;
			float fTemp59 = fConst155 * fVec29[(IOTA0 - iConst154) & 4095] + fConst153 * fVec29[(IOTA0 - iConst151) & 4095] - fRec76[1];
			fRec76[0] = fRec76[1] + fSlow5 * fTemp59;
			float fRec77 = fRec76[1] + fSlow4 * fTemp59;
			float fTemp60 = fSlow17 * fRec77;
			float fTemp61 = fTemp6 - 0.6f * fRec82[1];
			fVec30[IOTA0 & 4095] = fTemp61;
			fRec82[0] = fConst162 * fVec30[(IOTA0 - iConst161) & 4095] + fConst160 * fVec30[(IOTA0 - iConst158) & 4095];
			float fRec83 = 0.6f * fTemp61;
			float fTemp62 = fRec82[1] + fRec83 + fRec13[1];
			fVec31[IOTA0 & 16383] = fTemp62;
			float fTemp63 = fConst169 * fVec31[(IOTA0 - iConst168) & 16383] + fConst167 * fVec31[(IOTA0 - iConst165) & 16383] - fRec80[1];
			fRec80[0] = fRec80[1] + fSlow5 * fTemp63;
			float fRec81 = fRec80[1] + fSlow4 * fTemp63;
			float fTemp64 = fSlow18 * fRec81;
			float fTemp65 = fTemp6 - 0.6f * fRec86[1];
			fVec32[IOTA0 & 1023] = fTemp65;
			fRec86[0] = fConst176 * fVec32[(IOTA0 - iConst175) & 1023] + fConst174 * fVec32[(IOTA0 - iConst172) & 1023];
			float fRec87 = 0.6f * fTemp65;
			float fTemp66 = fRec86[1] + fRec87 + fRec3[1];
			fVec33[IOTA0 & 4095] = fTemp66;
			float fTemp67 = fConst183 * fVec33[(IOTA0 - iConst182) & 4095] + fConst181 * fVec33[(IOTA0 - iConst179) & 4095] - fRec84[1];
			fRec84[0] = fRec84[1] + fSlow5 * fTemp67;
			float fRec85 = fRec84[1] + fSlow4 * fTemp67;
			float fTemp68 = fSlow19 * fRec85;
			float fTemp69 = fTemp6 - 0.6f * fRec90[1];
			fVec34[IOTA0 & 4095] = fTemp69;
			fRec90[0] = fConst190 * fVec34[(IOTA0 - iConst189) & 4095] + fConst188 * fVec34[(IOTA0 - iConst186) & 4095];
			float fRec91 = 0.6f * fTemp69;
			float fTemp70 = fRec90[1] + fRec91 + fRec11[1];
			fVec35[IOTA0 & 16383] = fTemp70;
			float fTemp71 = fConst197 * fVec35[(IOTA0 - iConst196) & 16383] + fConst195 * fVec35[(IOTA0 - iConst193) & 16383] - fRec88[1];
			fRec88[0] = fRec88[1] + fSlow5 * fTemp71;
			float fRec89 = fRec88[1] + fSlow4 * fTemp71;
			float fTemp72 = fSlow20 * fRec89;
			float fTemp73 = fTemp6 - 0.6f * fRec94[1];
			fVec36[IOTA0 & 2047] = fTemp73;
			fRec94[0] = fConst204 * fVec36[(IOTA0 - iConst203) & 2047] + fConst202 * fVec36[(IOTA0 - iConst200) & 2047];
			float fRec95 = 0.6f * fTemp73;
			float fTemp74 = fRec94[1] + fRec95 + fRec7[1];
			fVec37[IOTA0 & 8191] = fTemp74;
			float fTemp75 = fConst211 * fVec37[(IOTA0 - iConst210) & 8191] + fConst209 * fVec37[(IOTA0 - iConst207) & 8191] - fRec92[1];
			fRec92[0] = fRec92[1] + fSlow5 * fTemp75;
			float fRec93 = fRec92[1] + fSlow4 * fTemp75;
			float fTemp76 = fSlow21 * fRec93;
			float fTemp77 = fTemp6 - 0.6f * fRec98[1];
			fVec38[IOTA0 & 4095] = fTemp77;
			fRec98[0] = fConst218 * fVec38[(IOTA0 - iConst217) & 4095] + fConst216 * fVec38[(IOTA0 - iConst214) & 4095];
			float fRec99 = 0.6f * fTemp77;
			float fTemp78 = fRec98[1] + fRec99 + fRec15[1];
			fVec39[IOTA0 & 32767] = fTemp78;
			float fTemp79 = fConst225 * fVec39[(IOTA0 - iConst224) & 32767] + fConst223 * fVec39[(IOTA0 - iConst221) & 32767] - fRec96[1];
			fRec96[0] = fRec96[1] + fSlow5 * fTemp79;
			float fRec97 = fRec96[1] + fSlow4 * fTemp79;
			float fTemp80 = fSlow22 * fRec97;
			fRec0[0] = 0.25f * (fTemp80 + fTemp76 + fTemp72 + fTemp68 + fTemp64 + fTemp60 + fTemp56 + fTemp52 + fTemp10);
			fRec1[0] = 0.25f * (fTemp52 - (fTemp80 + fTemp76 + fTemp72 + fTemp64 + fTemp10 + fTemp56 + fTemp60 + fTemp68));
			float fTemp81 = fTemp51 + fTemp21 + fTemp43 + fTemp47;
			fRec2[0] = 0.25f * (fTemp64 + fTemp60 + fTemp56 + fTemp39 + fTemp10 - (fTemp80 + fTemp76 + fTemp72 + fTemp81 + fTemp68));
			fRec3[0] = 0.25f * (fTemp80 + fTemp76 + fTemp72 + fTemp39 + fTemp68 - (fTemp64 + fTemp60 + fTemp56 + fTemp81 + fTemp10));
			float fTemp82 = fTemp25 + fTemp38;
			float fTemp83 = fTemp51 + fTemp82 + fTemp47;
			float fTemp84 = fTemp43 + fTemp34 + fTemp21;
			fRec4[0] = 0.25f * (fTemp72 + fTemp68 + fTemp56 + fTemp10 + fTemp84 - (fTemp80 + fTemp76 + fTemp64 + fTemp60 + fTemp83));
			fRec5[0] = 0.25f * (fTemp80 + fTemp76 + fTemp64 + fTemp60 + fTemp84 - (fTemp72 + fTemp68 + fTemp56 + fTemp10 + fTemp83));
			float fTemp85 = fTemp43 + fTemp82 + fTemp21;
			float fTemp86 = fTemp51 + fTemp34 + fTemp47;
			fRec6[0] = 0.25f * (fTemp80 + fTemp76 + fTemp56 + fTemp10 + fTemp86 - (fTemp72 + fTemp68 + fTemp64 + fTemp60 + fTemp85));
			fRec7[0] = 0.25f * (fTemp72 + fTemp68 + fTemp64 + fTemp60 + fTemp86 - (fTemp80 + fTemp76 + fTemp56 + fTemp10 + fTemp85));
			float fTemp87 = fTemp29 + fTemp38;
			float fTemp88 = fTemp51 + fTemp43 + fTemp87;
			float fTemp89 = fTemp33 + fTemp25;
			float fTemp90 = fTemp47 + fTemp21 + fTemp89;
			fRec8[0] = 0.25f * (fTemp76 + fTemp68 + fTemp60 + fTemp10 + fTemp90 - (fTemp80 + fTemp72 + fTemp64 + fTemp56 + fTemp88));
			fRec9[0] = 0.25f * (fTemp80 + fTemp72 + fTemp64 + fTemp56 + fTemp90 - (fTemp76 + fTemp68 + fTemp60 + fTemp10 + fTemp88));
			float fTemp91 = fTemp47 + fTemp21 + fTemp87;
			float fTemp92 = fTemp51 + fTemp43 + fTemp89;
			fRec10[0] = 0.25f * (fTemp80 + fTemp72 + fTemp60 + fTemp10 + fTemp92 - (fTemp76 + fTemp68 + fTemp64 + fTemp56 + fTemp91));
			fRec11[0] = 0.25f * (fTemp76 + fTemp68 + fTemp64 + fTemp56 + fTemp92 - (fTemp80 + fTemp72 + fTemp60 + fTemp10 + fTemp91));
			float fTemp93 = fTemp29 + fTemp25;
			float fTemp94 = fTemp47 + fTemp43 + fTemp93;
			float fTemp95 = fTemp33 + fTemp38;
			float fTemp96 = fTemp51 + fTemp21 + fTemp95;
			fRec12[0] = 0.25f * (fTemp80 + fTemp68 + fTemp64 + fTemp10 + fTemp96 - (fTemp76 + fTemp72 + fTemp60 + fTemp56 + fTemp94));
			fRec13[0] = 0.25f * (fTemp76 + fTemp72 + fTemp60 + fTemp56 + fTemp96 - (fTemp80 + fTemp68 + fTemp64 + fTemp10 + fTemp94));
			float fTemp97 = fTemp51 + fTemp21 + fTemp93;
			float fTemp98 = fTemp47 + fTemp43 + fTemp95;
			fRec14[0] = 0.25f * (fTemp76 + fTemp72 + fTemp64 + fTemp10 + fTemp98 - (fTemp80 + fTemp68 + fTemp60 + fTemp56 + fTemp97));
			fRec15[0] = 0.25f * (fTemp80 + fTemp68 + fTemp60 + fTemp56 + fTemp98 - (fTemp76 + fTemp72 + fTemp64 + fTemp10 + fTemp97));
			output0[i0] = FAUSTFLOAT(fTemp11 + fSlow23 * (fRec0[0] + fRec2[0] + fRec4[0] + fRec6[0] + fRec8[0] + fRec10[0] + fRec12[0] + fRec14[0]));
			output1[i0] = FAUSTFLOAT(fTemp0 + fSlow23 * (fRec1[0] + fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0] + fRec11[0] + fRec13[0] + fRec15[0]));
			fRec28[1] = fRec28[0];
			IOTA0 = IOTA0 + 1;
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec22[1] = fRec22[0];
			fRec20[1] = fRec20[0];
			fRec18[1] = fRec18[0];
			fRec16[1] = fRec16[0];
			fRec42[1] = fRec42[0];
			fRec40[1] = fRec40[0];
			fRec38[1] = fRec38[0];
			fRec36[1] = fRec36[0];
			fRec34[1] = fRec34[0];
			fRec32[1] = fRec32[0];
			fRec30[1] = fRec30[0];
			fRec46[1] = fRec46[0];
			fRec44[1] = fRec44[0];
			fRec50[1] = fRec50[0];
			fRec48[1] = fRec48[0];
			fRec54[1] = fRec54[0];
			fRec52[1] = fRec52[0];
			fRec58[1] = fRec58[0];
			fRec56[1] = fRec56[0];
			fRec62[1] = fRec62[0];
			fRec60[1] = fRec60[0];
			fRec66[1] = fRec66[0];
			fRec64[1] = fRec64[0];
			fRec70[1] = fRec70[0];
			fRec68[1] = fRec68[0];
			fRec74[1] = fRec74[0];
			fRec72[1] = fRec72[0];
			fRec78[1] = fRec78[0];
			fRec76[1] = fRec76[0];
			fRec82[1] = fRec82[0];
			fRec80[1] = fRec80[0];
			fRec86[1] = fRec86[0];
			fRec84[1] = fRec84[0];
			fRec90[1] = fRec90[0];
			fRec88[1] = fRec88[0];
			fRec94[1] = fRec94[0];
			fRec92[1] = fRec92[0];
			fRec98[1] = fRec98[0];
			fRec96[1] = fRec96[0];
			fRec0[1] = fRec0[0];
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
		}
	}
};
dsp* makeFr_plate()    { return new Fr_plate(); }

/* link with : "" */
class Fr_shim : public dsp {
 private:
	int IOTA0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec16[2];
	float fConst2;
	float fConst4;
	float fConst5;
	float fRec14[2];
	FAUSTFLOAT fHslider1;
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
	float fConst21;
	float fConst22;
	float fRec10[2];
	FAUSTFLOAT fHslider2;
	float fRec21[2];
	float fVec2[1024];
	int iConst25;
	float fConst27;
	int iConst28;
	float fConst29;
	float fRec19[2];
	float fVec3[8192];
	int iConst32;
	float fConst34;
	int iConst35;
	float fConst36;
	float fRec17[2];
	float fVec4[1024];
	int iConst39;
	float fConst41;
	int iConst42;
	float fConst43;
	float fRec25[2];
	float fVec5[16384];
	int iConst46;
	float fConst48;
	int iConst49;
	float fConst50;
	float fRec23[2];
	float fVec6[256];
	int iConst53;
	float fConst55;
	int iConst56;
	float fConst57;
	float fRec29[2];
	float fVec7[8192];
	int iConst60;
	float fConst62;
	int iConst63;
	float fConst64;
	float fRec27[2];
	float fVec8[2048];
	int iConst67;
	float fConst69;
	int iConst70;
	float fConst71;
	float fRec33[2];
	float fVec9[16384];
	int iConst74;
	float fConst76;
	int iConst77;
	float fConst78;
	float fRec31[2];
	float fVec10[2048];
	int iConst81;
	float fConst83;
	int iConst84;
	float fConst85;
	float fRec37[2];
	float fVec11[16384];
	int iConst88;
	float fConst90;
	int iConst91;
	float fConst92;
	float fRec35[2];
	float fVec12[1024];
	int iConst95;
	float fConst97;
	int iConst98;
	float fConst99;
	float fRec41[2];
	float fVec13[16384];
	int iConst102;
	float fConst104;
	int iConst105;
	float fConst106;
	float fRec39[2];
	float fVec14[2048];
	int iConst109;
	float fConst111;
	int iConst112;
	float fConst113;
	float fRec45[2];
	float fVec15[32768];
	int iConst116;
	float fConst118;
	int iConst119;
	float fConst120;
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
	Fr_shim() {}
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
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(15707.963f / fConst0, 1.5676547f)));
		fConst4 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = 2.0f * fConst4;
		float fConst6 = std::max<float>(0.0f, 0.001875f * fConst0 + -1.0f);
		int iConst7 = int(std::min<float>(4097.0f, fConst6));
		iConst8 = std::min<int>(4097, std::max<int>(0, iConst7 + 1));
		float fConst9 = std::floor(fConst6);
		fConst10 = fConst6 - fConst9;
		iConst11 = std::min<int>(4097, std::max<int>(0, iConst7));
		fConst12 = fConst9 + (1.0f - fConst6);
		float fConst13 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.03414197f * fConst0));
		int iConst14 = int(std::min<float>(65537.0f, fConst13));
		iConst15 = std::min<int>(65537, std::max<int>(0, iConst14 + 1));
		float fConst16 = std::floor(fConst13);
		fConst17 = fConst13 - fConst16;
		iConst18 = std::min<int>(65537, std::max<int>(0, iConst14));
		fConst19 = fConst16 + (1.0f - fConst13);
		float fConst20 = std::tan(std::max<float>(0.0f, std::min<float>(17278.76f / fConst0, 1.5676547f)));
		fConst21 = fConst20 * std::min<float>(3.4028235e+38f, 1.0f / (fConst20 + 1.0f));
		fConst22 = 2.0f * fConst21;
		float fConst23 = std::max<float>(0.0f, 0.0029791666f * fConst0 + -1.0f);
		int iConst24 = int(std::min<float>(4097.0f, fConst23));
		iConst25 = std::min<int>(4097, std::max<int>(0, iConst24 + 1));
		float fConst26 = std::floor(fConst23);
		fConst27 = fConst23 - fConst26;
		iConst28 = std::min<int>(4097, std::max<int>(0, iConst24));
		fConst29 = fConst26 + (1.0f - fConst23);
		float fConst30 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.039496657f * fConst0));
		int iConst31 = int(std::min<float>(65537.0f, fConst30));
		iConst32 = std::min<int>(65537, std::max<int>(0, iConst31 + 1));
		float fConst33 = std::floor(fConst30);
		fConst34 = fConst30 - fConst33;
		iConst35 = std::min<int>(65537, std::max<int>(0, iConst31));
		fConst36 = fConst33 + (1.0f - fConst30);
		float fConst37 = std::max<float>(0.0f, 0.0051875f * fConst0 + -1.0f);
		int iConst38 = int(std::min<float>(4097.0f, fConst37));
		iConst39 = std::min<int>(4097, std::max<int>(0, iConst38 + 1));
		float fConst40 = std::floor(fConst37);
		fConst41 = fConst37 - fConst40;
		iConst42 = std::min<int>(4097, std::max<int>(0, iConst38));
		fConst43 = fConst40 + (1.0f - fConst37);
		float fConst44 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.054447073f * fConst0));
		int iConst45 = int(std::min<float>(65537.0f, fConst44));
		iConst46 = std::min<int>(65537, std::max<int>(0, iConst45 + 1));
		float fConst47 = std::floor(fConst44);
		fConst48 = fConst44 - fConst47;
		iConst49 = std::min<int>(65537, std::max<int>(0, iConst45));
		fConst50 = fConst47 + (1.0f - fConst44);
		float fConst51 = std::max<float>(0.0f, 0.00077083334f * fConst0 + -1.0f);
		int iConst52 = int(std::min<float>(4097.0f, fConst51));
		iConst53 = std::min<int>(4097, std::max<int>(0, iConst52 + 1));
		float fConst54 = std::floor(fConst51);
		fConst55 = fConst51 - fConst54;
		iConst56 = std::min<int>(4097, std::max<int>(0, iConst52));
		fConst57 = fConst54 + (1.0f - fConst51);
		float fConst58 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.02865f * fConst0));
		int iConst59 = int(std::min<float>(65537.0f, fConst58));
		iConst60 = std::min<int>(65537, std::max<int>(0, iConst59 + 1));
		float fConst61 = std::floor(fConst58);
		fConst62 = fConst58 - fConst61;
		iConst63 = std::min<int>(65537, std::max<int>(0, iConst59));
		fConst64 = fConst61 + (1.0f - fConst58);
		float fConst65 = std::max<float>(0.0f, 0.0073958333f * fConst0 + -1.0f);
		int iConst66 = int(std::min<float>(4097.0f, fConst65));
		iConst67 = std::min<int>(4097, std::max<int>(0, iConst66 + 1));
		float fConst68 = std::floor(fConst65);
		fConst69 = fConst65 - fConst68;
		iConst70 = std::min<int>(4097, std::max<int>(0, iConst66));
		fConst71 = fConst68 + (1.0f - fConst65);
		float fConst72 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.075052924f * fConst0));
		int iConst73 = int(std::min<float>(65537.0f, fConst72));
		iConst74 = std::min<int>(65537, std::max<int>(0, iConst73 + 1));
		float fConst75 = std::floor(fConst72);
		fConst76 = fConst72 - fConst75;
		iConst77 = std::min<int>(65537, std::max<int>(0, iConst73));
		fConst78 = fConst75 + (1.0f - fConst72);
		float fConst79 = std::max<float>(0.0f, 0.0062916665f * fConst0 + -1.0f);
		int iConst80 = int(std::min<float>(4097.0f, fConst79));
		iConst81 = std::min<int>(4097, std::max<int>(0, iConst80 + 1));
		float fConst82 = std::floor(fConst79);
		fConst83 = fConst79 - fConst82;
		iConst84 = std::min<int>(4097, std::max<int>(0, iConst80));
		fConst85 = fConst82 + (1.0f - fConst79);
		float fConst86 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.06298323f * fConst0));
		int iConst87 = int(std::min<float>(65537.0f, fConst86));
		iConst88 = std::min<int>(65537, std::max<int>(0, iConst87 + 1));
		float fConst89 = std::floor(fConst86);
		fConst90 = fConst86 - fConst89;
		iConst91 = std::min<int>(65537, std::max<int>(0, iConst87));
		fConst92 = fConst89 + (1.0f - fConst86);
		float fConst93 = std::max<float>(0.0f, 0.0040833335f * fConst0 + -1.0f);
		int iConst94 = int(std::min<float>(4097.0f, fConst93));
		iConst95 = std::min<int>(4097, std::max<int>(0, iConst94 + 1));
		float fConst96 = std::floor(fConst93);
		fConst97 = fConst93 - fConst96;
		iConst98 = std::min<int>(4097, std::max<int>(0, iConst94));
		fConst99 = fConst96 + (1.0f - fConst93);
		float fConst100 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.047061816f * fConst0));
		int iConst101 = int(std::min<float>(65537.0f, fConst100));
		iConst102 = std::min<int>(65537, std::max<int>(0, iConst101 + 1));
		float fConst103 = std::floor(fConst100);
		fConst104 = fConst100 - fConst103;
		iConst105 = std::min<int>(65537, std::max<int>(0, iConst101));
		fConst106 = fConst103 + (1.0f - fConst100);
		float fConst107 = std::max<float>(0.0f, 0.0085f * fConst0 + -1.0f);
		int iConst108 = int(std::min<float>(4097.0f, fConst107));
		iConst109 = std::min<int>(4097, std::max<int>(0, iConst108 + 1));
		float fConst110 = std::floor(fConst107);
		fConst111 = fConst107 - fConst110;
		iConst112 = std::min<int>(4097, std::max<int>(0, iConst108));
		fConst113 = fConst110 + (1.0f - fConst107);
		float fConst114 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.086826526f * fConst0));
		int iConst115 = int(std::min<float>(65537.0f, fConst114));
		iConst116 = std::min<int>(65537, std::max<int>(0, iConst115 + 1));
		float fConst117 = std::floor(fConst114);
		fConst118 = fConst114 - fConst117;
		iConst119 = std::min<int>(65537, std::max<int>(0, iConst115));
		fConst120 = fConst117 + (1.0f - fConst114);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(12.0f);
		fHslider1 = FAUSTFLOAT(0.45f);
		fHslider2 = FAUSTFLOAT(3.0f);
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
		for (int l9 = 0; l9 < 8192; l9 = l9 + 1) {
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
		for (int l21 = 0; l21 < 16384; l21 = l21 + 1) {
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
	virtual Fr_shim* clone() {
		return new Fr_shim();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider2, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.6f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0094f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Interval", &fHslider0, FAUSTFLOAT(12.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Shimmer", &fHslider1, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0008f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(2.0f, 0.083333336f * float(fHslider0));
		float fSlow1 = 0.35f * float(fHslider1);
		float fSlow2 = float(fHslider2);
		float fSlow3 = std::pow(0.001f, 0.03414197f / fSlow2);
		float fSlow4 = std::pow(0.001f, 0.039496657f / fSlow2);
		float fSlow5 = std::pow(0.001f, 0.054447073f / fSlow2);
		float fSlow6 = std::pow(0.001f, 0.02865f / fSlow2);
		float fSlow7 = std::pow(0.001f, 0.075052924f / fSlow2);
		float fSlow8 = std::pow(0.001f, 0.06298323f / fSlow2);
		float fSlow9 = std::pow(0.001f, 0.047061816f / fSlow2);
		float fSlow10 = std::pow(0.001f, 0.086826526f / fSlow2);
		float fSlow11 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec16[0] = std::fmod(fConst1 + (fRec16[1] + 1.0f - fSlow0), fConst1);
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
			float fRec15 = fRec14[1] + fConst4 * fTemp16;
			float fTemp17 = float(input1[i0]);
			float fTemp18 = fTemp17 + tanhf(fSlow1 * fRec15);
			float fTemp19 = fTemp18 - 0.6f * fRec12[1];
			fVec0[IOTA0 & 511] = fTemp19;
			fRec12[0] = fConst12 * fVec0[(IOTA0 - iConst11) & 511] + fConst10 * fVec0[(IOTA0 - iConst8) & 511];
			float fRec13 = 0.6f * fTemp19;
			float fTemp20 = fRec12[1] + fRec13 + fRec3[1];
			fVec1[IOTA0 & 8191] = fTemp20;
			float fTemp21 = fConst19 * fVec1[(IOTA0 - iConst18) & 8191] + fConst17 * fVec1[(IOTA0 - iConst15) & 8191] - fRec10[1];
			fRec10[0] = fRec10[1] + fConst22 * fTemp21;
			float fRec11 = fRec10[1] + fConst21 * fTemp21;
			float fTemp22 = fSlow3 * fRec11;
			float fTemp23 = (fRec0[(IOTA0 - iTemp14) & 131071] * fTemp15 + fTemp13 * fRec0[(IOTA0 - iTemp11) & 131071]) * fTemp7 + (fRec0[(IOTA0 - iTemp5) & 131071] * fTemp6 + fTemp4 * fRec0[(IOTA0 - iTemp2) & 131071]) * fTemp8 - fRec21[1];
			fRec21[0] = fRec21[1] + fConst5 * fTemp23;
			float fRec22 = fRec21[1] + fConst4 * fTemp23;
			float fTemp24 = float(input0[i0]);
			float fTemp25 = fTemp24 + tanhf(fSlow1 * fRec22);
			float fTemp26 = fTemp25 - 0.6f * fRec19[1];
			fVec2[IOTA0 & 1023] = fTemp26;
			fRec19[0] = fConst29 * fVec2[(IOTA0 - iConst28) & 1023] + fConst27 * fVec2[(IOTA0 - iConst25) & 1023];
			float fRec20 = 0.6f * fTemp26;
			float fTemp27 = fRec19[1] + fRec20 + fRec4[1];
			fVec3[IOTA0 & 8191] = fTemp27;
			float fTemp28 = fConst36 * fVec3[(IOTA0 - iConst35) & 8191] + fConst34 * fVec3[(IOTA0 - iConst32) & 8191] - fRec17[1];
			fRec17[0] = fRec17[1] + fConst22 * fTemp28;
			float fRec18 = fRec17[1] + fConst21 * fTemp28;
			float fTemp29 = fSlow4 * fRec18;
			float fTemp30 = fTemp25 - 0.6f * fRec25[1];
			fVec4[IOTA0 & 1023] = fTemp30;
			fRec25[0] = fConst43 * fVec4[(IOTA0 - iConst42) & 1023] + fConst41 * fVec4[(IOTA0 - iConst39) & 1023];
			float fRec26 = 0.6f * fTemp30;
			float fTemp31 = fRec25[1] + fRec26 + fRec6[1];
			fVec5[IOTA0 & 16383] = fTemp31;
			float fTemp32 = fConst50 * fVec5[(IOTA0 - iConst49) & 16383] + fConst48 * fVec5[(IOTA0 - iConst46) & 16383] - fRec23[1];
			fRec23[0] = fRec23[1] + fConst22 * fTemp32;
			float fRec24 = fRec23[1] + fConst21 * fTemp32;
			float fTemp33 = fSlow5 * fRec24;
			float fTemp34 = fTemp25 - 0.6f * fRec29[1];
			fVec6[IOTA0 & 255] = fTemp34;
			fRec29[0] = fConst57 * fVec6[(IOTA0 - iConst56) & 255] + fConst55 * fVec6[(IOTA0 - iConst53) & 255];
			float fRec30 = 0.6f * fTemp34;
			float fTemp35 = fRec29[1] + fRec30 + fRec2[1];
			fVec7[IOTA0 & 8191] = fTemp35;
			float fTemp36 = fConst64 * fVec7[(IOTA0 - iConst63) & 8191] + fConst62 * fVec7[(IOTA0 - iConst60) & 8191] - fRec27[1];
			fRec27[0] = fRec27[1] + fConst22 * fTemp36;
			float fRec28 = fRec27[1] + fConst21 * fTemp36;
			float fTemp37 = fSlow6 * fRec28;
			float fTemp38 = fTemp37 + fTemp33;
			float fTemp39 = fTemp25 - 0.6f * fRec33[1];
			fVec8[IOTA0 & 2047] = fTemp39;
			fRec33[0] = fConst71 * fVec8[(IOTA0 - iConst70) & 2047] + fConst69 * fVec8[(IOTA0 - iConst67) & 2047];
			float fRec34 = 0.6f * fTemp39;
			float fTemp40 = fRec33[1] + fRec34 + fRec8[1];
			fVec9[IOTA0 & 16383] = fTemp40;
			float fTemp41 = fConst78 * fVec9[(IOTA0 - iConst77) & 16383] + fConst76 * fVec9[(IOTA0 - iConst74) & 16383] - fRec31[1];
			fRec31[0] = fRec31[1] + fConst22 * fTemp41;
			float fRec32 = fRec31[1] + fConst21 * fTemp41;
			float fTemp42 = fSlow7 * fRec32;
			float fTemp43 = fTemp42 + fTemp38 + fTemp29;
			float fTemp44 = fTemp18 - 0.6f * fRec37[1];
			fVec10[IOTA0 & 2047] = fTemp44;
			fRec37[0] = fConst85 * fVec10[(IOTA0 - iConst84) & 2047] + fConst83 * fVec10[(IOTA0 - iConst81) & 2047];
			float fRec38 = 0.6f * fTemp44;
			float fTemp45 = fRec37[1] + fRec38 + fRec7[1];
			fVec11[IOTA0 & 16383] = fTemp45;
			float fTemp46 = fConst92 * fVec11[(IOTA0 - iConst91) & 16383] + fConst90 * fVec11[(IOTA0 - iConst88) & 16383] - fRec35[1];
			fRec35[0] = fRec35[1] + fConst22 * fTemp46;
			float fRec36 = fRec35[1] + fConst21 * fTemp46;
			float fTemp47 = fSlow8 * fRec36;
			float fTemp48 = fTemp18 - 0.6f * fRec41[1];
			fVec12[IOTA0 & 1023] = fTemp48;
			fRec41[0] = fConst99 * fVec12[(IOTA0 - iConst98) & 1023] + fConst97 * fVec12[(IOTA0 - iConst95) & 1023];
			float fRec42 = 0.6f * fTemp48;
			float fTemp49 = fRec41[1] + fRec42 + fRec5[1];
			fVec13[IOTA0 & 16383] = fTemp49;
			float fTemp50 = fConst106 * fVec13[(IOTA0 - iConst105) & 16383] + fConst104 * fVec13[(IOTA0 - iConst102) & 16383] - fRec39[1];
			fRec39[0] = fRec39[1] + fConst22 * fTemp50;
			float fRec40 = fRec39[1] + fConst21 * fTemp50;
			float fTemp51 = fSlow9 * fRec40;
			float fTemp52 = fTemp18 - 0.6f * fRec45[1];
			fVec14[IOTA0 & 2047] = fTemp52;
			fRec45[0] = fConst113 * fVec14[(IOTA0 - iConst112) & 2047] + fConst111 * fVec14[(IOTA0 - iConst109) & 2047];
			float fRec46 = 0.6f * fTemp52;
			float fTemp53 = fRec45[1] + fRec46 + fRec9[1];
			fVec15[IOTA0 & 32767] = fTemp53;
			float fTemp54 = fConst120 * fVec15[(IOTA0 - iConst119) & 32767] + fConst118 * fVec15[(IOTA0 - iConst116) & 32767] - fRec43[1];
			fRec43[0] = fRec43[1] + fConst22 * fTemp54;
			float fRec44 = fRec43[1] + fConst21 * fTemp54;
			float fTemp55 = fSlow10 * fRec44;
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
			output0[i0] = FAUSTFLOAT(fTemp24 + fSlow11 * fRec0[IOTA0 & 131071]);
			output1[i0] = FAUSTFLOAT(fTemp17 + fSlow11 * fRec1[IOTA0 & 131071]);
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
dsp* makeFr_shim()    { return new Fr_shim(); }

class Fr_swellSIG0 {
  private:
	int iVec3[2];
	int iRec22[2];
  public:
	int getNumInputsFr_swellSIG0() {
		return 0;
	}
	int getNumOutputsFr_swellSIG0() {
		return 1;
	}
	void instanceInitFr_swellSIG0(int sample_rate) {
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iVec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec22[l7] = 0;
		}
	}
	void fillFr_swellSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec3[0] = 1;
			iRec22[0] = (iVec3[1] + iRec22[1]) % 65536;
			table[i1] = std::cos(9.58738e-05f * float(iRec22[0]));
			iVec3[1] = iVec3[0];
			iRec22[1] = iRec22[0];
		}
	}
};
static Fr_swellSIG0* newFr_swellSIG0() { return (Fr_swellSIG0*)new Fr_swellSIG0(); }
static void deleteFr_swellSIG0(Fr_swellSIG0* dsp) { delete dsp; }
class Fr_swellSIG1 {
  private:
	int iVec4[2];
	int iRec25[2];
  public:
	int getNumInputsFr_swellSIG1() {
		return 0;
	}
	int getNumOutputsFr_swellSIG1() {
		return 1;
	}
	void instanceInitFr_swellSIG1(int sample_rate) {
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iVec4[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec25[l11] = 0;
		}
	}
	void fillFr_swellSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec4[0] = 1;
			iRec25[0] = (iVec4[1] + iRec25[1]) % 65536;
			table[i2] = std::sin(9.58738e-05f * float(iRec25[0]));
			iVec4[1] = iVec4[0];
			iRec25[1] = iRec25[0];
		}
	}
};
static Fr_swellSIG1* newFr_swellSIG1() { return (Fr_swellSIG1*)new Fr_swellSIG1(); }
static void deleteFr_swellSIG1(Fr_swellSIG1* dsp) { delete dsp; }
static float ftbl0Fr_swellSIG0[65536];
static float ftbl1Fr_swellSIG1[65536];
class Fr_swell : public dsp {
 private:
	int iVec0[2];
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec21[2];
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fConst4;
	float fRec20[2];
	int IOTA0;
	float fVec1[512];
	int iConst7;
	float fConst9;
	int iConst10;
	float fConst11;
	float fRec18[2];
	float fVec2[16384];
	int iConst15;
	int iConst16;
	int iRec23[2];
	int iRec24[2];
	float fConst17;
	float fConst19;
	float fConst20;
	float fRec16[2];
	FAUSTFLOAT fHslider1;
	float fRec31[2];
	float fRec30[2];
	float fVec5[1024];
	int iConst23;
	float fConst25;
	int iConst26;
	float fConst27;
	float fRec28[2];
	float fVec6[16384];
	int iConst31;
	int iConst32;
	int iRec32[2];
	int iRec33[2];
	float fConst33;
	float fRec26[2];
	float fVec7[1024];
	int iConst36;
	float fConst38;
	int iConst39;
	float fConst40;
	float fRec36[2];
	float fVec8[16384];
	int iConst44;
	int iConst45;
	int iRec38[2];
	int iRec39[2];
	float fConst46;
	float fRec34[2];
	float fVec9[2048];
	int iConst49;
	float fConst51;
	int iConst52;
	float fConst53;
	float fRec42[2];
	float fVec10[32768];
	int iConst57;
	int iConst58;
	int iRec44[2];
	int iRec45[2];
	float fConst59;
	float fRec40[2];
	float fVec11[256];
	int iConst62;
	float fConst64;
	int iConst65;
	float fConst66;
	float fRec48[2];
	float fVec12[8192];
	int iConst70;
	int iConst71;
	int iRec50[2];
	int iRec51[2];
	float fConst72;
	float fRec46[2];
	float fVec13[4096];
	int iConst75;
	float fConst77;
	int iConst78;
	float fConst79;
	float fRec54[2];
	float fVec14[65536];
	int iConst83;
	int iConst84;
	int iRec56[2];
	int iRec57[2];
	float fConst85;
	float fRec52[2];
	float fVec15[2048];
	int iConst88;
	float fConst90;
	int iConst91;
	float fConst92;
	float fRec60[2];
	float fVec16[65536];
	int iConst96;
	int iConst97;
	int iRec62[2];
	int iRec63[2];
	float fConst98;
	float fRec58[2];
	float fVec17[2048];
	int iConst101;
	float fConst103;
	int iConst104;
	float fConst105;
	float fRec66[2];
	float fVec18[32768];
	int iConst109;
	int iConst110;
	int iRec68[2];
	int iRec69[2];
	float fConst111;
	float fRec64[2];
	float fVec19[4096];
	int iConst114;
	float fConst116;
	int iConst117;
	float fConst118;
	float fRec72[2];
	float fVec20[65536];
	int iConst122;
	int iConst123;
	int iRec74[2];
	int iRec75[2];
	float fConst124;
	float fRec70[2];
	float fVec21[2048];
	int iConst127;
	float fConst129;
	int iConst130;
	float fConst131;
	float fRec78[2];
	float fVec22[32768];
	int iConst135;
	int iConst136;
	int iRec80[2];
	int iRec81[2];
	float fConst137;
	float fRec76[2];
	float fVec23[2048];
	int iConst140;
	float fConst142;
	int iConst143;
	float fConst144;
	float fRec84[2];
	float fVec24[16384];
	int iConst148;
	int iConst149;
	int iRec86[2];
	int iRec87[2];
	float fConst150;
	float fRec82[2];
	float fVec25[4096];
	int iConst153;
	float fConst155;
	int iConst156;
	float fConst157;
	float fRec90[2];
	float fVec26[65536];
	int iConst161;
	int iConst162;
	int iRec92[2];
	int iRec93[2];
	float fConst163;
	float fRec88[2];
	float fVec27[1024];
	int iConst166;
	float fConst168;
	int iConst169;
	float fConst170;
	float fRec96[2];
	float fVec28[16384];
	int iConst174;
	int iConst175;
	int iRec98[2];
	int iRec99[2];
	float fConst176;
	float fRec94[2];
	float fVec29[4096];
	int iConst179;
	float fConst181;
	int iConst182;
	float fConst183;
	float fRec102[2];
	float fVec30[65536];
	int iConst187;
	int iConst188;
	int iRec104[2];
	int iRec105[2];
	float fConst189;
	float fRec100[2];
	float fVec31[2048];
	int iConst192;
	float fConst194;
	int iConst195;
	float fConst196;
	float fRec108[2];
	float fVec32[32768];
	int iConst200;
	int iConst201;
	int iRec110[2];
	int iRec111[2];
	float fConst202;
	float fRec106[2];
	float fVec33[4096];
	int iConst205;
	float fConst207;
	int iConst208;
	float fConst209;
	float fRec114[2];
	float fVec34[65536];
	int iConst213;
	int iConst214;
	int iRec116[2];
	int iRec117[2];
	float fConst215;
	float fRec112[2];
	float fRec0[2];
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
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
 public:
	Fr_swell() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fr_swellSIG0* sig0 = newFr_swellSIG0();
		sig0->instanceInitFr_swellSIG0(sample_rate);
		sig0->fillFr_swellSIG0(65536, ftbl0Fr_swellSIG0);
		Fr_swellSIG1* sig1 = newFr_swellSIG1();
		sig1->instanceInitFr_swellSIG1(sample_rate);
		sig1->fillFr_swellSIG1(65536, ftbl1Fr_swellSIG1);
		deleteFr_swellSIG0(sig0);
		deleteFr_swellSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = std::exp(-(1e+01f / fConst0));
		fConst2 = std::exp(-(333.33334f / fConst0));
		fConst3 = std::exp(-(2e+01f / fConst0));
		fConst4 = 1.0f / fConst0;
		float fConst5 = std::max<float>(0.0f, 0.0018333333f * fConst0 + -1.0f);
		int iConst6 = int(std::min<float>(4097.0f, fConst5));
		iConst7 = std::min<int>(4097, std::max<int>(0, iConst6 + 1));
		float fConst8 = std::floor(fConst5);
		fConst9 = fConst5 - fConst8;
		iConst10 = std::min<int>(4097, std::max<int>(0, iConst6));
		fConst11 = fConst8 + (1.0f - fConst5);
		float fConst12 = 0.428f / fConst0;
		float fConst13 = 1.0737418e+09f * (fConst12 - std::rint(fConst12));
		float fConst14 = std::floor(fConst13);
		iConst15 = int(16777216.0f * (fConst13 - fConst14));
		iConst16 = int(fConst14);
		fConst17 = 0.045522626f * fConst0;
		float fConst18 = std::tan(std::max<float>(0.0f, std::min<float>(11938.052f / fConst0, 1.5676547f)));
		fConst19 = fConst18 * std::min<float>(3.4028235e+38f, 1.0f / (fConst18 + 1.0f));
		fConst20 = 2.0f * fConst19;
		float fConst21 = std::max<float>(0.0f, 0.0028125f * fConst0 + -1.0f);
		int iConst22 = int(std::min<float>(4097.0f, fConst21));
		iConst23 = std::min<int>(4097, std::max<int>(0, iConst22 + 1));
		float fConst24 = std::floor(fConst21);
		fConst25 = fConst21 - fConst24;
		iConst26 = std::min<int>(4097, std::max<int>(0, iConst22));
		fConst27 = fConst24 + (1.0f - fConst21);
		float fConst28 = 0.456f / fConst0;
		float fConst29 = 1.0737418e+09f * (fConst28 - std::rint(fConst28));
		float fConst30 = std::floor(fConst29);
		iConst31 = int(16777216.0f * (fConst29 - fConst30));
		iConst32 = int(fConst30);
		fConst33 = 0.05266221f * fConst0;
		float fConst34 = std::max<float>(0.0f, 0.0047708335f * fConst0 + -1.0f);
		int iConst35 = int(std::min<float>(4097.0f, fConst34));
		iConst36 = std::min<int>(4097, std::max<int>(0, iConst35 + 1));
		float fConst37 = std::floor(fConst34);
		fConst38 = fConst34 - fConst37;
		iConst39 = std::min<int>(4097, std::max<int>(0, iConst35));
		fConst40 = fConst37 + (1.0f - fConst34);
		float fConst41 = 0.512f / fConst0;
		float fConst42 = 1.0737418e+09f * (fConst41 - std::rint(fConst41));
		float fConst43 = std::floor(fConst42);
		iConst44 = int(16777216.0f * (fConst42 - fConst43));
		iConst45 = int(fConst43);
		fConst46 = 0.0725961f * fConst0;
		float fConst47 = std::max<float>(0.0f, 0.0086875f * fConst0 + -1.0f);
		int iConst48 = int(std::min<float>(4097.0f, fConst47));
		iConst49 = std::min<int>(4097, std::max<int>(0, iConst48 + 1));
		float fConst50 = std::floor(fConst47);
		fConst51 = fConst47 - fConst50;
		iConst52 = std::min<int>(4097, std::max<int>(0, iConst48));
		fConst53 = fConst50 + (1.0f - fConst47);
		float fConst54 = 0.624f / fConst0;
		float fConst55 = 1.0737418e+09f * (fConst54 - std::rint(fConst54));
		float fConst56 = std::floor(fConst55);
		iConst57 = int(16777216.0f * (fConst55 - fConst56));
		iConst58 = int(fConst56);
		fConst59 = 0.1379363f * fConst0;
		float fConst60 = std::max<float>(0.0f, 0.0008541667f * fConst0 + -1.0f);
		int iConst61 = int(std::min<float>(4097.0f, fConst60));
		iConst62 = std::min<int>(4097, std::max<int>(0, iConst61 + 1));
		float fConst63 = std::floor(fConst60);
		fConst64 = fConst60 - fConst63;
		iConst65 = std::min<int>(4097, std::max<int>(0, iConst61));
		fConst66 = fConst63 + (1.0f - fConst60);
		float fConst67 = 0.4f / fConst0;
		float fConst68 = 1.0737418e+09f * (fConst67 - std::rint(fConst67));
		float fConst69 = std::floor(fConst68);
		iConst70 = int(16777216.0f * (fConst68 - fConst69));
		iConst71 = int(fConst69);
		fConst72 = 0.0382f * fConst0;
		float fConst73 = std::max<float>(0.0f, 0.012604167f * fConst0 + -1.0f);
		int iConst74 = int(std::min<float>(4097.0f, fConst73));
		iConst75 = std::min<int>(4097, std::max<int>(0, iConst74 + 1));
		float fConst76 = std::floor(fConst73);
		fConst77 = fConst73 - fConst76;
		iConst78 = std::min<int>(4097, std::max<int>(0, iConst74));
		fConst79 = fConst76 + (1.0f - fConst73);
		float fConst80 = 0.736f / fConst0;
		float fConst81 = 1.0737418e+09f * (fConst80 - std::rint(fConst80));
		float fConst82 = std::floor(fConst81);
		iConst83 = int(16777216.0f * (fConst81 - fConst82));
		iConst84 = int(fConst82);
		fConst85 = 0.25449553f * fConst0;
		float fConst86 = std::max<float>(0.0f, 0.010645834f * fConst0 + -1.0f);
		int iConst87 = int(std::min<float>(4097.0f, fConst86));
		iConst88 = std::min<int>(4097, std::max<int>(0, iConst87 + 1));
		float fConst89 = std::floor(fConst86);
		fConst90 = fConst86 - fConst89;
		iConst91 = std::min<int>(4097, std::max<int>(0, iConst87));
		fConst92 = fConst89 + (1.0f - fConst86);
		float fConst93 = 0.68f / fConst0;
		float fConst94 = 1.0737418e+09f * (fConst93 - std::rint(fConst93));
		float fConst95 = std::floor(fConst94);
		iConst96 = int(16777216.0f * (fConst94 - fConst95));
		iConst97 = int(fConst95);
		fConst98 = 0.1846124f * fConst0;
		float fConst99 = std::max<float>(0.0f, 0.0067291665f * fConst0 + -1.0f);
		int iConst100 = int(std::min<float>(4097.0f, fConst99));
		iConst101 = std::min<int>(4097, std::max<int>(0, iConst100 + 1));
		float fConst102 = std::floor(fConst99);
		fConst103 = fConst99 - fConst102;
		iConst104 = std::min<int>(4097, std::max<int>(0, iConst100));
		fConst105 = fConst102 + (1.0f - fConst99);
		float fConst106 = 0.568f / fConst0;
		float fConst107 = 1.0737418e+09f * (fConst106 - std::rint(fConst106));
		float fConst108 = std::floor(fConst107);
		iConst109 = int(16777216.0f * (fConst107 - fConst108));
		iConst110 = int(fConst108);
		fConst111 = 0.100070566f * fConst0;
		float fConst112 = std::max<float>(0.0f, 0.0145625f * fConst0 + -1.0f);
		int iConst113 = int(std::min<float>(4097.0f, fConst112));
		iConst114 = std::min<int>(4097, std::max<int>(0, iConst113 + 1));
		float fConst115 = std::floor(fConst112);
		fConst116 = fConst112 - fConst115;
		iConst117 = std::min<int>(4097, std::max<int>(0, iConst113));
		fConst118 = fConst115 + (1.0f - fConst112);
		float fConst119 = 0.792f / fConst0;
		float fConst120 = 1.0737418e+09f * (fConst119 - std::rint(fConst119));
		float fConst121 = std::floor(fConst120);
		iConst122 = int(16777216.0f * (fConst120 - fConst121));
		iConst123 = int(fConst121);
		fConst124 = 0.35081506f * fConst0;
		float fConst125 = std::max<float>(0.0f, 0.009666666f * fConst0 + -1.0f);
		int iConst126 = int(std::min<float>(4097.0f, fConst125));
		iConst127 = std::min<int>(4097, std::max<int>(0, iConst126 + 1));
		float fConst128 = std::floor(fConst125);
		fConst129 = fConst125 - fConst128;
		iConst130 = std::min<int>(4097, std::max<int>(0, iConst126));
		fConst131 = fConst128 + (1.0f - fConst125);
		float fConst132 = 0.652f / fConst0;
		float fConst133 = 1.0737418e+09f * (fConst132 - std::rint(fConst132));
		float fConst134 = std::floor(fConst133);
		iConst135 = int(16777216.0f * (fConst133 - fConst134));
		iConst136 = int(fConst134);
		fConst137 = 0.15958692f * fConst0;
		float fConst138 = std::max<float>(0.0f, 0.00575f * fConst0 + -1.0f);
		int iConst139 = int(std::min<float>(4097.0f, fConst138));
		iConst140 = std::min<int>(4097, std::max<int>(0, iConst139 + 1));
		float fConst141 = std::floor(fConst138);
		fConst142 = fConst138 - fConst141;
		iConst143 = std::min<int>(4097, std::max<int>(0, iConst139));
		fConst144 = fConst141 + (1.0f - fConst138);
		float fConst145 = 0.54f / fConst0;
		float fConst146 = 1.0737418e+09f * (fConst145 - std::rint(fConst145));
		float fConst147 = std::floor(fConst146);
		iConst148 = int(16777216.0f * (fConst146 - fConst147));
		iConst149 = int(fConst147);
		fConst150 = 0.08397765f * fConst0;
		float fConst151 = std::max<float>(0.0f, 0.013583333f * fConst0 + -1.0f);
		int iConst152 = int(std::min<float>(4097.0f, fConst151));
		iConst153 = std::min<int>(4097, std::max<int>(0, iConst152 + 1));
		float fConst154 = std::floor(fConst151);
		fConst155 = fConst151 - fConst154;
		iConst156 = std::min<int>(4097, std::max<int>(0, iConst152));
		fConst157 = fConst154 + (1.0f - fConst151);
		float fConst158 = 0.764f / fConst0;
		float fConst159 = 1.0737418e+09f * (fConst158 - std::rint(fConst158));
		float fConst160 = std::floor(fConst159);
		iConst161 = int(16777216.0f * (fConst159 - fConst160));
		iConst162 = int(fConst160);
		fConst163 = 0.29438952f * fConst0;
		float fConst164 = std::max<float>(0.0f, 0.0037916666f * fConst0 + -1.0f);
		int iConst165 = int(std::min<float>(4097.0f, fConst164));
		iConst166 = std::min<int>(4097, std::max<int>(0, iConst165 + 1));
		float fConst167 = std::floor(fConst164);
		fConst168 = fConst164 - fConst167;
		iConst169 = std::min<int>(4097, std::max<int>(0, iConst165));
		fConst170 = fConst167 + (1.0f - fConst164);
		float fConst171 = 0.484f / fConst0;
		float fConst172 = 1.0737418e+09f * (fConst171 - std::rint(fConst171));
		float fConst173 = std::floor(fConst172);
		iConst174 = int(16777216.0f * (fConst172 - fConst173));
		iConst175 = int(fConst173);
		fConst176 = 0.06274909f * fConst0;
		float fConst177 = std::max<float>(0.0f, 0.011625f * fConst0 + -1.0f);
		int iConst178 = int(std::min<float>(4097.0f, fConst177));
		iConst179 = std::min<int>(4097, std::max<int>(0, iConst178 + 1));
		float fConst180 = std::floor(fConst177);
		fConst181 = fConst177 - fConst180;
		iConst182 = std::min<int>(4097, std::max<int>(0, iConst178));
		fConst183 = fConst180 + (1.0f - fConst177);
		float fConst184 = 0.708f / fConst0;
		float fConst185 = 1.0737418e+09f * (fConst184 - std::rint(fConst184));
		float fConst186 = std::floor(fConst185);
		iConst187 = int(16777216.0f * (fConst185 - fConst186));
		iConst188 = int(fConst186);
		fConst189 = 0.21997957f * fConst0;
		float fConst190 = std::max<float>(0.0f, 0.0077083334f * fConst0 + -1.0f);
		int iConst191 = int(std::min<float>(4097.0f, fConst190));
		iConst192 = std::min<int>(4097, std::max<int>(0, iConst191 + 1));
		float fConst193 = std::floor(fConst190);
		fConst194 = fConst190 - fConst193;
		iConst195 = std::min<int>(4097, std::max<int>(0, iConst191));
		fConst196 = fConst193 + (1.0f - fConst190);
		float fConst197 = 0.596f / fConst0;
		float fConst198 = 1.0737418e+09f * (fConst197 - std::rint(fConst197));
		float fConst199 = std::floor(fConst198);
		iConst200 = int(16777216.0f * (fConst198 - fConst199));
		iConst201 = int(fConst199);
		fConst202 = 0.1157687f * fConst0;
		float fConst203 = std::max<float>(0.0f, 0.015541667f * fConst0 + -1.0f);
		int iConst204 = int(std::min<float>(4097.0f, fConst203));
		iConst205 = std::min<int>(4097, std::max<int>(0, iConst204 + 1));
		float fConst206 = std::floor(fConst203);
		fConst207 = fConst203 - fConst206;
		iConst208 = std::min<int>(4097, std::max<int>(0, iConst204));
		fConst209 = fConst206 + (1.0f - fConst203);
		float fConst210 = 0.82f / fConst0;
		float fConst211 = 1.0737418e+09f * (fConst210 - std::rint(fConst210));
		float fConst212 = std::floor(fConst211);
		iConst213 = int(16777216.0f * (fConst211 - fConst212));
		iConst214 = int(fConst212);
		fConst215 = 0.40584004f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(5.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(0.3f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec21[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec20[l2] = 0.0f;
		}
		IOTA0 = 0;
		for (int l3 = 0; l3 < 512; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec18[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 16384; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec23[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec24[l9] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec16[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec31[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec30[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 1024; l15 = l15 + 1) {
			fVec5[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec28[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 16384; l17 = l17 + 1) {
			fVec6[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec32[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec33[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec26[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 1024; l21 = l21 + 1) {
			fVec7[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec36[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 16384; l23 = l23 + 1) {
			fVec8[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			iRec38[l24] = 0;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec39[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec34[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2048; l27 = l27 + 1) {
			fVec9[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec42[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 32768; l29 = l29 + 1) {
			fVec10[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			iRec44[l30] = 0;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			iRec45[l31] = 0;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec40[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 256; l33 = l33 + 1) {
			fVec11[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec48[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 8192; l35 = l35 + 1) {
			fVec12[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			iRec50[l36] = 0;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			iRec51[l37] = 0;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec46[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 4096; l39 = l39 + 1) {
			fVec13[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec54[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 65536; l41 = l41 + 1) {
			fVec14[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			iRec56[l42] = 0;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			iRec57[l43] = 0;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec52[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2048; l45 = l45 + 1) {
			fVec15[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec60[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 65536; l47 = l47 + 1) {
			fVec16[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			iRec62[l48] = 0;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			iRec63[l49] = 0;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec58[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2048; l51 = l51 + 1) {
			fVec17[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec66[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 32768; l53 = l53 + 1) {
			fVec18[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			iRec68[l54] = 0;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			iRec69[l55] = 0;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec64[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 4096; l57 = l57 + 1) {
			fVec19[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec72[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 65536; l59 = l59 + 1) {
			fVec20[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			iRec74[l60] = 0;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			iRec75[l61] = 0;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec70[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2048; l63 = l63 + 1) {
			fVec21[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec78[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 32768; l65 = l65 + 1) {
			fVec22[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			iRec80[l66] = 0;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			iRec81[l67] = 0;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec76[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2048; l69 = l69 + 1) {
			fVec23[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec84[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 16384; l71 = l71 + 1) {
			fVec24[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			iRec86[l72] = 0;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			iRec87[l73] = 0;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec82[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 4096; l75 = l75 + 1) {
			fVec25[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec90[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 65536; l77 = l77 + 1) {
			fVec26[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			iRec92[l78] = 0;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			iRec93[l79] = 0;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec88[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 1024; l81 = l81 + 1) {
			fVec27[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec96[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 16384; l83 = l83 + 1) {
			fVec28[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			iRec98[l84] = 0;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			iRec99[l85] = 0;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec94[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 4096; l87 = l87 + 1) {
			fVec29[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec102[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 65536; l89 = l89 + 1) {
			fVec30[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			iRec104[l90] = 0;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			iRec105[l91] = 0;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec100[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2048; l93 = l93 + 1) {
			fVec31[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec108[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 32768; l95 = l95 + 1) {
			fVec32[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			iRec110[l96] = 0;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			iRec111[l97] = 0;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			fRec106[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 4096; l99 = l99 + 1) {
			fVec33[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = l100 + 1) {
			fRec114[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 65536; l101 = l101 + 1) {
			fVec34[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = l102 + 1) {
			iRec116[l102] = 0;
		}
		for (int l103 = 0; l103 < 2; l103 = l103 + 1) {
			iRec117[l103] = 0;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fRec112[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = l105 + 1) {
			fRec0[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = l106 + 1) {
			fRec1[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec2[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = l108 + 1) {
			fRec3[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 2; l109 = l109 + 1) {
			fRec4[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = l110 + 1) {
			fRec5[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = l111 + 1) {
			fRec6[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fRec7[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = l113 + 1) {
			fRec8[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2; l114 = l114 + 1) {
			fRec9[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = l115 + 1) {
			fRec10[l115] = 0.0f;
		}
		for (int l116 = 0; l116 < 2; l116 = l116 + 1) {
			fRec11[l116] = 0.0f;
		}
		for (int l117 = 0; l117 < 2; l117 = l117 + 1) {
			fRec12[l117] = 0.0f;
		}
		for (int l118 = 0; l118 < 2; l118 = l118 + 1) {
			fRec13[l118] = 0.0f;
		}
		for (int l119 = 0; l119 < 2; l119 = l119 + 1) {
			fRec14[l119] = 0.0f;
		}
		for (int l120 = 0; l120 < 2; l120 = l120 + 1) {
			fRec15[l120] = 0.0f;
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
	virtual Fr_swell* clone() {
		return new Fr_swell();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Dry", &fHslider3, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Swell", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.05f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00295f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.8f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0132f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = std::fabs(fSlow0) < 1.1920929e-07f;
		float fSlow2 = ((iSlow1) ? 0.0f : std::exp(-(fConst4 / ((iSlow1) ? 1.0f : fSlow0))));
		float fSlow3 = float(fHslider1);
		float fSlow4 = std::pow(0.001f, 0.045522626f / fSlow3);
		float fSlow5 = std::pow(0.001f, 0.05266221f / fSlow3);
		float fSlow6 = std::pow(0.001f, 0.0725961f / fSlow3);
		float fSlow7 = std::pow(0.001f, 0.1379363f / fSlow3);
		float fSlow8 = std::pow(0.001f, 0.0382f / fSlow3);
		float fSlow9 = std::pow(0.001f, 0.25449553f / fSlow3);
		float fSlow10 = std::pow(0.001f, 0.1846124f / fSlow3);
		float fSlow11 = std::pow(0.001f, 0.100070566f / fSlow3);
		float fSlow12 = std::pow(0.001f, 0.35081506f / fSlow3);
		float fSlow13 = std::pow(0.001f, 0.15958692f / fSlow3);
		float fSlow14 = std::pow(0.001f, 0.08397765f / fSlow3);
		float fSlow15 = std::pow(0.001f, 0.29438952f / fSlow3);
		float fSlow16 = std::pow(0.001f, 0.06274909f / fSlow3);
		float fSlow17 = std::pow(0.001f, 0.21997957f / fSlow3);
		float fSlow18 = std::pow(0.001f, 0.1157687f / fSlow3);
		float fSlow19 = std::pow(0.001f, 0.40584004f / fSlow3);
		float fSlow20 = float(fHslider2);
		float fSlow21 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = float(input1[i0]);
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec21[1]) ? fConst2 : fConst1);
			fRec21[0] = fTemp1 * (1.0f - fTemp2) + fRec21[1] * fTemp2;
			float fTemp3 = float(fRec21[0] > 0.02f);
			float fTemp4 = ((fTemp3 > fRec20[1]) ? fSlow2 : fConst3);
			fRec20[0] = fTemp3 * (1.0f - fTemp4) + fRec20[1] * fTemp4;
			float fTemp5 = fTemp0 * fRec20[0];
			float fTemp6 = fTemp5 - 0.6f * fRec18[1];
			fVec1[IOTA0 & 511] = fTemp6;
			fRec18[0] = fConst11 * fVec1[(IOTA0 - iConst10) & 511] + fConst9 * fVec1[(IOTA0 - iConst7) & 511];
			float fRec19 = 0.6f * fTemp6;
			float fTemp7 = fRec18[1] + fRec19 + fRec1[1];
			fVec2[IOTA0 & 16383] = fTemp7;
			int iTemp8 = 1 - iVec0[1];
			int iTemp9 = iConst15 + iRec24[1];
			iRec23[0] = ((iTemp8) ? 0 : (iConst16 + iRec23[1] + (iTemp9 >> 24)) & 1073741823);
			iRec24[0] = ((iTemp8) ? 0 : iTemp9 & 16777215);
			int iTemp10 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec23[0] >> 6)), 65535));
			float fTemp11 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst17 + 0.0012f * (0.5403023f * ftbl1Fr_swellSIG1[iTemp10] + 0.84147096f * ftbl0Fr_swellSIG0[iTemp10] + 1.0f)));
			int iTemp12 = int(std::min<float>(65537.0f, fTemp11));
			float fTemp13 = std::floor(fTemp11);
			float fTemp14 = fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp12))) & 16383] * (fTemp13 + (1.0f - fTemp11)) + (fTemp11 - fTemp13) * fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp12 + 1))) & 16383] - fRec16[1];
			fRec16[0] = fRec16[1] + fConst20 * fTemp14;
			float fRec17 = fRec16[1] + fConst19 * fTemp14;
			float fTemp15 = fSlow4 * fRec17;
			float fTemp16 = float(input0[i0]);
			float fTemp17 = std::fabs(fTemp16);
			float fTemp18 = ((fTemp17 > fRec31[1]) ? fConst2 : fConst1);
			fRec31[0] = fTemp17 * (1.0f - fTemp18) + fRec31[1] * fTemp18;
			float fTemp19 = float(fRec31[0] > 0.02f);
			float fTemp20 = ((fTemp19 > fRec30[1]) ? fSlow2 : fConst3);
			fRec30[0] = fTemp19 * (1.0f - fTemp20) + fRec30[1] * fTemp20;
			float fTemp21 = fTemp16 * fRec30[0];
			float fTemp22 = fTemp21 - 0.6f * fRec28[1];
			fVec5[IOTA0 & 1023] = fTemp22;
			fRec28[0] = fConst27 * fVec5[(IOTA0 - iConst26) & 1023] + fConst25 * fVec5[(IOTA0 - iConst23) & 1023];
			float fRec29 = 0.6f * fTemp22;
			float fTemp23 = fRec28[1] + fRec29 + fRec2[1];
			fVec6[IOTA0 & 16383] = fTemp23;
			int iTemp24 = iConst31 + iRec33[1];
			iRec32[0] = ((iTemp8) ? 0 : (iConst32 + iRec32[1] + (iTemp24 >> 24)) & 1073741823);
			iRec33[0] = ((iTemp8) ? 0 : iTemp24 & 16777215);
			int iTemp25 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec32[0] >> 6)), 65535));
			float fTemp26 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst33 + 0.0012f * (0.9092974f * ftbl0Fr_swellSIG0[iTemp25] + (1.0f - 0.41614684f * ftbl1Fr_swellSIG1[iTemp25]))));
			int iTemp27 = int(std::min<float>(65537.0f, fTemp26));
			float fTemp28 = std::floor(fTemp26);
			float fTemp29 = fVec6[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp27))) & 16383] * (fTemp28 + (1.0f - fTemp26)) + (fTemp26 - fTemp28) * fVec6[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp27 + 1))) & 16383] - fRec26[1];
			fRec26[0] = fRec26[1] + fConst20 * fTemp29;
			float fRec27 = fRec26[1] + fConst19 * fTemp29;
			float fTemp30 = fSlow5 * fRec27;
			float fTemp31 = fTemp21 - 0.6f * fRec36[1];
			fVec7[IOTA0 & 1023] = fTemp31;
			fRec36[0] = fConst40 * fVec7[(IOTA0 - iConst39) & 1023] + fConst38 * fVec7[(IOTA0 - iConst36) & 1023];
			float fRec37 = 0.6f * fTemp31;
			float fTemp32 = fRec36[1] + fRec37 + fRec4[1];
			fVec8[IOTA0 & 16383] = fTemp32;
			int iTemp33 = iConst44 + iRec39[1];
			iRec38[0] = ((iTemp8) ? 0 : (iConst45 + iRec38[1] + (iTemp33 >> 24)) & 1073741823);
			iRec39[0] = ((iTemp8) ? 0 : iTemp33 & 16777215);
			int iTemp34 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec38[0] >> 6)), 65535));
			float fTemp35 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst46 + 0.0012f * (1.0f - (0.6536436f * ftbl1Fr_swellSIG1[iTemp34] + 0.7568025f * ftbl0Fr_swellSIG0[iTemp34]))));
			int iTemp36 = int(std::min<float>(65537.0f, fTemp35));
			float fTemp37 = std::floor(fTemp35);
			float fTemp38 = fVec8[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp36))) & 16383] * (fTemp37 + (1.0f - fTemp35)) + (fTemp35 - fTemp37) * fVec8[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp36 + 1))) & 16383] - fRec34[1];
			fRec34[0] = fRec34[1] + fConst20 * fTemp38;
			float fRec35 = fRec34[1] + fConst19 * fTemp38;
			float fTemp39 = fSlow6 * fRec35;
			float fTemp40 = fTemp21 - 0.6f * fRec42[1];
			fVec9[IOTA0 & 2047] = fTemp40;
			fRec42[0] = fConst53 * fVec9[(IOTA0 - iConst52) & 2047] + fConst51 * fVec9[(IOTA0 - iConst49) & 2047];
			float fRec43 = 0.6f * fTemp40;
			float fTemp41 = fRec42[1] + fRec43 + fRec8[1];
			fVec10[IOTA0 & 32767] = fTemp41;
			int iTemp42 = iConst57 + iRec45[1];
			iRec44[0] = ((iTemp8) ? 0 : (iConst58 + iRec44[1] + (iTemp42 >> 24)) & 1073741823);
			iRec45[0] = ((iTemp8) ? 0 : iTemp42 & 16777215);
			int iTemp43 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec44[0] >> 6)), 65535));
			float fTemp44 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst59 + 0.0012f * (0.98935825f * ftbl0Fr_swellSIG0[iTemp43] + (1.0f - 0.14550003f * ftbl1Fr_swellSIG1[iTemp43]))));
			int iTemp45 = int(std::min<float>(65537.0f, fTemp44));
			float fTemp46 = std::floor(fTemp44);
			float fTemp47 = fVec10[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp45))) & 32767] * (fTemp46 + (1.0f - fTemp44)) + (fTemp44 - fTemp46) * fVec10[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp45 + 1))) & 32767] - fRec40[1];
			fRec40[0] = fRec40[1] + fConst20 * fTemp47;
			float fRec41 = fRec40[1] + fConst19 * fTemp47;
			float fTemp48 = fSlow7 * fRec41;
			float fTemp49 = fTemp21 - 0.6f * fRec48[1];
			fVec11[IOTA0 & 255] = fTemp49;
			fRec48[0] = fConst66 * fVec11[(IOTA0 - iConst65) & 255] + fConst64 * fVec11[(IOTA0 - iConst62) & 255];
			float fRec49 = 0.6f * fTemp49;
			float fTemp50 = fRec48[1] + fRec49 + fRec0[1];
			fVec12[IOTA0 & 8191] = fTemp50;
			int iTemp51 = iConst70 + iRec51[1];
			iRec50[0] = ((iTemp8) ? 0 : (iConst71 + iRec50[1] + (iTemp51 >> 24)) & 1073741823);
			iRec51[0] = ((iTemp8) ? 0 : iTemp51 & 16777215);
			float fTemp52 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst72 + 0.0012f * (ftbl1Fr_swellSIG1[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec50[0] >> 6)), 65535))] + 1.0f)));
			int iTemp53 = int(std::min<float>(65537.0f, fTemp52));
			float fTemp54 = std::floor(fTemp52);
			float fTemp55 = fVec12[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp53))) & 8191] * (fTemp54 + (1.0f - fTemp52)) + (fTemp52 - fTemp54) * fVec12[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp53 + 1))) & 8191] - fRec46[1];
			fRec46[0] = fRec46[1] + fConst20 * fTemp55;
			float fRec47 = fRec46[1] + fConst19 * fTemp55;
			float fTemp56 = fSlow8 * fRec47;
			float fTemp57 = fTemp56 + fTemp48;
			float fTemp58 = fTemp21 - 0.6f * fRec54[1];
			fVec13[IOTA0 & 4095] = fTemp58;
			fRec54[0] = fConst79 * fVec13[(IOTA0 - iConst78) & 4095] + fConst77 * fVec13[(IOTA0 - iConst75) & 4095];
			float fRec55 = 0.6f * fTemp58;
			float fTemp59 = fRec54[1] + fRec55 + fRec12[1];
			fVec14[IOTA0 & 65535] = fTemp59;
			int iTemp60 = iConst83 + iRec57[1];
			iRec56[0] = ((iTemp8) ? 0 : (iConst84 + iRec56[1] + (iTemp60 >> 24)) & 1073741823);
			iRec57[0] = ((iTemp8) ? 0 : iTemp60 & 16777215);
			int iTemp61 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec56[0] >> 6)), 65535));
			float fTemp62 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst85 + 0.0012f * (0.84385395f * ftbl1Fr_swellSIG1[iTemp61] + (1.0f - 0.53657293f * ftbl0Fr_swellSIG0[iTemp61]))));
			int iTemp63 = int(std::min<float>(65537.0f, fTemp62));
			float fTemp64 = std::floor(fTemp62);
			float fTemp65 = fVec14[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp63))) & 65535] * (fTemp64 + (1.0f - fTemp62)) + (fTemp62 - fTemp64) * fVec14[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp63 + 1))) & 65535] - fRec52[1];
			fRec52[0] = fRec52[1] + fConst20 * fTemp65;
			float fRec53 = fRec52[1] + fConst19 * fTemp65;
			float fTemp66 = fSlow9 * fRec53;
			float fTemp67 = fTemp66 + fTemp57 + fTemp39;
			float fTemp68 = fTemp21 - 0.6f * fRec60[1];
			fVec15[IOTA0 & 2047] = fTemp68;
			fRec60[0] = fConst92 * fVec15[(IOTA0 - iConst91) & 2047] + fConst90 * fVec15[(IOTA0 - iConst88) & 2047];
			float fRec61 = 0.6f * fTemp68;
			float fTemp69 = fRec60[1] + fRec61 + fRec10[1];
			fVec16[IOTA0 & 65535] = fTemp69;
			int iTemp70 = iConst96 + iRec63[1];
			iRec62[0] = ((iTemp8) ? 0 : (iConst97 + iRec62[1] + (iTemp70 >> 24)) & 1073741823);
			iRec63[0] = ((iTemp8) ? 0 : iTemp70 & 16777215);
			int iTemp71 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec62[0] >> 6)), 65535));
			float fTemp72 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst98 + 0.0012f * (1.0f - (0.8390715f * ftbl1Fr_swellSIG1[iTemp71] + 0.5440211f * ftbl0Fr_swellSIG0[iTemp71]))));
			int iTemp73 = int(std::min<float>(65537.0f, fTemp72));
			float fTemp74 = std::floor(fTemp72);
			float fTemp75 = fVec16[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp73))) & 65535] * (fTemp74 + (1.0f - fTemp72)) + (fTemp72 - fTemp74) * fVec16[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp73 + 1))) & 65535] - fRec58[1];
			fRec58[0] = fRec58[1] + fConst20 * fTemp75;
			float fRec59 = fRec58[1] + fConst19 * fTemp75;
			float fTemp76 = fSlow10 * fRec59;
			float fTemp77 = fTemp21 - 0.6f * fRec66[1];
			fVec17[IOTA0 & 2047] = fTemp77;
			fRec66[0] = fConst105 * fVec17[(IOTA0 - iConst104) & 2047] + fConst103 * fVec17[(IOTA0 - iConst101) & 2047];
			float fRec67 = 0.6f * fTemp77;
			float fTemp78 = fRec66[1] + fRec67 + fRec6[1];
			fVec18[IOTA0 & 32767] = fTemp78;
			int iTemp79 = iConst109 + iRec69[1];
			iRec68[0] = ((iTemp8) ? 0 : (iConst110 + iRec68[1] + (iTemp79 >> 24)) & 1073741823);
			iRec69[0] = ((iTemp8) ? 0 : iTemp79 & 16777215);
			int iTemp80 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec68[0] >> 6)), 65535));
			float fTemp81 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst111 + 0.0012f * (0.96017027f * ftbl1Fr_swellSIG1[iTemp80] + (1.0f - 0.2794155f * ftbl0Fr_swellSIG0[iTemp80]))));
			int iTemp82 = int(std::min<float>(65537.0f, fTemp81));
			float fTemp83 = std::floor(fTemp81);
			float fTemp84 = fVec18[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp82))) & 32767] * (fTemp83 + (1.0f - fTemp81)) + (fTemp81 - fTemp83) * fVec18[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp82 + 1))) & 32767] - fRec64[1];
			fRec64[0] = fRec64[1] + fConst20 * fTemp84;
			float fRec65 = fRec64[1] + fConst19 * fTemp84;
			float fTemp85 = fSlow11 * fRec65;
			float fTemp86 = fTemp21 - 0.6f * fRec72[1];
			fVec19[IOTA0 & 4095] = fTemp86;
			fRec72[0] = fConst118 * fVec19[(IOTA0 - iConst117) & 4095] + fConst116 * fVec19[(IOTA0 - iConst114) & 4095];
			float fRec73 = 0.6f * fTemp86;
			float fTemp87 = fRec72[1] + fRec73 + fRec14[1];
			fVec20[IOTA0 & 65535] = fTemp87;
			int iTemp88 = iConst122 + iRec75[1];
			iRec74[0] = ((iTemp8) ? 0 : (iConst123 + iRec74[1] + (iTemp88 >> 24)) & 1073741823);
			iRec75[0] = ((iTemp8) ? 0 : iTemp88 & 16777215);
			int iTemp89 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec74[0] >> 6)), 65535));
			float fTemp90 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst124 + 0.0012f * (0.13673721f * ftbl1Fr_swellSIG1[iTemp89] + 0.9906074f * ftbl0Fr_swellSIG0[iTemp89] + 1.0f)));
			int iTemp91 = int(std::min<float>(65537.0f, fTemp90));
			float fTemp92 = std::floor(fTemp90);
			float fTemp93 = fVec20[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp91))) & 65535] * (fTemp92 + (1.0f - fTemp90)) + (fTemp90 - fTemp92) * fVec20[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp91 + 1))) & 65535] - fRec70[1];
			fRec70[0] = fRec70[1] + fConst20 * fTemp93;
			float fRec71 = fRec70[1] + fConst19 * fTemp93;
			float fTemp94 = fSlow12 * fRec71;
			float fTemp95 = fTemp94 + fTemp85 + fTemp76 + fTemp67 + fTemp30;
			float fTemp96 = fTemp5 - 0.6f * fRec78[1];
			fVec21[IOTA0 & 2047] = fTemp96;
			fRec78[0] = fConst131 * fVec21[(IOTA0 - iConst130) & 2047] + fConst129 * fVec21[(IOTA0 - iConst127) & 2047];
			float fRec79 = 0.6f * fTemp96;
			float fTemp97 = fRec78[1] + fRec79 + fRec9[1];
			fVec22[IOTA0 & 32767] = fTemp97;
			int iTemp98 = iConst135 + iRec81[1];
			iRec80[0] = ((iTemp8) ? 0 : (iConst136 + iRec80[1] + (iTemp98 >> 24)) & 1073741823);
			iRec81[0] = ((iTemp8) ? 0 : iTemp98 & 16777215);
			int iTemp99 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec80[0] >> 6)), 65535));
			float fTemp100 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst137 + 0.0012f * (0.4121185f * ftbl0Fr_swellSIG0[iTemp99] + (1.0f - 0.91113025f * ftbl1Fr_swellSIG1[iTemp99]))));
			int iTemp101 = int(std::min<float>(65537.0f, fTemp100));
			float fTemp102 = std::floor(fTemp100);
			float fTemp103 = fVec22[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp101))) & 32767] * (fTemp102 + (1.0f - fTemp100)) + (fTemp100 - fTemp102) * fVec22[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp101 + 1))) & 32767] - fRec76[1];
			fRec76[0] = fRec76[1] + fConst20 * fTemp103;
			float fRec77 = fRec76[1] + fConst19 * fTemp103;
			float fTemp104 = fSlow13 * fRec77;
			float fTemp105 = fTemp5 - 0.6f * fRec84[1];
			fVec23[IOTA0 & 2047] = fTemp105;
			fRec84[0] = fConst144 * fVec23[(IOTA0 - iConst143) & 2047] + fConst142 * fVec23[(IOTA0 - iConst140) & 2047];
			float fRec85 = 0.6f * fTemp105;
			float fTemp106 = fRec84[1] + fRec85 + fRec5[1];
			fVec24[IOTA0 & 16383] = fTemp106;
			int iTemp107 = iConst148 + iRec87[1];
			iRec86[0] = ((iTemp8) ? 0 : (iConst149 + iRec86[1] + (iTemp107 >> 24)) & 1073741823);
			iRec87[0] = ((iTemp8) ? 0 : iTemp107 & 16777215);
			int iTemp108 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec86[0] >> 6)), 65535));
			float fTemp109 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst150 + 0.0012f * (0.2836622f * ftbl1Fr_swellSIG1[iTemp108] + (1.0f - 0.9589243f * ftbl0Fr_swellSIG0[iTemp108]))));
			int iTemp110 = int(std::min<float>(65537.0f, fTemp109));
			float fTemp111 = std::floor(fTemp109);
			float fTemp112 = fVec24[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp110))) & 16383] * (fTemp111 + (1.0f - fTemp109)) + (fTemp109 - fTemp111) * fVec24[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp110 + 1))) & 16383] - fRec82[1];
			fRec82[0] = fRec82[1] + fConst20 * fTemp112;
			float fRec83 = fRec82[1] + fConst19 * fTemp112;
			float fTemp113 = fSlow14 * fRec83;
			float fTemp114 = fTemp5 - 0.6f * fRec90[1];
			fVec25[IOTA0 & 4095] = fTemp114;
			fRec90[0] = fConst157 * fVec25[(IOTA0 - iConst156) & 4095] + fConst155 * fVec25[(IOTA0 - iConst153) & 4095];
			float fRec91 = 0.6f * fTemp114;
			float fTemp115 = fRec90[1] + fRec91 + fRec13[1];
			fVec26[IOTA0 & 65535] = fTemp115;
			int iTemp116 = iConst161 + iRec93[1];
			iRec92[0] = ((iTemp8) ? 0 : (iConst162 + iRec92[1] + (iTemp116 >> 24)) & 1073741823);
			iRec93[0] = ((iTemp8) ? 0 : iTemp116 & 16777215);
			int iTemp117 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec92[0] >> 6)), 65535));
			float fTemp118 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst163 + 0.0012f * (0.9074468f * ftbl1Fr_swellSIG1[iTemp117] + 0.42016703f * ftbl0Fr_swellSIG0[iTemp117] + 1.0f)));
			int iTemp119 = int(std::min<float>(65537.0f, fTemp118));
			float fTemp120 = std::floor(fTemp118);
			float fTemp121 = fVec26[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp119))) & 65535] * (fTemp120 + (1.0f - fTemp118)) + (fTemp118 - fTemp120) * fVec26[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp119 + 1))) & 65535] - fRec88[1];
			fRec88[0] = fRec88[1] + fConst20 * fTemp121;
			float fRec89 = fRec88[1] + fConst19 * fTemp121;
			float fTemp122 = fSlow15 * fRec89;
			float fTemp123 = fTemp5 - 0.6f * fRec96[1];
			fVec27[IOTA0 & 1023] = fTemp123;
			fRec96[0] = fConst170 * fVec27[(IOTA0 - iConst169) & 1023] + fConst168 * fVec27[(IOTA0 - iConst166) & 1023];
			float fRec97 = 0.6f * fTemp123;
			float fTemp124 = fRec96[1] + fRec97 + fRec3[1];
			fVec28[IOTA0 & 16383] = fTemp124;
			int iTemp125 = iConst174 + iRec99[1];
			iRec98[0] = ((iTemp8) ? 0 : (iConst175 + iRec98[1] + (iTemp125 >> 24)) & 1073741823);
			iRec99[0] = ((iTemp8) ? 0 : iTemp125 & 16777215);
			int iTemp126 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec98[0] >> 6)), 65535));
			float fTemp127 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst176 + 0.0012f * (0.14112f * ftbl0Fr_swellSIG0[iTemp126] + (1.0f - 0.9899925f * ftbl1Fr_swellSIG1[iTemp126]))));
			int iTemp128 = int(std::min<float>(65537.0f, fTemp127));
			float fTemp129 = std::floor(fTemp127);
			float fTemp130 = fVec28[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp128))) & 16383] * (fTemp129 + (1.0f - fTemp127)) + (fTemp127 - fTemp129) * fVec28[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp128 + 1))) & 16383] - fRec94[1];
			fRec94[0] = fRec94[1] + fConst20 * fTemp130;
			float fRec95 = fRec94[1] + fConst19 * fTemp130;
			float fTemp131 = fSlow16 * fRec95;
			float fTemp132 = fTemp5 - 0.6f * fRec102[1];
			fVec29[IOTA0 & 4095] = fTemp132;
			fRec102[0] = fConst183 * fVec29[(IOTA0 - iConst182) & 4095] + fConst181 * fVec29[(IOTA0 - iConst179) & 4095];
			float fRec103 = 0.6f * fTemp132;
			float fTemp133 = fRec102[1] + fRec103 + fRec11[1];
			fVec30[IOTA0 & 65535] = fTemp133;
			int iTemp134 = iConst187 + iRec105[1];
			iRec104[0] = ((iTemp8) ? 0 : (iConst188 + iRec104[1] + (iTemp134 >> 24)) & 1073741823);
			iRec105[0] = ((iTemp8) ? 0 : iTemp134 & 16777215);
			int iTemp135 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec104[0] >> 6)), 65535));
			float fTemp136 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst189 + 0.0012f * (0.004425698f * ftbl1Fr_swellSIG1[iTemp135] + (1.0f - 0.9999902f * ftbl0Fr_swellSIG0[iTemp135]))));
			int iTemp137 = int(std::min<float>(65537.0f, fTemp136));
			float fTemp138 = std::floor(fTemp136);
			float fTemp139 = fVec30[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp137))) & 65535] * (fTemp138 + (1.0f - fTemp136)) + (fTemp136 - fTemp138) * fVec30[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp137 + 1))) & 65535] - fRec100[1];
			fRec100[0] = fRec100[1] + fConst20 * fTemp139;
			float fRec101 = fRec100[1] + fConst19 * fTemp139;
			float fTemp140 = fSlow17 * fRec101;
			float fTemp141 = fTemp5 - 0.6f * fRec108[1];
			fVec31[IOTA0 & 2047] = fTemp141;
			fRec108[0] = fConst196 * fVec31[(IOTA0 - iConst195) & 2047] + fConst194 * fVec31[(IOTA0 - iConst192) & 2047];
			float fRec109 = 0.6f * fTemp141;
			float fTemp142 = fRec108[1] + fRec109 + fRec7[1];
			fVec32[IOTA0 & 32767] = fTemp142;
			int iTemp143 = iConst200 + iRec111[1];
			iRec110[0] = ((iTemp8) ? 0 : (iConst201 + iRec110[1] + (iTemp143 >> 24)) & 1073741823);
			iRec111[0] = ((iTemp8) ? 0 : iTemp143 & 16777215);
			int iTemp144 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec110[0] >> 6)), 65535));
			float fTemp145 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst202 + 0.0012f * (0.75390226f * ftbl1Fr_swellSIG1[iTemp144] + 0.6569866f * ftbl0Fr_swellSIG0[iTemp144] + 1.0f)));
			int iTemp146 = int(std::min<float>(65537.0f, fTemp145));
			float fTemp147 = std::floor(fTemp145);
			float fTemp148 = fVec32[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp146))) & 32767] * (fTemp147 + (1.0f - fTemp145)) + (fTemp145 - fTemp147) * fVec32[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp146 + 1))) & 32767] - fRec106[1];
			fRec106[0] = fRec106[1] + fConst20 * fTemp148;
			float fRec107 = fRec106[1] + fConst19 * fTemp148;
			float fTemp149 = fSlow18 * fRec107;
			float fTemp150 = fTemp5 - 0.6f * fRec114[1];
			fVec33[IOTA0 & 4095] = fTemp150;
			fRec114[0] = fConst209 * fVec33[(IOTA0 - iConst208) & 4095] + fConst207 * fVec33[(IOTA0 - iConst205) & 4095];
			float fRec115 = 0.6f * fTemp150;
			float fTemp151 = fRec114[1] + fRec115 + fRec15[1];
			fVec34[IOTA0 & 65535] = fTemp151;
			int iTemp152 = iConst213 + iRec117[1];
			iRec116[0] = ((iTemp8) ? 0 : (iConst214 + iRec116[1] + (iTemp152 >> 24)) & 1073741823);
			iRec117[0] = ((iTemp8) ? 0 : iTemp152 & 16777215);
			int iTemp153 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec116[0] >> 6)), 65535));
			float fTemp154 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst215 + 0.0012f * (0.65028787f * ftbl0Fr_swellSIG0[iTemp153] + (1.0f - 0.7596879f * ftbl1Fr_swellSIG1[iTemp153]))));
			int iTemp155 = int(std::min<float>(65537.0f, fTemp154));
			float fTemp156 = std::floor(fTemp154);
			float fTemp157 = fVec34[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp155))) & 65535] * (fTemp156 + (1.0f - fTemp154)) + (fTemp154 - fTemp156) * fVec34[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp155 + 1))) & 65535] - fRec112[1];
			fRec112[0] = fRec112[1] + fConst20 * fTemp157;
			float fRec113 = fRec112[1] + fConst19 * fTemp157;
			float fTemp158 = fSlow19 * fRec113;
			fRec0[0] = 0.25f * (fTemp158 + fTemp149 + fTemp140 + fTemp131 + fTemp122 + fTemp113 + fTemp104 + fTemp95 + fTemp15);
			fRec1[0] = 0.25f * (fTemp95 - (fTemp158 + fTemp149 + fTemp140 + fTemp122 + fTemp15 + fTemp104 + fTemp113 + fTemp131));
			float fTemp159 = fTemp94 + fTemp30 + fTemp76 + fTemp85;
			fRec2[0] = 0.25f * (fTemp122 + fTemp113 + fTemp104 + fTemp67 + fTemp15 - (fTemp158 + fTemp149 + fTemp140 + fTemp159 + fTemp131));
			fRec3[0] = 0.25f * (fTemp158 + fTemp149 + fTemp140 + fTemp67 + fTemp131 - (fTemp122 + fTemp113 + fTemp104 + fTemp159 + fTemp15));
			float fTemp160 = fTemp39 + fTemp66;
			float fTemp161 = fTemp94 + fTemp160 + fTemp85;
			float fTemp162 = fTemp76 + fTemp57 + fTemp30;
			fRec4[0] = 0.25f * (fTemp140 + fTemp131 + fTemp104 + fTemp15 + fTemp162 - (fTemp158 + fTemp149 + fTemp122 + fTemp113 + fTemp161));
			fRec5[0] = 0.25f * (fTemp158 + fTemp149 + fTemp122 + fTemp113 + fTemp162 - (fTemp140 + fTemp131 + fTemp104 + fTemp15 + fTemp161));
			float fTemp163 = fTemp76 + fTemp160 + fTemp30;
			float fTemp164 = fTemp94 + fTemp57 + fTemp85;
			fRec6[0] = 0.25f * (fTemp158 + fTemp149 + fTemp104 + fTemp15 + fTemp164 - (fTemp140 + fTemp131 + fTemp122 + fTemp113 + fTemp163));
			fRec7[0] = 0.25f * (fTemp140 + fTemp131 + fTemp122 + fTemp113 + fTemp164 - (fTemp158 + fTemp149 + fTemp104 + fTemp15 + fTemp163));
			float fTemp165 = fTemp48 + fTemp66;
			float fTemp166 = fTemp94 + fTemp76 + fTemp165;
			float fTemp167 = fTemp56 + fTemp39;
			float fTemp168 = fTemp85 + fTemp30 + fTemp167;
			fRec8[0] = 0.25f * (fTemp149 + fTemp131 + fTemp113 + fTemp15 + fTemp168 - (fTemp158 + fTemp140 + fTemp122 + fTemp104 + fTemp166));
			fRec9[0] = 0.25f * (fTemp158 + fTemp140 + fTemp122 + fTemp104 + fTemp168 - (fTemp149 + fTemp131 + fTemp113 + fTemp15 + fTemp166));
			float fTemp169 = fTemp85 + fTemp30 + fTemp165;
			float fTemp170 = fTemp94 + fTemp76 + fTemp167;
			fRec10[0] = 0.25f * (fTemp158 + fTemp140 + fTemp113 + fTemp15 + fTemp170 - (fTemp149 + fTemp131 + fTemp122 + fTemp104 + fTemp169));
			fRec11[0] = 0.25f * (fTemp149 + fTemp131 + fTemp122 + fTemp104 + fTemp170 - (fTemp158 + fTemp140 + fTemp113 + fTemp15 + fTemp169));
			float fTemp171 = fTemp48 + fTemp39;
			float fTemp172 = fTemp85 + fTemp76 + fTemp171;
			float fTemp173 = fTemp56 + fTemp66;
			float fTemp174 = fTemp94 + fTemp30 + fTemp173;
			fRec12[0] = 0.25f * (fTemp158 + fTemp131 + fTemp122 + fTemp15 + fTemp174 - (fTemp149 + fTemp140 + fTemp113 + fTemp104 + fTemp172));
			fRec13[0] = 0.25f * (fTemp149 + fTemp140 + fTemp113 + fTemp104 + fTemp174 - (fTemp158 + fTemp131 + fTemp122 + fTemp15 + fTemp172));
			float fTemp175 = fTemp94 + fTemp30 + fTemp171;
			float fTemp176 = fTemp85 + fTemp76 + fTemp173;
			fRec14[0] = 0.25f * (fTemp149 + fTemp140 + fTemp122 + fTemp15 + fTemp176 - (fTemp158 + fTemp131 + fTemp113 + fTemp104 + fTemp175));
			fRec15[0] = 0.25f * (fTemp158 + fTemp131 + fTemp113 + fTemp104 + fTemp176 - (fTemp149 + fTemp140 + fTemp122 + fTemp15 + fTemp175));
			output0[i0] = FAUSTFLOAT(fSlow21 * fTemp16 + fSlow20 * (fRec0[0] + fRec2[0] + fRec4[0] + fRec6[0] + fRec8[0] + fRec10[0] + fRec12[0] + fRec14[0]));
			output1[i0] = FAUSTFLOAT(fSlow21 * fTemp0 + fSlow20 * (fRec1[0] + fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0] + fRec11[0] + fRec13[0] + fRec15[0]));
			iVec0[1] = iVec0[0];
			fRec21[1] = fRec21[0];
			fRec20[1] = fRec20[0];
			IOTA0 = IOTA0 + 1;
			fRec18[1] = fRec18[0];
			iRec23[1] = iRec23[0];
			iRec24[1] = iRec24[0];
			fRec16[1] = fRec16[0];
			fRec31[1] = fRec31[0];
			fRec30[1] = fRec30[0];
			fRec28[1] = fRec28[0];
			iRec32[1] = iRec32[0];
			iRec33[1] = iRec33[0];
			fRec26[1] = fRec26[0];
			fRec36[1] = fRec36[0];
			iRec38[1] = iRec38[0];
			iRec39[1] = iRec39[0];
			fRec34[1] = fRec34[0];
			fRec42[1] = fRec42[0];
			iRec44[1] = iRec44[0];
			iRec45[1] = iRec45[0];
			fRec40[1] = fRec40[0];
			fRec48[1] = fRec48[0];
			iRec50[1] = iRec50[0];
			iRec51[1] = iRec51[0];
			fRec46[1] = fRec46[0];
			fRec54[1] = fRec54[0];
			iRec56[1] = iRec56[0];
			iRec57[1] = iRec57[0];
			fRec52[1] = fRec52[0];
			fRec60[1] = fRec60[0];
			iRec62[1] = iRec62[0];
			iRec63[1] = iRec63[0];
			fRec58[1] = fRec58[0];
			fRec66[1] = fRec66[0];
			iRec68[1] = iRec68[0];
			iRec69[1] = iRec69[0];
			fRec64[1] = fRec64[0];
			fRec72[1] = fRec72[0];
			iRec74[1] = iRec74[0];
			iRec75[1] = iRec75[0];
			fRec70[1] = fRec70[0];
			fRec78[1] = fRec78[0];
			iRec80[1] = iRec80[0];
			iRec81[1] = iRec81[0];
			fRec76[1] = fRec76[0];
			fRec84[1] = fRec84[0];
			iRec86[1] = iRec86[0];
			iRec87[1] = iRec87[0];
			fRec82[1] = fRec82[0];
			fRec90[1] = fRec90[0];
			iRec92[1] = iRec92[0];
			iRec93[1] = iRec93[0];
			fRec88[1] = fRec88[0];
			fRec96[1] = fRec96[0];
			iRec98[1] = iRec98[0];
			iRec99[1] = iRec99[0];
			fRec94[1] = fRec94[0];
			fRec102[1] = fRec102[0];
			iRec104[1] = iRec104[0];
			iRec105[1] = iRec105[0];
			fRec100[1] = fRec100[0];
			fRec108[1] = fRec108[0];
			iRec110[1] = iRec110[0];
			iRec111[1] = iRec111[0];
			fRec106[1] = fRec106[0];
			fRec114[1] = fRec114[0];
			iRec116[1] = iRec116[0];
			iRec117[1] = iRec117[0];
			fRec112[1] = fRec112[0];
			fRec0[1] = fRec0[0];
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
		}
	}
};
dsp* makeFr_swell()    { return new Fr_swell(); }

class Fr_gated : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	int iVec0[2];
	float fRec1[2];
	int IOTA0;
	float fVec1[512];
	float fRec18[2];
	float fVec2[1024];
	float fRec16[2];
	float fVec3[1024];
	float fRec14[2];
	float fVec4[512];
	int iConst5;
	float fConst7;
	int iConst8;
	float fConst9;
	float fRec12[2];
	float fVec5[4096];
	int iConst12;
	float fConst14;
	int iConst15;
	float fConst16;
	float fConst18;
	float fConst19;
	float fRec10[2];
	float fVec6[512];
	float fRec28[2];
	float fVec7[1024];
	float fRec26[2];
	float fVec8[1024];
	float fRec24[2];
	float fVec9[1024];
	int iConst22;
	float fConst24;
	int iConst25;
	float fConst26;
	float fRec22[2];
	float fVec10[4096];
	int iConst29;
	float fConst31;
	int iConst32;
	float fConst33;
	float fRec20[2];
	float fVec11[1024];
	int iConst36;
	float fConst38;
	int iConst39;
	float fConst40;
	float fRec32[2];
	float fVec12[8192];
	int iConst43;
	float fConst45;
	int iConst46;
	float fConst47;
	float fRec30[2];
	float fVec13[256];
	int iConst50;
	float fConst52;
	int iConst53;
	float fConst54;
	float fRec36[2];
	float fVec14[4096];
	int iConst57;
	float fConst59;
	int iConst60;
	float fConst61;
	float fRec34[2];
	float fVec15[2048];
	int iConst64;
	float fConst66;
	int iConst67;
	float fConst68;
	float fRec40[2];
	float fVec16[8192];
	int iConst71;
	float fConst73;
	int iConst74;
	float fConst75;
	float fRec38[2];
	float fVec17[2048];
	int iConst78;
	float fConst80;
	int iConst81;
	float fConst82;
	float fRec44[2];
	float fVec18[8192];
	int iConst85;
	float fConst87;
	int iConst88;
	float fConst89;
	float fRec42[2];
	float fVec19[1024];
	int iConst92;
	float fConst94;
	int iConst95;
	float fConst96;
	float fRec48[2];
	float fVec20[8192];
	int iConst99;
	float fConst101;
	int iConst102;
	float fConst103;
	float fRec46[2];
	float fVec21[2048];
	int iConst106;
	float fConst108;
	int iConst109;
	float fConst110;
	float fRec52[2];
	float fVec22[16384];
	int iConst113;
	float fConst115;
	int iConst116;
	float fConst117;
	float fRec50[2];
	float fRec2[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	FAUSTFLOAT fHslider1;
 public:
	Fr_gated() {}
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
		float fConst17 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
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
		fHslider0 = FAUSTFLOAT(0.22f);
		fHslider1 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec0[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec1[l2] = 0.0f;
		}
		IOTA0 = 0;
		for (int l3 = 0; l3 < 512; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec18[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 1024; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec16[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 1024; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec14[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 512; l9 = l9 + 1) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec12[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 4096; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec10[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 512; l13 = l13 + 1) {
			fVec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec28[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 1024; l15 = l15 + 1) {
			fVec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec26[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 1024; l17 = l17 + 1) {
			fVec8[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec24[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 1024; l19 = l19 + 1) {
			fVec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec22[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 4096; l21 = l21 + 1) {
			fVec10[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec20[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 1024; l23 = l23 + 1) {
			fVec11[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec32[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 8192; l25 = l25 + 1) {
			fVec12[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec30[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 256; l27 = l27 + 1) {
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
		for (int l31 = 0; l31 < 2048; l31 = l31 + 1) {
			fVec15[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec40[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 8192; l33 = l33 + 1) {
			fVec16[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec38[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2048; l35 = l35 + 1) {
			fVec17[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec44[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 8192; l37 = l37 + 1) {
			fVec18[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec42[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 1024; l39 = l39 + 1) {
			fVec19[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec48[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 8192; l41 = l41 + 1) {
			fVec20[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec46[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2048; l43 = l43 + 1) {
			fVec21[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec52[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 16384; l45 = l45 + 1) {
			fVec22[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec50[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec2[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec3[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec4[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec5[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec6[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec7[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec8[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec9[l54] = 0.0f;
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
	virtual Fr_gated* clone() {
		return new Fr_gated();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Gate", &fHslider0, FAUSTFLOAT(0.22f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.00075f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Level", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0012f));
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
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = std::fabs(fTemp1 + fTemp0);
			float fTemp3 = ((fTemp2 > fRec0[1]) ? fConst2 : fSlow2);
			fRec0[0] = fTemp2 * (1.0f - fTemp3) + fRec0[1] * fTemp3;
			int iTemp4 = fRec0[0] > 0.02f;
			iVec0[0] = iTemp4;
			fRec1[0] = 0.99f * (fRec1[1] + std::min<float>(3.4028235e+38f, float(iVec0[1] - iTemp4)));
			float fTemp5 = fRec1[0] + float(iTemp4);
			float fTemp6 = fTemp0 - 0.6f * fRec18[1];
			fVec1[IOTA0 & 511] = fTemp6;
			fRec18[0] = fVec1[(IOTA0 - 346) & 511];
			float fRec19 = 0.6f * fTemp6;
			float fTemp7 = fRec19 + fRec18[1] - 0.6f * fRec16[1];
			fVec2[IOTA0 & 1023] = fTemp7;
			fRec16[0] = fVec2[(IOTA0 - 617) & 1023];
			float fRec17 = 0.6f * fTemp7;
			float fTemp8 = fRec17 + fRec16[1] - 0.6f * fRec14[1];
			fVec3[IOTA0 & 1023] = fTemp8;
			fRec14[0] = fVec3[(IOTA0 - 888) & 1023];
			float fRec15 = 0.6f * fTemp8;
			float fTemp9 = fRec15 + fRec14[1];
			float fTemp10 = fTemp9 - 0.6f * fRec12[1];
			fVec4[IOTA0 & 511] = fTemp10;
			fRec12[0] = fConst9 * fVec4[(IOTA0 - iConst8) & 511] + fConst7 * fVec4[(IOTA0 - iConst5) & 511];
			float fRec13 = 0.6f * fTemp10;
			float fTemp11 = fRec12[1] + fRec13 + fRec3[1];
			fVec5[IOTA0 & 4095] = fTemp11;
			float fTemp12 = fConst16 * fVec5[(IOTA0 - iConst15) & 4095] + fConst14 * fVec5[(IOTA0 - iConst12) & 4095] - fRec10[1];
			fRec10[0] = fRec10[1] + fConst19 * fTemp12;
			float fRec11 = fRec10[1] + fConst18 * fTemp12;
			float fTemp13 = 0.97925425f * fRec11;
			float fTemp14 = fTemp1 - 0.6f * fRec28[1];
			fVec6[IOTA0 & 511] = fTemp14;
			fRec28[0] = fVec6[(IOTA0 - 346) & 511];
			float fRec29 = 0.6f * fTemp14;
			float fTemp15 = fRec29 + fRec28[1] - 0.6f * fRec26[1];
			fVec7[IOTA0 & 1023] = fTemp15;
			fRec26[0] = fVec7[(IOTA0 - 617) & 1023];
			float fRec27 = 0.6f * fTemp15;
			float fTemp16 = fRec27 + fRec26[1] - 0.6f * fRec24[1];
			fVec8[IOTA0 & 1023] = fTemp16;
			fRec24[0] = fVec8[(IOTA0 - 888) & 1023];
			float fRec25 = 0.6f * fTemp16;
			float fTemp17 = fRec25 + fRec24[1];
			float fTemp18 = fTemp17 - 0.6f * fRec22[1];
			fVec9[IOTA0 & 1023] = fTemp18;
			fRec22[0] = fConst26 * fVec9[(IOTA0 - iConst25) & 1023] + fConst24 * fVec9[(IOTA0 - iConst22) & 1023];
			float fRec23 = 0.6f * fTemp18;
			float fTemp19 = fRec22[1] + fRec23 + fRec4[1];
			fVec10[IOTA0 & 4095] = fTemp19;
			float fTemp20 = fConst33 * fVec10[(IOTA0 - iConst32) & 4095] + fConst31 * fVec10[(IOTA0 - iConst29) & 4095] - fRec20[1];
			fRec20[0] = fRec20[1] + fConst19 * fTemp20;
			float fRec21 = fRec20[1] + fConst18 * fTemp20;
			float fTemp21 = 0.9760399f * fRec21;
			float fTemp22 = fTemp17 - 0.6f * fRec32[1];
			fVec11[IOTA0 & 1023] = fTemp22;
			fRec32[0] = fConst40 * fVec11[(IOTA0 - iConst39) & 1023] + fConst38 * fVec11[(IOTA0 - iConst36) & 1023];
			float fRec33 = 0.6f * fTemp22;
			float fTemp23 = fRec32[1] + fRec33 + fRec6[1];
			fVec12[IOTA0 & 8191] = fTemp23;
			float fTemp24 = fConst47 * fVec12[(IOTA0 - iConst46) & 8191] + fConst45 * fVec12[(IOTA0 - iConst43) & 8191] - fRec30[1];
			fRec30[0] = fRec30[1] + fConst19 * fTemp24;
			float fRec31 = fRec30[1] + fConst18 * fTemp24;
			float fTemp25 = 0.96712095f * fRec31;
			float fTemp26 = fTemp17 - 0.6f * fRec36[1];
			fVec13[IOTA0 & 255] = fTemp26;
			fRec36[0] = fConst54 * fVec13[(IOTA0 - iConst53) & 255] + fConst52 * fVec13[(IOTA0 - iConst50) & 255];
			float fRec37 = 0.6f * fTemp26;
			float fTemp27 = fRec36[1] + fRec37 + fRec2[1];
			fVec14[IOTA0 & 4095] = fTemp27;
			float fTemp28 = fConst61 * fVec14[(IOTA0 - iConst60) & 4095] + fConst59 * fVec14[(IOTA0 - iConst57) & 4095] - fRec34[1];
			fRec34[0] = fRec34[1] + fConst19 * fTemp28;
			float fRec35 = fRec34[1] + fConst18 * fTemp28;
			float fTemp29 = 0.98256207f * fRec35;
			float fTemp30 = fTemp29 + fTemp25;
			float fTemp31 = fTemp17 - 0.6f * fRec40[1];
			fVec15[IOTA0 & 2047] = fTemp31;
			fRec40[0] = fConst68 * fVec15[(IOTA0 - iConst67) & 2047] + fConst66 * fVec15[(IOTA0 - iConst64) & 2047];
			float fRec41 = 0.6f * fTemp31;
			float fTemp32 = fRec40[1] + fRec41 + fRec8[1];
			fVec16[IOTA0 & 8191] = fTemp32;
			float fTemp33 = fConst75 * fVec16[(IOTA0 - iConst74) & 8191] + fConst73 * fVec16[(IOTA0 - iConst71) & 8191] - fRec38[1];
			fRec38[0] = fRec38[1] + fConst19 * fTemp33;
			float fRec39 = fRec38[1] + fConst18 * fTemp33;
			float fTemp34 = 0.95496154f * fRec39;
			float fTemp35 = fTemp34 + fTemp30 + fTemp21;
			float fTemp36 = fTemp9 - 0.6f * fRec44[1];
			fVec17[IOTA0 & 2047] = fTemp36;
			fRec44[0] = fConst82 * fVec17[(IOTA0 - iConst81) & 2047] + fConst80 * fVec17[(IOTA0 - iConst78) & 2047];
			float fRec45 = 0.6f * fTemp36;
			float fTemp37 = fRec44[1] + fRec45 + fRec7[1];
			fVec18[IOTA0 & 8191] = fTemp37;
			float fTemp38 = fConst89 * fVec18[(IOTA0 - iConst88) & 8191] + fConst87 * fVec18[(IOTA0 - iConst85) & 8191] - fRec42[1];
			fRec42[0] = fRec42[1] + fConst19 * fTemp38;
			float fRec43 = fRec42[1] + fConst18 * fTemp38;
			float fTemp39 = 0.9620651f * fRec43;
			float fTemp40 = fTemp9 - 0.6f * fRec48[1];
			fVec19[IOTA0 & 1023] = fTemp40;
			fRec48[0] = fConst96 * fVec19[(IOTA0 - iConst95) & 1023] + fConst94 * fVec19[(IOTA0 - iConst92) & 1023];
			float fRec49 = 0.6f * fTemp40;
			float fTemp41 = fRec48[1] + fRec49 + fRec5[1];
			fVec20[IOTA0 & 8191] = fTemp41;
			float fTemp42 = fConst103 * fVec20[(IOTA0 - iConst102) & 8191] + fConst101 * fVec20[(IOTA0 - iConst99) & 8191] - fRec46[1];
			fRec46[0] = fRec46[1] + fConst19 * fTemp42;
			float fRec47 = fRec46[1] + fConst18 * fTemp42;
			float fTemp43 = 0.9715165f * fRec47;
			float fTemp44 = fTemp9 - 0.6f * fRec52[1];
			fVec21[IOTA0 & 2047] = fTemp44;
			fRec52[0] = fConst110 * fVec21[(IOTA0 - iConst109) & 2047] + fConst108 * fVec21[(IOTA0 - iConst106) & 2047];
			float fRec53 = 0.6f * fTemp44;
			float fTemp45 = fRec52[1] + fRec53 + fRec9[1];
			fVec22[IOTA0 & 16383] = fTemp45;
			float fTemp46 = fConst117 * fVec22[(IOTA0 - iConst116) & 16383] + fConst115 * fVec22[(IOTA0 - iConst113) & 16383] - fRec50[1];
			fRec50[0] = fRec50[1] + fConst19 * fTemp46;
			float fRec51 = fRec50[1] + fConst18 * fTemp46;
			float fTemp47 = 0.9480828f * fRec51;
			fRec2[0] = 0.35355338f * (fTemp47 + fTemp43 + fTemp39 + fTemp35 + fTemp13);
			fRec3[0] = 0.35355338f * (fTemp35 - (fTemp47 + fTemp13 + fTemp39 + fTemp43));
			float fTemp48 = fTemp21 + fTemp34;
			fRec4[0] = 0.35355338f * (fTemp39 + fTemp30 + fTemp13 - (fTemp47 + fTemp48 + fTemp43));
			fRec5[0] = 0.35355338f * (fTemp47 + fTemp30 + fTemp43 - (fTemp39 + fTemp48 + fTemp13));
			float fTemp49 = fTemp25 + fTemp34;
			float fTemp50 = fTemp29 + fTemp21;
			fRec6[0] = 0.35355338f * (fTemp43 + fTemp13 + fTemp50 - (fTemp47 + fTemp39 + fTemp49));
			fRec7[0] = 0.35355338f * (fTemp47 + fTemp39 + fTemp50 - (fTemp43 + fTemp13 + fTemp49));
			float fTemp51 = fTemp25 + fTemp21;
			float fTemp52 = fTemp29 + fTemp34;
			fRec8[0] = 0.35355338f * (fTemp47 + fTemp13 + fTemp52 - (fTemp43 + fTemp39 + fTemp51));
			fRec9[0] = 0.35355338f * (fTemp43 + fTemp39 + fTemp52 - (fTemp47 + fTemp13 + fTemp51));
			output0[i0] = FAUSTFLOAT(fTemp1 + fSlow3 * (fRec2[0] + fRec4[0] + fRec6[0] + fRec8[0]) * fTemp5);
			output1[i0] = FAUSTFLOAT(fTemp0 + fSlow3 * (fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0]) * fTemp5);
			fRec0[1] = fRec0[0];
			iVec0[1] = iVec0[0];
			fRec1[1] = fRec1[0];
			IOTA0 = IOTA0 + 1;
			fRec18[1] = fRec18[0];
			fRec16[1] = fRec16[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
			fRec10[1] = fRec10[0];
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec22[1] = fRec22[0];
			fRec20[1] = fRec20[0];
			fRec32[1] = fRec32[0];
			fRec30[1] = fRec30[0];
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
dsp* makeFr_gated()    { return new Fr_gated(); }

class Fr_darkSIG0 {
  private:
	int iVec3[2];
	int iRec20[2];
  public:
	int getNumInputsFr_darkSIG0() {
		return 0;
	}
	int getNumOutputsFr_darkSIG0() {
		return 1;
	}
	void instanceInitFr_darkSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec3[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec20[l5] = 0;
		}
	}
	void fillFr_darkSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec3[0] = 1;
			iRec20[0] = (iVec3[1] + iRec20[1]) % 65536;
			table[i1] = std::cos(9.58738e-05f * float(iRec20[0]));
			iVec3[1] = iVec3[0];
			iRec20[1] = iRec20[0];
		}
	}
};
static Fr_darkSIG0* newFr_darkSIG0() { return (Fr_darkSIG0*)new Fr_darkSIG0(); }
static void deleteFr_darkSIG0(Fr_darkSIG0* dsp) { delete dsp; }
class Fr_darkSIG1 {
  private:
	int iVec4[2];
	int iRec23[2];
  public:
	int getNumInputsFr_darkSIG1() {
		return 0;
	}
	int getNumOutputsFr_darkSIG1() {
		return 1;
	}
	void instanceInitFr_darkSIG1(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec4[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec23[l9] = 0;
		}
	}
	void fillFr_darkSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec4[0] = 1;
			iRec23[0] = (iVec4[1] + iRec23[1]) % 65536;
			table[i2] = std::sin(9.58738e-05f * float(iRec23[0]));
			iVec4[1] = iVec4[0];
			iRec23[1] = iRec23[0];
		}
	}
};
static Fr_darkSIG1* newFr_darkSIG1() { return (Fr_darkSIG1*)new Fr_darkSIG1(); }
static void deleteFr_darkSIG1(Fr_darkSIG1* dsp) { delete dsp; }
static float ftbl0Fr_darkSIG0[65536];
static float ftbl1Fr_darkSIG1[65536];
class Fr_dark : public dsp {
 private:
	int iVec0[2];
	int IOTA0;
	float fVec1[512];
	int fSampleRate;
	int iConst3;
	float fConst5;
	int iConst6;
	float fConst7;
	float fRec18[2];
	float fVec2[16384];
	FAUSTFLOAT fHslider0;
	float fConst8;
	int iRec21[2];
	int iRec22[2];
	float fConst9;
	FAUSTFLOAT fHslider1;
	float fConst10;
	float fRec16[2];
	FAUSTFLOAT fHslider2;
	float fVec5[1024];
	int iConst13;
	float fConst15;
	int iConst16;
	float fConst17;
	float fRec26[2];
	float fVec6[16384];
	float fConst18;
	int iRec28[2];
	int iRec29[2];
	float fConst19;
	float fRec24[2];
	float fVec7[1024];
	int iConst22;
	float fConst24;
	int iConst25;
	float fConst26;
	float fRec32[2];
	float fVec8[32768];
	float fConst27;
	int iRec34[2];
	int iRec35[2];
	float fConst28;
	float fRec30[2];
	float fVec9[2048];
	int iConst31;
	float fConst33;
	int iConst34;
	float fConst35;
	float fRec38[2];
	float fVec10[65536];
	float fConst36;
	int iRec40[2];
	int iRec41[2];
	float fConst37;
	float fRec36[2];
	float fVec11[256];
	int iConst40;
	float fConst42;
	int iConst43;
	float fConst44;
	float fRec44[2];
	float fVec12[16384];
	float fConst45;
	int iRec46[2];
	int iRec47[2];
	float fConst46;
	float fRec42[2];
	float fVec13[4096];
	int iConst49;
	float fConst51;
	int iConst52;
	float fConst53;
	float fRec50[2];
	float fVec14[65536];
	float fConst54;
	int iRec52[2];
	int iRec53[2];
	float fConst55;
	float fRec48[2];
	float fVec15[2048];
	int iConst58;
	float fConst60;
	int iConst61;
	float fConst62;
	float fRec56[2];
	float fVec16[65536];
	float fConst63;
	int iRec58[2];
	int iRec59[2];
	float fConst64;
	float fRec54[2];
	float fVec17[2048];
	int iConst67;
	float fConst69;
	int iConst70;
	float fConst71;
	float fRec62[2];
	float fVec18[32768];
	float fConst72;
	int iRec64[2];
	int iRec65[2];
	float fConst73;
	float fRec60[2];
	float fVec19[4096];
	int iConst76;
	float fConst78;
	int iConst79;
	float fConst80;
	float fRec68[2];
	float fVec20[65536];
	float fConst81;
	int iRec70[2];
	int iRec71[2];
	float fConst82;
	float fRec66[2];
	float fVec21[2048];
	int iConst85;
	float fConst87;
	int iConst88;
	float fConst89;
	float fRec74[2];
	float fVec22[65536];
	float fConst90;
	int iRec76[2];
	int iRec77[2];
	float fConst91;
	float fRec72[2];
	float fVec23[2048];
	int iConst94;
	float fConst96;
	int iConst97;
	float fConst98;
	float fRec80[2];
	float fVec24[32768];
	float fConst99;
	int iRec82[2];
	int iRec83[2];
	float fConst100;
	float fRec78[2];
	float fVec25[4096];
	int iConst103;
	float fConst105;
	int iConst106;
	float fConst107;
	float fRec86[2];
	float fVec26[65536];
	float fConst108;
	int iRec88[2];
	int iRec89[2];
	float fConst109;
	float fRec84[2];
	float fVec27[1024];
	int iConst112;
	float fConst114;
	int iConst115;
	float fConst116;
	float fRec92[2];
	float fVec28[16384];
	float fConst117;
	int iRec94[2];
	int iRec95[2];
	float fConst118;
	float fRec90[2];
	float fVec29[4096];
	int iConst121;
	float fConst123;
	int iConst124;
	float fConst125;
	float fRec98[2];
	float fVec30[65536];
	float fConst126;
	int iRec100[2];
	int iRec101[2];
	float fConst127;
	float fRec96[2];
	float fVec31[2048];
	int iConst130;
	float fConst132;
	int iConst133;
	float fConst134;
	float fRec104[2];
	float fVec32[32768];
	float fConst135;
	int iRec106[2];
	int iRec107[2];
	float fConst136;
	float fRec102[2];
	float fVec33[4096];
	int iConst139;
	float fConst141;
	int iConst142;
	float fConst143;
	float fRec110[2];
	float fVec34[65536];
	float fConst144;
	int iRec112[2];
	int iRec113[2];
	float fConst145;
	float fRec108[2];
	float fRec0[2];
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
	FAUSTFLOAT fHslider3;
 public:
	Fr_dark() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fr_darkSIG0* sig0 = newFr_darkSIG0();
		sig0->instanceInitFr_darkSIG0(sample_rate);
		sig0->fillFr_darkSIG0(65536, ftbl0Fr_darkSIG0);
		Fr_darkSIG1* sig1 = newFr_darkSIG1();
		sig1->instanceInitFr_darkSIG1(sample_rate);
		sig1->fillFr_darkSIG1(65536, ftbl1Fr_darkSIG1);
		deleteFr_darkSIG0(sig0);
		deleteFr_darkSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = std::max<float>(0.0f, 0.0018333333f * fConst0 + -1.0f);
		int iConst2 = int(std::min<float>(4097.0f, fConst1));
		iConst3 = std::min<int>(4097, std::max<int>(0, iConst2 + 1));
		float fConst4 = std::floor(fConst1);
		fConst5 = fConst1 - fConst4;
		iConst6 = std::min<int>(4097, std::max<int>(0, iConst2));
		fConst7 = fConst4 + (1.0f - fConst1);
		fConst8 = 1.07f / fConst0;
		fConst9 = 0.059179414f * fConst0;
		fConst10 = 3.1415927f / fConst0;
		float fConst11 = std::max<float>(0.0f, 0.0028125f * fConst0 + -1.0f);
		int iConst12 = int(std::min<float>(4097.0f, fConst11));
		iConst13 = std::min<int>(4097, std::max<int>(0, iConst12 + 1));
		float fConst14 = std::floor(fConst11);
		fConst15 = fConst11 - fConst14;
		iConst16 = std::min<int>(4097, std::max<int>(0, iConst12));
		fConst17 = fConst14 + (1.0f - fConst11);
		fConst18 = 1.14f / fConst0;
		fConst19 = 0.06846087f * fConst0;
		float fConst20 = std::max<float>(0.0f, 0.0047708335f * fConst0 + -1.0f);
		int iConst21 = int(std::min<float>(4097.0f, fConst20));
		iConst22 = std::min<int>(4097, std::max<int>(0, iConst21 + 1));
		float fConst23 = std::floor(fConst20);
		fConst24 = fConst20 - fConst23;
		iConst25 = std::min<int>(4097, std::max<int>(0, iConst21));
		fConst26 = fConst23 + (1.0f - fConst20);
		fConst27 = 1.28f / fConst0;
		fConst28 = 0.09437493f * fConst0;
		float fConst29 = std::max<float>(0.0f, 0.0086875f * fConst0 + -1.0f);
		int iConst30 = int(std::min<float>(4097.0f, fConst29));
		iConst31 = std::min<int>(4097, std::max<int>(0, iConst30 + 1));
		float fConst32 = std::floor(fConst29);
		fConst33 = fConst29 - fConst32;
		iConst34 = std::min<int>(4097, std::max<int>(0, iConst30));
		fConst35 = fConst32 + (1.0f - fConst29);
		fConst36 = 1.56f / fConst0;
		fConst37 = 0.17931718f * fConst0;
		float fConst38 = std::max<float>(0.0f, 0.0008541667f * fConst0 + -1.0f);
		int iConst39 = int(std::min<float>(4097.0f, fConst38));
		iConst40 = std::min<int>(4097, std::max<int>(0, iConst39 + 1));
		float fConst41 = std::floor(fConst38);
		fConst42 = fConst38 - fConst41;
		iConst43 = std::min<int>(4097, std::max<int>(0, iConst39));
		fConst44 = fConst41 + (1.0f - fConst38);
		fConst45 = 1.0f / fConst0;
		fConst46 = 0.04966f * fConst0;
		float fConst47 = std::max<float>(0.0f, 0.012604167f * fConst0 + -1.0f);
		int iConst48 = int(std::min<float>(4097.0f, fConst47));
		iConst49 = std::min<int>(4097, std::max<int>(0, iConst48 + 1));
		float fConst50 = std::floor(fConst47);
		fConst51 = fConst47 - fConst50;
		iConst52 = std::min<int>(4097, std::max<int>(0, iConst48));
		fConst53 = fConst50 + (1.0f - fConst47);
		fConst54 = 1.84f / fConst0;
		fConst55 = 0.3308442f * fConst0;
		float fConst56 = std::max<float>(0.0f, 0.010645834f * fConst0 + -1.0f);
		int iConst57 = int(std::min<float>(4097.0f, fConst56));
		iConst58 = std::min<int>(4097, std::max<int>(0, iConst57 + 1));
		float fConst59 = std::floor(fConst56);
		fConst60 = fConst56 - fConst59;
		iConst61 = std::min<int>(4097, std::max<int>(0, iConst57));
		fConst62 = fConst59 + (1.0f - fConst56);
		fConst63 = 1.7f / fConst0;
		fConst64 = 0.23999612f * fConst0;
		float fConst65 = std::max<float>(0.0f, 0.0067291665f * fConst0 + -1.0f);
		int iConst66 = int(std::min<float>(4097.0f, fConst65));
		iConst67 = std::min<int>(4097, std::max<int>(0, iConst66 + 1));
		float fConst68 = std::floor(fConst65);
		fConst69 = fConst65 - fConst68;
		iConst70 = std::min<int>(4097, std::max<int>(0, iConst66));
		fConst71 = fConst68 + (1.0f - fConst65);
		fConst72 = 1.42f / fConst0;
		fConst73 = 0.13009173f * fConst0;
		float fConst74 = std::max<float>(0.0f, 0.0145625f * fConst0 + -1.0f);
		int iConst75 = int(std::min<float>(4097.0f, fConst74));
		iConst76 = std::min<int>(4097, std::max<int>(0, iConst75 + 1));
		float fConst77 = std::floor(fConst74);
		fConst78 = fConst74 - fConst77;
		iConst79 = std::min<int>(4097, std::max<int>(0, iConst75));
		fConst80 = fConst77 + (1.0f - fConst74);
		fConst81 = 1.98f / fConst0;
		fConst82 = 0.45605958f * fConst0;
		float fConst83 = std::max<float>(0.0f, 0.009666666f * fConst0 + -1.0f);
		int iConst84 = int(std::min<float>(4097.0f, fConst83));
		iConst85 = std::min<int>(4097, std::max<int>(0, iConst84 + 1));
		float fConst86 = std::floor(fConst83);
		fConst87 = fConst83 - fConst86;
		iConst88 = std::min<int>(4097, std::max<int>(0, iConst84));
		fConst89 = fConst86 + (1.0f - fConst83);
		fConst90 = 1.63f / fConst0;
		fConst91 = 0.207463f * fConst0;
		float fConst92 = std::max<float>(0.0f, 0.00575f * fConst0 + -1.0f);
		int iConst93 = int(std::min<float>(4097.0f, fConst92));
		iConst94 = std::min<int>(4097, std::max<int>(0, iConst93 + 1));
		float fConst95 = std::floor(fConst92);
		fConst96 = fConst92 - fConst95;
		iConst97 = std::min<int>(4097, std::max<int>(0, iConst93));
		fConst98 = fConst95 + (1.0f - fConst92);
		fConst99 = 1.35f / fConst0;
		fConst100 = 0.109170936f * fConst0;
		float fConst101 = std::max<float>(0.0f, 0.013583333f * fConst0 + -1.0f);
		int iConst102 = int(std::min<float>(4097.0f, fConst101));
		iConst103 = std::min<int>(4097, std::max<int>(0, iConst102 + 1));
		float fConst104 = std::floor(fConst101);
		fConst105 = fConst101 - fConst104;
		iConst106 = std::min<int>(4097, std::max<int>(0, iConst102));
		fConst107 = fConst104 + (1.0f - fConst101);
		fConst108 = 1.91f / fConst0;
		fConst109 = 0.38270634f * fConst0;
		float fConst110 = std::max<float>(0.0f, 0.0037916666f * fConst0 + -1.0f);
		int iConst111 = int(std::min<float>(4097.0f, fConst110));
		iConst112 = std::min<int>(4097, std::max<int>(0, iConst111 + 1));
		float fConst113 = std::floor(fConst110);
		fConst114 = fConst110 - fConst113;
		iConst115 = std::min<int>(4097, std::max<int>(0, iConst111));
		fConst116 = fConst113 + (1.0f - fConst110);
		fConst117 = 1.21f / fConst0;
		fConst118 = 0.081573814f * fConst0;
		float fConst119 = std::max<float>(0.0f, 0.011625f * fConst0 + -1.0f);
		int iConst120 = int(std::min<float>(4097.0f, fConst119));
		iConst121 = std::min<int>(4097, std::max<int>(0, iConst120 + 1));
		float fConst122 = std::floor(fConst119);
		fConst123 = fConst119 - fConst122;
		iConst124 = std::min<int>(4097, std::max<int>(0, iConst120));
		fConst125 = fConst122 + (1.0f - fConst119);
		fConst126 = 1.77f / fConst0;
		fConst127 = 0.28597343f * fConst0;
		float fConst128 = std::max<float>(0.0f, 0.0077083334f * fConst0 + -1.0f);
		int iConst129 = int(std::min<float>(4097.0f, fConst128));
		iConst130 = std::min<int>(4097, std::max<int>(0, iConst129 + 1));
		float fConst131 = std::floor(fConst128);
		fConst132 = fConst128 - fConst131;
		iConst133 = std::min<int>(4097, std::max<int>(0, iConst129));
		fConst134 = fConst131 + (1.0f - fConst128);
		fConst135 = 1.49f / fConst0;
		fConst136 = 0.15049931f * fConst0;
		float fConst137 = std::max<float>(0.0f, 0.015541667f * fConst0 + -1.0f);
		int iConst138 = int(std::min<float>(4097.0f, fConst137));
		iConst139 = std::min<int>(4097, std::max<int>(0, iConst138 + 1));
		float fConst140 = std::floor(fConst137);
		fConst141 = fConst137 - fConst140;
		iConst142 = std::min<int>(4097, std::max<int>(0, iConst138));
		fConst143 = fConst140 + (1.0f - fConst137);
		fConst144 = 2.05f / fConst0;
		fConst145 = 0.52759206f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(1.4e+03f);
		fHslider2 = FAUSTFLOAT(7.0f);
		fHslider3 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 512; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec18[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 16384; l3 = l3 + 1) {
			fVec2[l3] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec21[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec22[l7] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec16[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 1024; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec26[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 16384; l13 = l13 + 1) {
			fVec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec28[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec29[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec24[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 1024; l17 = l17 + 1) {
			fVec7[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec32[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 32768; l19 = l19 + 1) {
			fVec8[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec34[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec35[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec30[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2048; l23 = l23 + 1) {
			fVec9[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec38[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 65536; l25 = l25 + 1) {
			fVec10[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec40[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			iRec41[l27] = 0;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec36[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 256; l29 = l29 + 1) {
			fVec11[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec44[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 16384; l31 = l31 + 1) {
			fVec12[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			iRec46[l32] = 0;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			iRec47[l33] = 0;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec42[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 4096; l35 = l35 + 1) {
			fVec13[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec50[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 65536; l37 = l37 + 1) {
			fVec14[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			iRec52[l38] = 0;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			iRec53[l39] = 0;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec48[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2048; l41 = l41 + 1) {
			fVec15[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec56[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 65536; l43 = l43 + 1) {
			fVec16[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			iRec58[l44] = 0;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			iRec59[l45] = 0;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec54[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2048; l47 = l47 + 1) {
			fVec17[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec62[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 32768; l49 = l49 + 1) {
			fVec18[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			iRec64[l50] = 0;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			iRec65[l51] = 0;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec60[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 4096; l53 = l53 + 1) {
			fVec19[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec68[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 65536; l55 = l55 + 1) {
			fVec20[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			iRec70[l56] = 0;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			iRec71[l57] = 0;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec66[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2048; l59 = l59 + 1) {
			fVec21[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec74[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 65536; l61 = l61 + 1) {
			fVec22[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			iRec76[l62] = 0;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			iRec77[l63] = 0;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec72[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2048; l65 = l65 + 1) {
			fVec23[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec80[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 32768; l67 = l67 + 1) {
			fVec24[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			iRec82[l68] = 0;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			iRec83[l69] = 0;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec78[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 4096; l71 = l71 + 1) {
			fVec25[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec86[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 65536; l73 = l73 + 1) {
			fVec26[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			iRec88[l74] = 0;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			iRec89[l75] = 0;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec84[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 1024; l77 = l77 + 1) {
			fVec27[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec92[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 16384; l79 = l79 + 1) {
			fVec28[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			iRec94[l80] = 0;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			iRec95[l81] = 0;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec90[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 4096; l83 = l83 + 1) {
			fVec29[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec98[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 65536; l85 = l85 + 1) {
			fVec30[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			iRec100[l86] = 0;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			iRec101[l87] = 0;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec96[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2048; l89 = l89 + 1) {
			fVec31[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec104[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 32768; l91 = l91 + 1) {
			fVec32[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			iRec106[l92] = 0;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			iRec107[l93] = 0;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec102[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 4096; l95 = l95 + 1) {
			fVec33[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			fRec110[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 65536; l97 = l97 + 1) {
			fVec34[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			iRec112[l98] = 0;
		}
		for (int l99 = 0; l99 < 2; l99 = l99 + 1) {
			iRec113[l99] = 0;
		}
		for (int l100 = 0; l100 < 2; l100 = l100 + 1) {
			fRec108[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fRec0[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = l102 + 1) {
			fRec1[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 2; l103 = l103 + 1) {
			fRec2[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fRec3[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = l105 + 1) {
			fRec4[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = l106 + 1) {
			fRec5[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec6[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = l108 + 1) {
			fRec7[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 2; l109 = l109 + 1) {
			fRec8[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = l110 + 1) {
			fRec9[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = l111 + 1) {
			fRec10[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fRec11[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = l113 + 1) {
			fRec12[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2; l114 = l114 + 1) {
			fRec13[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = l115 + 1) {
			fRec14[l115] = 0.0f;
		}
		for (int l116 = 0; l116 < 2; l116 = l116 + 1) {
			fRec15[l116] = 0.0f;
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
	virtual Fr_dark* clone() {
		return new Fr_dark();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider2, FAUSTFLOAT(7.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.017f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(1.4e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(6e+03f), FAUSTFLOAT(5.7f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Crawl", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.03f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00197f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst8 * fSlow0;
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst10 * float(fHslider1), 1.5676547f)));
		float fSlow7 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 + 1.0f));
		float fSlow8 = 2.0f * fSlow7;
		float fSlow9 = float(fHslider2);
		float fSlow10 = std::pow(0.001f, 0.059179414f / fSlow9);
		float fSlow11 = fConst18 * fSlow0;
		float fSlow12 = 1.0737418e+09f * (fSlow11 - std::rint(fSlow11));
		float fSlow13 = std::floor(fSlow12);
		int iSlow14 = int(16777216.0f * (fSlow12 - fSlow13));
		int iSlow15 = int(fSlow13);
		float fSlow16 = std::pow(0.001f, 0.06846087f / fSlow9);
		float fSlow17 = fConst27 * fSlow0;
		float fSlow18 = 1.0737418e+09f * (fSlow17 - std::rint(fSlow17));
		float fSlow19 = std::floor(fSlow18);
		int iSlow20 = int(16777216.0f * (fSlow18 - fSlow19));
		int iSlow21 = int(fSlow19);
		float fSlow22 = std::pow(0.001f, 0.09437493f / fSlow9);
		float fSlow23 = fConst36 * fSlow0;
		float fSlow24 = 1.0737418e+09f * (fSlow23 - std::rint(fSlow23));
		float fSlow25 = std::floor(fSlow24);
		int iSlow26 = int(16777216.0f * (fSlow24 - fSlow25));
		int iSlow27 = int(fSlow25);
		float fSlow28 = std::pow(0.001f, 0.17931718f / fSlow9);
		float fSlow29 = fConst45 * fSlow0;
		float fSlow30 = 1.0737418e+09f * (fSlow29 - std::rint(fSlow29));
		float fSlow31 = std::floor(fSlow30);
		int iSlow32 = int(16777216.0f * (fSlow30 - fSlow31));
		int iSlow33 = int(fSlow31);
		float fSlow34 = std::pow(0.001f, 0.04966f / fSlow9);
		float fSlow35 = fConst54 * fSlow0;
		float fSlow36 = 1.0737418e+09f * (fSlow35 - std::rint(fSlow35));
		float fSlow37 = std::floor(fSlow36);
		int iSlow38 = int(16777216.0f * (fSlow36 - fSlow37));
		int iSlow39 = int(fSlow37);
		float fSlow40 = std::pow(0.001f, 0.3308442f / fSlow9);
		float fSlow41 = fConst63 * fSlow0;
		float fSlow42 = 1.0737418e+09f * (fSlow41 - std::rint(fSlow41));
		float fSlow43 = std::floor(fSlow42);
		int iSlow44 = int(16777216.0f * (fSlow42 - fSlow43));
		int iSlow45 = int(fSlow43);
		float fSlow46 = std::pow(0.001f, 0.23999612f / fSlow9);
		float fSlow47 = fConst72 * fSlow0;
		float fSlow48 = 1.0737418e+09f * (fSlow47 - std::rint(fSlow47));
		float fSlow49 = std::floor(fSlow48);
		int iSlow50 = int(16777216.0f * (fSlow48 - fSlow49));
		int iSlow51 = int(fSlow49);
		float fSlow52 = std::pow(0.001f, 0.13009173f / fSlow9);
		float fSlow53 = fConst81 * fSlow0;
		float fSlow54 = 1.0737418e+09f * (fSlow53 - std::rint(fSlow53));
		float fSlow55 = std::floor(fSlow54);
		int iSlow56 = int(16777216.0f * (fSlow54 - fSlow55));
		int iSlow57 = int(fSlow55);
		float fSlow58 = std::pow(0.001f, 0.45605958f / fSlow9);
		float fSlow59 = fConst90 * fSlow0;
		float fSlow60 = 1.0737418e+09f * (fSlow59 - std::rint(fSlow59));
		float fSlow61 = std::floor(fSlow60);
		int iSlow62 = int(16777216.0f * (fSlow60 - fSlow61));
		int iSlow63 = int(fSlow61);
		float fSlow64 = std::pow(0.001f, 0.207463f / fSlow9);
		float fSlow65 = fConst99 * fSlow0;
		float fSlow66 = 1.0737418e+09f * (fSlow65 - std::rint(fSlow65));
		float fSlow67 = std::floor(fSlow66);
		int iSlow68 = int(16777216.0f * (fSlow66 - fSlow67));
		int iSlow69 = int(fSlow67);
		float fSlow70 = std::pow(0.001f, 0.109170936f / fSlow9);
		float fSlow71 = fConst108 * fSlow0;
		float fSlow72 = 1.0737418e+09f * (fSlow71 - std::rint(fSlow71));
		float fSlow73 = std::floor(fSlow72);
		int iSlow74 = int(16777216.0f * (fSlow72 - fSlow73));
		int iSlow75 = int(fSlow73);
		float fSlow76 = std::pow(0.001f, 0.38270634f / fSlow9);
		float fSlow77 = fConst117 * fSlow0;
		float fSlow78 = 1.0737418e+09f * (fSlow77 - std::rint(fSlow77));
		float fSlow79 = std::floor(fSlow78);
		int iSlow80 = int(16777216.0f * (fSlow78 - fSlow79));
		int iSlow81 = int(fSlow79);
		float fSlow82 = std::pow(0.001f, 0.081573814f / fSlow9);
		float fSlow83 = fConst126 * fSlow0;
		float fSlow84 = 1.0737418e+09f * (fSlow83 - std::rint(fSlow83));
		float fSlow85 = std::floor(fSlow84);
		int iSlow86 = int(16777216.0f * (fSlow84 - fSlow85));
		int iSlow87 = int(fSlow85);
		float fSlow88 = std::pow(0.001f, 0.28597343f / fSlow9);
		float fSlow89 = fConst135 * fSlow0;
		float fSlow90 = 1.0737418e+09f * (fSlow89 - std::rint(fSlow89));
		float fSlow91 = std::floor(fSlow90);
		int iSlow92 = int(16777216.0f * (fSlow90 - fSlow91));
		int iSlow93 = int(fSlow91);
		float fSlow94 = std::pow(0.001f, 0.15049931f / fSlow9);
		float fSlow95 = fConst144 * fSlow0;
		float fSlow96 = 1.0737418e+09f * (fSlow95 - std::rint(fSlow95));
		float fSlow97 = std::floor(fSlow96);
		int iSlow98 = int(16777216.0f * (fSlow96 - fSlow97));
		int iSlow99 = int(fSlow97);
		float fSlow100 = std::pow(0.001f, 0.52759206f / fSlow9);
		float fSlow101 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = float(input1[i0]);
			float fTemp1 = fTemp0 - 0.6f * fRec18[1];
			fVec1[IOTA0 & 511] = fTemp1;
			fRec18[0] = fConst7 * fVec1[(IOTA0 - iConst6) & 511] + fConst5 * fVec1[(IOTA0 - iConst3) & 511];
			float fRec19 = 0.6f * fTemp1;
			float fTemp2 = fRec18[1] + fRec19 + fRec1[1];
			fVec2[IOTA0 & 16383] = fTemp2;
			int iTemp3 = 1 - iVec0[1];
			int iTemp4 = iSlow4 + iRec22[1];
			iRec21[0] = ((iTemp3) ? 0 : (iSlow5 + iRec21[1] + (iTemp4 >> 24)) & 1073741823);
			iRec22[0] = ((iTemp3) ? 0 : iTemp4 & 16777215);
			int iTemp5 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec21[0] >> 6)), 65535));
			float fTemp6 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst9 + 0.002f * (0.5403023f * ftbl1Fr_darkSIG1[iTemp5] + 0.84147096f * ftbl0Fr_darkSIG0[iTemp5] + 1.0f)));
			int iTemp7 = int(std::min<float>(65537.0f, fTemp6));
			float fTemp8 = std::floor(fTemp6);
			float fTemp9 = fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp7))) & 16383] * (fTemp8 + (1.0f - fTemp6)) + (fTemp6 - fTemp8) * fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp7 + 1))) & 16383] - fRec16[1];
			fRec16[0] = fRec16[1] + fSlow8 * fTemp9;
			float fRec17 = fRec16[1] + fSlow7 * fTemp9;
			float fTemp10 = fSlow10 * fRec17;
			float fTemp11 = float(input0[i0]);
			float fTemp12 = fTemp11 - 0.6f * fRec26[1];
			fVec5[IOTA0 & 1023] = fTemp12;
			fRec26[0] = fConst17 * fVec5[(IOTA0 - iConst16) & 1023] + fConst15 * fVec5[(IOTA0 - iConst13) & 1023];
			float fRec27 = 0.6f * fTemp12;
			float fTemp13 = fRec26[1] + fRec27 + fRec2[1];
			fVec6[IOTA0 & 16383] = fTemp13;
			int iTemp14 = iSlow14 + iRec29[1];
			iRec28[0] = ((iTemp3) ? 0 : (iSlow15 + iRec28[1] + (iTemp14 >> 24)) & 1073741823);
			iRec29[0] = ((iTemp3) ? 0 : iTemp14 & 16777215);
			int iTemp15 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec28[0] >> 6)), 65535));
			float fTemp16 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst19 + 0.002f * (0.9092974f * ftbl0Fr_darkSIG0[iTemp15] + (1.0f - 0.41614684f * ftbl1Fr_darkSIG1[iTemp15]))));
			int iTemp17 = int(std::min<float>(65537.0f, fTemp16));
			float fTemp18 = std::floor(fTemp16);
			float fTemp19 = fVec6[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp17))) & 16383] * (fTemp18 + (1.0f - fTemp16)) + (fTemp16 - fTemp18) * fVec6[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp17 + 1))) & 16383] - fRec24[1];
			fRec24[0] = fRec24[1] + fSlow8 * fTemp19;
			float fRec25 = fRec24[1] + fSlow7 * fTemp19;
			float fTemp20 = fSlow16 * fRec25;
			float fTemp21 = fTemp11 - 0.6f * fRec32[1];
			fVec7[IOTA0 & 1023] = fTemp21;
			fRec32[0] = fConst26 * fVec7[(IOTA0 - iConst25) & 1023] + fConst24 * fVec7[(IOTA0 - iConst22) & 1023];
			float fRec33 = 0.6f * fTemp21;
			float fTemp22 = fRec32[1] + fRec33 + fRec4[1];
			fVec8[IOTA0 & 32767] = fTemp22;
			int iTemp23 = iSlow20 + iRec35[1];
			iRec34[0] = ((iTemp3) ? 0 : (iSlow21 + iRec34[1] + (iTemp23 >> 24)) & 1073741823);
			iRec35[0] = ((iTemp3) ? 0 : iTemp23 & 16777215);
			int iTemp24 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec34[0] >> 6)), 65535));
			float fTemp25 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst28 + 0.002f * (1.0f - (0.6536436f * ftbl1Fr_darkSIG1[iTemp24] + 0.7568025f * ftbl0Fr_darkSIG0[iTemp24]))));
			int iTemp26 = int(std::min<float>(65537.0f, fTemp25));
			float fTemp27 = std::floor(fTemp25);
			float fTemp28 = fVec8[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp26))) & 32767] * (fTemp27 + (1.0f - fTemp25)) + (fTemp25 - fTemp27) * fVec8[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp26 + 1))) & 32767] - fRec30[1];
			fRec30[0] = fRec30[1] + fSlow8 * fTemp28;
			float fRec31 = fRec30[1] + fSlow7 * fTemp28;
			float fTemp29 = fSlow22 * fRec31;
			float fTemp30 = fTemp11 - 0.6f * fRec38[1];
			fVec9[IOTA0 & 2047] = fTemp30;
			fRec38[0] = fConst35 * fVec9[(IOTA0 - iConst34) & 2047] + fConst33 * fVec9[(IOTA0 - iConst31) & 2047];
			float fRec39 = 0.6f * fTemp30;
			float fTemp31 = fRec38[1] + fRec39 + fRec8[1];
			fVec10[IOTA0 & 65535] = fTemp31;
			int iTemp32 = iSlow26 + iRec41[1];
			iRec40[0] = ((iTemp3) ? 0 : (iSlow27 + iRec40[1] + (iTemp32 >> 24)) & 1073741823);
			iRec41[0] = ((iTemp3) ? 0 : iTemp32 & 16777215);
			int iTemp33 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec40[0] >> 6)), 65535));
			float fTemp34 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst37 + 0.002f * (0.98935825f * ftbl0Fr_darkSIG0[iTemp33] + (1.0f - 0.14550003f * ftbl1Fr_darkSIG1[iTemp33]))));
			int iTemp35 = int(std::min<float>(65537.0f, fTemp34));
			float fTemp36 = std::floor(fTemp34);
			float fTemp37 = fVec10[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp35))) & 65535] * (fTemp36 + (1.0f - fTemp34)) + (fTemp34 - fTemp36) * fVec10[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp35 + 1))) & 65535] - fRec36[1];
			fRec36[0] = fRec36[1] + fSlow8 * fTemp37;
			float fRec37 = fRec36[1] + fSlow7 * fTemp37;
			float fTemp38 = fSlow28 * fRec37;
			float fTemp39 = fTemp11 - 0.6f * fRec44[1];
			fVec11[IOTA0 & 255] = fTemp39;
			fRec44[0] = fConst44 * fVec11[(IOTA0 - iConst43) & 255] + fConst42 * fVec11[(IOTA0 - iConst40) & 255];
			float fRec45 = 0.6f * fTemp39;
			float fTemp40 = fRec44[1] + fRec45 + fRec0[1];
			fVec12[IOTA0 & 16383] = fTemp40;
			int iTemp41 = iSlow32 + iRec47[1];
			iRec46[0] = ((iTemp3) ? 0 : (iSlow33 + iRec46[1] + (iTemp41 >> 24)) & 1073741823);
			iRec47[0] = ((iTemp3) ? 0 : iTemp41 & 16777215);
			float fTemp42 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst46 + 0.002f * (ftbl1Fr_darkSIG1[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec46[0] >> 6)), 65535))] + 1.0f)));
			int iTemp43 = int(std::min<float>(65537.0f, fTemp42));
			float fTemp44 = std::floor(fTemp42);
			float fTemp45 = fVec12[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp43))) & 16383] * (fTemp44 + (1.0f - fTemp42)) + (fTemp42 - fTemp44) * fVec12[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp43 + 1))) & 16383] - fRec42[1];
			fRec42[0] = fRec42[1] + fSlow8 * fTemp45;
			float fRec43 = fRec42[1] + fSlow7 * fTemp45;
			float fTemp46 = fSlow34 * fRec43;
			float fTemp47 = fTemp46 + fTemp38;
			float fTemp48 = fTemp11 - 0.6f * fRec50[1];
			fVec13[IOTA0 & 4095] = fTemp48;
			fRec50[0] = fConst53 * fVec13[(IOTA0 - iConst52) & 4095] + fConst51 * fVec13[(IOTA0 - iConst49) & 4095];
			float fRec51 = 0.6f * fTemp48;
			float fTemp49 = fRec50[1] + fRec51 + fRec12[1];
			fVec14[IOTA0 & 65535] = fTemp49;
			int iTemp50 = iSlow38 + iRec53[1];
			iRec52[0] = ((iTemp3) ? 0 : (iSlow39 + iRec52[1] + (iTemp50 >> 24)) & 1073741823);
			iRec53[0] = ((iTemp3) ? 0 : iTemp50 & 16777215);
			int iTemp51 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec52[0] >> 6)), 65535));
			float fTemp52 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst55 + 0.002f * (0.84385395f * ftbl1Fr_darkSIG1[iTemp51] + (1.0f - 0.53657293f * ftbl0Fr_darkSIG0[iTemp51]))));
			int iTemp53 = int(std::min<float>(65537.0f, fTemp52));
			float fTemp54 = std::floor(fTemp52);
			float fTemp55 = fVec14[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp53))) & 65535] * (fTemp54 + (1.0f - fTemp52)) + (fTemp52 - fTemp54) * fVec14[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp53 + 1))) & 65535] - fRec48[1];
			fRec48[0] = fRec48[1] + fSlow8 * fTemp55;
			float fRec49 = fRec48[1] + fSlow7 * fTemp55;
			float fTemp56 = fSlow40 * fRec49;
			float fTemp57 = fTemp56 + fTemp47 + fTemp29;
			float fTemp58 = fTemp11 - 0.6f * fRec56[1];
			fVec15[IOTA0 & 2047] = fTemp58;
			fRec56[0] = fConst62 * fVec15[(IOTA0 - iConst61) & 2047] + fConst60 * fVec15[(IOTA0 - iConst58) & 2047];
			float fRec57 = 0.6f * fTemp58;
			float fTemp59 = fRec56[1] + fRec57 + fRec10[1];
			fVec16[IOTA0 & 65535] = fTemp59;
			int iTemp60 = iSlow44 + iRec59[1];
			iRec58[0] = ((iTemp3) ? 0 : (iSlow45 + iRec58[1] + (iTemp60 >> 24)) & 1073741823);
			iRec59[0] = ((iTemp3) ? 0 : iTemp60 & 16777215);
			int iTemp61 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec58[0] >> 6)), 65535));
			float fTemp62 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst64 + 0.002f * (1.0f - (0.8390715f * ftbl1Fr_darkSIG1[iTemp61] + 0.5440211f * ftbl0Fr_darkSIG0[iTemp61]))));
			int iTemp63 = int(std::min<float>(65537.0f, fTemp62));
			float fTemp64 = std::floor(fTemp62);
			float fTemp65 = fVec16[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp63))) & 65535] * (fTemp64 + (1.0f - fTemp62)) + (fTemp62 - fTemp64) * fVec16[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp63 + 1))) & 65535] - fRec54[1];
			fRec54[0] = fRec54[1] + fSlow8 * fTemp65;
			float fRec55 = fRec54[1] + fSlow7 * fTemp65;
			float fTemp66 = fSlow46 * fRec55;
			float fTemp67 = fTemp11 - 0.6f * fRec62[1];
			fVec17[IOTA0 & 2047] = fTemp67;
			fRec62[0] = fConst71 * fVec17[(IOTA0 - iConst70) & 2047] + fConst69 * fVec17[(IOTA0 - iConst67) & 2047];
			float fRec63 = 0.6f * fTemp67;
			float fTemp68 = fRec62[1] + fRec63 + fRec6[1];
			fVec18[IOTA0 & 32767] = fTemp68;
			int iTemp69 = iSlow50 + iRec65[1];
			iRec64[0] = ((iTemp3) ? 0 : (iSlow51 + iRec64[1] + (iTemp69 >> 24)) & 1073741823);
			iRec65[0] = ((iTemp3) ? 0 : iTemp69 & 16777215);
			int iTemp70 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec64[0] >> 6)), 65535));
			float fTemp71 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst73 + 0.002f * (0.96017027f * ftbl1Fr_darkSIG1[iTemp70] + (1.0f - 0.2794155f * ftbl0Fr_darkSIG0[iTemp70]))));
			int iTemp72 = int(std::min<float>(65537.0f, fTemp71));
			float fTemp73 = std::floor(fTemp71);
			float fTemp74 = fVec18[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp72))) & 32767] * (fTemp73 + (1.0f - fTemp71)) + (fTemp71 - fTemp73) * fVec18[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp72 + 1))) & 32767] - fRec60[1];
			fRec60[0] = fRec60[1] + fSlow8 * fTemp74;
			float fRec61 = fRec60[1] + fSlow7 * fTemp74;
			float fTemp75 = fSlow52 * fRec61;
			float fTemp76 = fTemp11 - 0.6f * fRec68[1];
			fVec19[IOTA0 & 4095] = fTemp76;
			fRec68[0] = fConst80 * fVec19[(IOTA0 - iConst79) & 4095] + fConst78 * fVec19[(IOTA0 - iConst76) & 4095];
			float fRec69 = 0.6f * fTemp76;
			float fTemp77 = fRec68[1] + fRec69 + fRec14[1];
			fVec20[IOTA0 & 65535] = fTemp77;
			int iTemp78 = iSlow56 + iRec71[1];
			iRec70[0] = ((iTemp3) ? 0 : (iSlow57 + iRec70[1] + (iTemp78 >> 24)) & 1073741823);
			iRec71[0] = ((iTemp3) ? 0 : iTemp78 & 16777215);
			int iTemp79 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec70[0] >> 6)), 65535));
			float fTemp80 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst82 + 0.002f * (0.13673721f * ftbl1Fr_darkSIG1[iTemp79] + 0.9906074f * ftbl0Fr_darkSIG0[iTemp79] + 1.0f)));
			int iTemp81 = int(std::min<float>(65537.0f, fTemp80));
			float fTemp82 = std::floor(fTemp80);
			float fTemp83 = fVec20[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp81))) & 65535] * (fTemp82 + (1.0f - fTemp80)) + (fTemp80 - fTemp82) * fVec20[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp81 + 1))) & 65535] - fRec66[1];
			fRec66[0] = fRec66[1] + fSlow8 * fTemp83;
			float fRec67 = fRec66[1] + fSlow7 * fTemp83;
			float fTemp84 = fSlow58 * fRec67;
			float fTemp85 = fTemp84 + fTemp75 + fTemp66 + fTemp57 + fTemp20;
			float fTemp86 = fTemp0 - 0.6f * fRec74[1];
			fVec21[IOTA0 & 2047] = fTemp86;
			fRec74[0] = fConst89 * fVec21[(IOTA0 - iConst88) & 2047] + fConst87 * fVec21[(IOTA0 - iConst85) & 2047];
			float fRec75 = 0.6f * fTemp86;
			float fTemp87 = fRec74[1] + fRec75 + fRec9[1];
			fVec22[IOTA0 & 65535] = fTemp87;
			int iTemp88 = iSlow62 + iRec77[1];
			iRec76[0] = ((iTemp3) ? 0 : (iSlow63 + iRec76[1] + (iTemp88 >> 24)) & 1073741823);
			iRec77[0] = ((iTemp3) ? 0 : iTemp88 & 16777215);
			int iTemp89 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec76[0] >> 6)), 65535));
			float fTemp90 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst91 + 0.002f * (0.4121185f * ftbl0Fr_darkSIG0[iTemp89] + (1.0f - 0.91113025f * ftbl1Fr_darkSIG1[iTemp89]))));
			int iTemp91 = int(std::min<float>(65537.0f, fTemp90));
			float fTemp92 = std::floor(fTemp90);
			float fTemp93 = fVec22[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp91))) & 65535] * (fTemp92 + (1.0f - fTemp90)) + (fTemp90 - fTemp92) * fVec22[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp91 + 1))) & 65535] - fRec72[1];
			fRec72[0] = fRec72[1] + fSlow8 * fTemp93;
			float fRec73 = fRec72[1] + fSlow7 * fTemp93;
			float fTemp94 = fSlow64 * fRec73;
			float fTemp95 = fTemp0 - 0.6f * fRec80[1];
			fVec23[IOTA0 & 2047] = fTemp95;
			fRec80[0] = fConst98 * fVec23[(IOTA0 - iConst97) & 2047] + fConst96 * fVec23[(IOTA0 - iConst94) & 2047];
			float fRec81 = 0.6f * fTemp95;
			float fTemp96 = fRec80[1] + fRec81 + fRec5[1];
			fVec24[IOTA0 & 32767] = fTemp96;
			int iTemp97 = iSlow68 + iRec83[1];
			iRec82[0] = ((iTemp3) ? 0 : (iSlow69 + iRec82[1] + (iTemp97 >> 24)) & 1073741823);
			iRec83[0] = ((iTemp3) ? 0 : iTemp97 & 16777215);
			int iTemp98 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec82[0] >> 6)), 65535));
			float fTemp99 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst100 + 0.002f * (0.2836622f * ftbl1Fr_darkSIG1[iTemp98] + (1.0f - 0.9589243f * ftbl0Fr_darkSIG0[iTemp98]))));
			int iTemp100 = int(std::min<float>(65537.0f, fTemp99));
			float fTemp101 = std::floor(fTemp99);
			float fTemp102 = fVec24[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp100))) & 32767] * (fTemp101 + (1.0f - fTemp99)) + (fTemp99 - fTemp101) * fVec24[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp100 + 1))) & 32767] - fRec78[1];
			fRec78[0] = fRec78[1] + fSlow8 * fTemp102;
			float fRec79 = fRec78[1] + fSlow7 * fTemp102;
			float fTemp103 = fSlow70 * fRec79;
			float fTemp104 = fTemp0 - 0.6f * fRec86[1];
			fVec25[IOTA0 & 4095] = fTemp104;
			fRec86[0] = fConst107 * fVec25[(IOTA0 - iConst106) & 4095] + fConst105 * fVec25[(IOTA0 - iConst103) & 4095];
			float fRec87 = 0.6f * fTemp104;
			float fTemp105 = fRec86[1] + fRec87 + fRec13[1];
			fVec26[IOTA0 & 65535] = fTemp105;
			int iTemp106 = iSlow74 + iRec89[1];
			iRec88[0] = ((iTemp3) ? 0 : (iSlow75 + iRec88[1] + (iTemp106 >> 24)) & 1073741823);
			iRec89[0] = ((iTemp3) ? 0 : iTemp106 & 16777215);
			int iTemp107 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec88[0] >> 6)), 65535));
			float fTemp108 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst109 + 0.002f * (0.9074468f * ftbl1Fr_darkSIG1[iTemp107] + 0.42016703f * ftbl0Fr_darkSIG0[iTemp107] + 1.0f)));
			int iTemp109 = int(std::min<float>(65537.0f, fTemp108));
			float fTemp110 = std::floor(fTemp108);
			float fTemp111 = fVec26[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp109))) & 65535] * (fTemp110 + (1.0f - fTemp108)) + (fTemp108 - fTemp110) * fVec26[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp109 + 1))) & 65535] - fRec84[1];
			fRec84[0] = fRec84[1] + fSlow8 * fTemp111;
			float fRec85 = fRec84[1] + fSlow7 * fTemp111;
			float fTemp112 = fSlow76 * fRec85;
			float fTemp113 = fTemp0 - 0.6f * fRec92[1];
			fVec27[IOTA0 & 1023] = fTemp113;
			fRec92[0] = fConst116 * fVec27[(IOTA0 - iConst115) & 1023] + fConst114 * fVec27[(IOTA0 - iConst112) & 1023];
			float fRec93 = 0.6f * fTemp113;
			float fTemp114 = fRec92[1] + fRec93 + fRec3[1];
			fVec28[IOTA0 & 16383] = fTemp114;
			int iTemp115 = iSlow80 + iRec95[1];
			iRec94[0] = ((iTemp3) ? 0 : (iSlow81 + iRec94[1] + (iTemp115 >> 24)) & 1073741823);
			iRec95[0] = ((iTemp3) ? 0 : iTemp115 & 16777215);
			int iTemp116 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec94[0] >> 6)), 65535));
			float fTemp117 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst118 + 0.002f * (0.14112f * ftbl0Fr_darkSIG0[iTemp116] + (1.0f - 0.9899925f * ftbl1Fr_darkSIG1[iTemp116]))));
			int iTemp118 = int(std::min<float>(65537.0f, fTemp117));
			float fTemp119 = std::floor(fTemp117);
			float fTemp120 = fVec28[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp118))) & 16383] * (fTemp119 + (1.0f - fTemp117)) + (fTemp117 - fTemp119) * fVec28[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp118 + 1))) & 16383] - fRec90[1];
			fRec90[0] = fRec90[1] + fSlow8 * fTemp120;
			float fRec91 = fRec90[1] + fSlow7 * fTemp120;
			float fTemp121 = fSlow82 * fRec91;
			float fTemp122 = fTemp0 - 0.6f * fRec98[1];
			fVec29[IOTA0 & 4095] = fTemp122;
			fRec98[0] = fConst125 * fVec29[(IOTA0 - iConst124) & 4095] + fConst123 * fVec29[(IOTA0 - iConst121) & 4095];
			float fRec99 = 0.6f * fTemp122;
			float fTemp123 = fRec98[1] + fRec99 + fRec11[1];
			fVec30[IOTA0 & 65535] = fTemp123;
			int iTemp124 = iSlow86 + iRec101[1];
			iRec100[0] = ((iTemp3) ? 0 : (iSlow87 + iRec100[1] + (iTemp124 >> 24)) & 1073741823);
			iRec101[0] = ((iTemp3) ? 0 : iTemp124 & 16777215);
			int iTemp125 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec100[0] >> 6)), 65535));
			float fTemp126 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst127 + 0.002f * (0.004425698f * ftbl1Fr_darkSIG1[iTemp125] + (1.0f - 0.9999902f * ftbl0Fr_darkSIG0[iTemp125]))));
			int iTemp127 = int(std::min<float>(65537.0f, fTemp126));
			float fTemp128 = std::floor(fTemp126);
			float fTemp129 = fVec30[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp127))) & 65535] * (fTemp128 + (1.0f - fTemp126)) + (fTemp126 - fTemp128) * fVec30[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp127 + 1))) & 65535] - fRec96[1];
			fRec96[0] = fRec96[1] + fSlow8 * fTemp129;
			float fRec97 = fRec96[1] + fSlow7 * fTemp129;
			float fTemp130 = fSlow88 * fRec97;
			float fTemp131 = fTemp0 - 0.6f * fRec104[1];
			fVec31[IOTA0 & 2047] = fTemp131;
			fRec104[0] = fConst134 * fVec31[(IOTA0 - iConst133) & 2047] + fConst132 * fVec31[(IOTA0 - iConst130) & 2047];
			float fRec105 = 0.6f * fTemp131;
			float fTemp132 = fRec104[1] + fRec105 + fRec7[1];
			fVec32[IOTA0 & 32767] = fTemp132;
			int iTemp133 = iSlow92 + iRec107[1];
			iRec106[0] = ((iTemp3) ? 0 : (iSlow93 + iRec106[1] + (iTemp133 >> 24)) & 1073741823);
			iRec107[0] = ((iTemp3) ? 0 : iTemp133 & 16777215);
			int iTemp134 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec106[0] >> 6)), 65535));
			float fTemp135 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst136 + 0.002f * (0.75390226f * ftbl1Fr_darkSIG1[iTemp134] + 0.6569866f * ftbl0Fr_darkSIG0[iTemp134] + 1.0f)));
			int iTemp136 = int(std::min<float>(65537.0f, fTemp135));
			float fTemp137 = std::floor(fTemp135);
			float fTemp138 = fVec32[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp136))) & 32767] * (fTemp137 + (1.0f - fTemp135)) + (fTemp135 - fTemp137) * fVec32[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp136 + 1))) & 32767] - fRec102[1];
			fRec102[0] = fRec102[1] + fSlow8 * fTemp138;
			float fRec103 = fRec102[1] + fSlow7 * fTemp138;
			float fTemp139 = fSlow94 * fRec103;
			float fTemp140 = fTemp0 - 0.6f * fRec110[1];
			fVec33[IOTA0 & 4095] = fTemp140;
			fRec110[0] = fConst143 * fVec33[(IOTA0 - iConst142) & 4095] + fConst141 * fVec33[(IOTA0 - iConst139) & 4095];
			float fRec111 = 0.6f * fTemp140;
			float fTemp141 = fRec110[1] + fRec111 + fRec15[1];
			fVec34[IOTA0 & 65535] = fTemp141;
			int iTemp142 = iSlow98 + iRec113[1];
			iRec112[0] = ((iTemp3) ? 0 : (iSlow99 + iRec112[1] + (iTemp142 >> 24)) & 1073741823);
			iRec113[0] = ((iTemp3) ? 0 : iTemp142 & 16777215);
			int iTemp143 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec112[0] >> 6)), 65535));
			float fTemp144 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst145 + 0.002f * (0.65028787f * ftbl0Fr_darkSIG0[iTemp143] + (1.0f - 0.7596879f * ftbl1Fr_darkSIG1[iTemp143]))));
			int iTemp145 = int(std::min<float>(65537.0f, fTemp144));
			float fTemp146 = std::floor(fTemp144);
			float fTemp147 = fVec34[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp145))) & 65535] * (fTemp146 + (1.0f - fTemp144)) + (fTemp144 - fTemp146) * fVec34[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp145 + 1))) & 65535] - fRec108[1];
			fRec108[0] = fRec108[1] + fSlow8 * fTemp147;
			float fRec109 = fRec108[1] + fSlow7 * fTemp147;
			float fTemp148 = fSlow100 * fRec109;
			fRec0[0] = 0.25f * (fTemp148 + fTemp139 + fTemp130 + fTemp121 + fTemp112 + fTemp103 + fTemp94 + fTemp85 + fTemp10);
			fRec1[0] = 0.25f * (fTemp85 - (fTemp148 + fTemp139 + fTemp130 + fTemp112 + fTemp10 + fTemp94 + fTemp103 + fTemp121));
			float fTemp149 = fTemp84 + fTemp20 + fTemp66 + fTemp75;
			fRec2[0] = 0.25f * (fTemp112 + fTemp103 + fTemp94 + fTemp57 + fTemp10 - (fTemp148 + fTemp139 + fTemp130 + fTemp149 + fTemp121));
			fRec3[0] = 0.25f * (fTemp148 + fTemp139 + fTemp130 + fTemp57 + fTemp121 - (fTemp112 + fTemp103 + fTemp94 + fTemp149 + fTemp10));
			float fTemp150 = fTemp29 + fTemp56;
			float fTemp151 = fTemp84 + fTemp150 + fTemp75;
			float fTemp152 = fTemp66 + fTemp47 + fTemp20;
			fRec4[0] = 0.25f * (fTemp130 + fTemp121 + fTemp94 + fTemp10 + fTemp152 - (fTemp148 + fTemp139 + fTemp112 + fTemp103 + fTemp151));
			fRec5[0] = 0.25f * (fTemp148 + fTemp139 + fTemp112 + fTemp103 + fTemp152 - (fTemp130 + fTemp121 + fTemp94 + fTemp10 + fTemp151));
			float fTemp153 = fTemp66 + fTemp150 + fTemp20;
			float fTemp154 = fTemp84 + fTemp47 + fTemp75;
			fRec6[0] = 0.25f * (fTemp148 + fTemp139 + fTemp94 + fTemp10 + fTemp154 - (fTemp130 + fTemp121 + fTemp112 + fTemp103 + fTemp153));
			fRec7[0] = 0.25f * (fTemp130 + fTemp121 + fTemp112 + fTemp103 + fTemp154 - (fTemp148 + fTemp139 + fTemp94 + fTemp10 + fTemp153));
			float fTemp155 = fTemp38 + fTemp56;
			float fTemp156 = fTemp84 + fTemp66 + fTemp155;
			float fTemp157 = fTemp46 + fTemp29;
			float fTemp158 = fTemp75 + fTemp20 + fTemp157;
			fRec8[0] = 0.25f * (fTemp139 + fTemp121 + fTemp103 + fTemp10 + fTemp158 - (fTemp148 + fTemp130 + fTemp112 + fTemp94 + fTemp156));
			fRec9[0] = 0.25f * (fTemp148 + fTemp130 + fTemp112 + fTemp94 + fTemp158 - (fTemp139 + fTemp121 + fTemp103 + fTemp10 + fTemp156));
			float fTemp159 = fTemp75 + fTemp20 + fTemp155;
			float fTemp160 = fTemp84 + fTemp66 + fTemp157;
			fRec10[0] = 0.25f * (fTemp148 + fTemp130 + fTemp103 + fTemp10 + fTemp160 - (fTemp139 + fTemp121 + fTemp112 + fTemp94 + fTemp159));
			fRec11[0] = 0.25f * (fTemp139 + fTemp121 + fTemp112 + fTemp94 + fTemp160 - (fTemp148 + fTemp130 + fTemp103 + fTemp10 + fTemp159));
			float fTemp161 = fTemp38 + fTemp29;
			float fTemp162 = fTemp75 + fTemp66 + fTemp161;
			float fTemp163 = fTemp46 + fTemp56;
			float fTemp164 = fTemp84 + fTemp20 + fTemp163;
			fRec12[0] = 0.25f * (fTemp148 + fTemp121 + fTemp112 + fTemp10 + fTemp164 - (fTemp139 + fTemp130 + fTemp103 + fTemp94 + fTemp162));
			fRec13[0] = 0.25f * (fTemp139 + fTemp130 + fTemp103 + fTemp94 + fTemp164 - (fTemp148 + fTemp121 + fTemp112 + fTemp10 + fTemp162));
			float fTemp165 = fTemp84 + fTemp20 + fTemp161;
			float fTemp166 = fTemp75 + fTemp66 + fTemp163;
			fRec14[0] = 0.25f * (fTemp139 + fTemp130 + fTemp112 + fTemp10 + fTemp166 - (fTemp148 + fTemp121 + fTemp103 + fTemp94 + fTemp165));
			fRec15[0] = 0.25f * (fTemp148 + fTemp121 + fTemp103 + fTemp94 + fTemp166 - (fTemp139 + fTemp130 + fTemp112 + fTemp10 + fTemp165));
			output0[i0] = FAUSTFLOAT(fTemp11 + fSlow101 * (fRec0[0] + fRec2[0] + fRec4[0] + fRec6[0] + fRec8[0] + fRec10[0] + fRec12[0] + fRec14[0]));
			output1[i0] = FAUSTFLOAT(fTemp0 + fSlow101 * (fRec1[0] + fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0] + fRec11[0] + fRec13[0] + fRec15[0]));
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			fRec18[1] = fRec18[0];
			iRec21[1] = iRec21[0];
			iRec22[1] = iRec22[0];
			fRec16[1] = fRec16[0];
			fRec26[1] = fRec26[0];
			iRec28[1] = iRec28[0];
			iRec29[1] = iRec29[0];
			fRec24[1] = fRec24[0];
			fRec32[1] = fRec32[0];
			iRec34[1] = iRec34[0];
			iRec35[1] = iRec35[0];
			fRec30[1] = fRec30[0];
			fRec38[1] = fRec38[0];
			iRec40[1] = iRec40[0];
			iRec41[1] = iRec41[0];
			fRec36[1] = fRec36[0];
			fRec44[1] = fRec44[0];
			iRec46[1] = iRec46[0];
			iRec47[1] = iRec47[0];
			fRec42[1] = fRec42[0];
			fRec50[1] = fRec50[0];
			iRec52[1] = iRec52[0];
			iRec53[1] = iRec53[0];
			fRec48[1] = fRec48[0];
			fRec56[1] = fRec56[0];
			iRec58[1] = iRec58[0];
			iRec59[1] = iRec59[0];
			fRec54[1] = fRec54[0];
			fRec62[1] = fRec62[0];
			iRec64[1] = iRec64[0];
			iRec65[1] = iRec65[0];
			fRec60[1] = fRec60[0];
			fRec68[1] = fRec68[0];
			iRec70[1] = iRec70[0];
			iRec71[1] = iRec71[0];
			fRec66[1] = fRec66[0];
			fRec74[1] = fRec74[0];
			iRec76[1] = iRec76[0];
			iRec77[1] = iRec77[0];
			fRec72[1] = fRec72[0];
			fRec80[1] = fRec80[0];
			iRec82[1] = iRec82[0];
			iRec83[1] = iRec83[0];
			fRec78[1] = fRec78[0];
			fRec86[1] = fRec86[0];
			iRec88[1] = iRec88[0];
			iRec89[1] = iRec89[0];
			fRec84[1] = fRec84[0];
			fRec92[1] = fRec92[0];
			iRec94[1] = iRec94[0];
			iRec95[1] = iRec95[0];
			fRec90[1] = fRec90[0];
			fRec98[1] = fRec98[0];
			iRec100[1] = iRec100[0];
			iRec101[1] = iRec101[0];
			fRec96[1] = fRec96[0];
			fRec104[1] = fRec104[0];
			iRec106[1] = iRec106[0];
			iRec107[1] = iRec107[0];
			fRec102[1] = fRec102[0];
			fRec110[1] = fRec110[0];
			iRec112[1] = iRec112[0];
			iRec113[1] = iRec113[0];
			fRec108[1] = fRec108[0];
			fRec0[1] = fRec0[0];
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
		}
	}
};
dsp* makeFr_dark()    { return new Fr_dark(); }

class Fr_octdown : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fRec22[2];
	float fConst2;
	int IOTA0;
	float fVec0[131072];
	FAUSTFLOAT fHslider0;
	float fConst4;
	float fConst5;
	float fRec20[2];
	float fVec1[512];
	int iConst8;
	float fConst10;
	int iConst11;
	float fConst12;
	float fRec18[2];
	float fVec2[16384];
	int iConst15;
	float fConst17;
	int iConst18;
	float fConst19;
	float fConst21;
	float fConst22;
	float fRec16[2];
	FAUSTFLOAT fHslider1;
	float fVec3[1024];
	int iConst25;
	float fConst27;
	int iConst28;
	float fConst29;
	float fRec25[2];
	float fVec4[16384];
	int iConst32;
	float fConst34;
	int iConst35;
	float fConst36;
	float fRec23[2];
	float fVec5[1024];
	int iConst39;
	float fConst41;
	int iConst42;
	float fConst43;
	float fRec29[2];
	float fVec6[16384];
	int iConst46;
	float fConst48;
	int iConst49;
	float fConst50;
	float fRec27[2];
	float fVec7[2048];
	int iConst53;
	float fConst55;
	int iConst56;
	float fConst57;
	float fRec33[2];
	float fVec8[32768];
	int iConst60;
	float fConst62;
	int iConst63;
	float fConst64;
	float fRec31[2];
	float fVec9[256];
	int iConst67;
	float fConst69;
	int iConst70;
	float fConst71;
	float fRec37[2];
	float fVec10[8192];
	int iConst74;
	float fConst76;
	int iConst77;
	float fConst78;
	float fRec35[2];
	float fVec11[4096];
	int iConst81;
	float fConst83;
	int iConst84;
	float fConst85;
	float fRec41[2];
	float fVec12[65536];
	int iConst88;
	float fConst90;
	int iConst91;
	float fConst92;
	float fRec39[2];
	float fVec13[4096];
	int iConst95;
	float fConst97;
	int iConst98;
	float fConst99;
	float fRec45[2];
	float fVec14[65536];
	int iConst102;
	float fConst104;
	int iConst105;
	float fConst106;
	float fRec43[2];
	float fVec15[2048];
	int iConst109;
	float fConst111;
	int iConst112;
	float fConst113;
	float fRec49[2];
	float fVec16[32768];
	int iConst116;
	float fConst118;
	int iConst119;
	float fConst120;
	float fRec47[2];
	float fVec17[4096];
	int iConst123;
	float fConst125;
	int iConst126;
	float fConst127;
	float fRec53[2];
	float fVec18[65536];
	int iConst130;
	float fConst132;
	int iConst133;
	float fConst134;
	float fRec51[2];
	float fVec19[4096];
	int iConst137;
	float fConst139;
	int iConst140;
	float fConst141;
	float fRec57[2];
	float fVec20[32768];
	int iConst144;
	float fConst146;
	int iConst147;
	float fConst148;
	float fRec55[2];
	float fVec21[2048];
	int iConst151;
	float fConst153;
	int iConst154;
	float fConst155;
	float fRec61[2];
	float fVec22[16384];
	int iConst158;
	float fConst160;
	int iConst161;
	float fConst162;
	float fRec59[2];
	float fVec23[4096];
	int iConst165;
	float fConst167;
	int iConst168;
	float fConst169;
	float fRec65[2];
	float fVec24[65536];
	int iConst172;
	float fConst174;
	int iConst175;
	float fConst176;
	float fRec63[2];
	float fVec25[1024];
	int iConst179;
	float fConst181;
	int iConst182;
	float fConst183;
	float fRec69[2];
	float fVec26[16384];
	int iConst186;
	float fConst188;
	int iConst189;
	float fConst190;
	float fRec67[2];
	float fVec27[4096];
	int iConst193;
	float fConst195;
	int iConst196;
	float fConst197;
	float fRec73[2];
	float fVec28[65536];
	int iConst200;
	float fConst202;
	int iConst203;
	float fConst204;
	float fRec71[2];
	float fVec29[2048];
	int iConst207;
	float fConst209;
	int iConst210;
	float fConst211;
	float fRec77[2];
	float fVec30[32768];
	int iConst214;
	float fConst216;
	int iConst217;
	float fConst218;
	float fRec75[2];
	float fVec31[4096];
	int iConst221;
	float fConst223;
	int iConst224;
	float fConst225;
	float fRec81[2];
	float fVec32[65536];
	int iConst228;
	float fConst230;
	int iConst231;
	float fConst232;
	float fRec79[2];
	float fRec0[2];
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
	FAUSTFLOAT fHslider2;
 public:
	Fr_octdown() {}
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
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(12566.371f / fConst0, 1.5676547f)));
		fConst4 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = 2.0f * fConst4;
		float fConst6 = std::max<float>(0.0f, 0.001875f * fConst0 + -1.0f);
		int iConst7 = int(std::min<float>(4097.0f, fConst6));
		iConst8 = std::min<int>(4097, std::max<int>(0, iConst7 + 1));
		float fConst9 = std::floor(fConst6);
		fConst10 = fConst6 - fConst9;
		iConst11 = std::min<int>(4097, std::max<int>(0, iConst7));
		fConst12 = fConst9 + (1.0f - fConst6);
		float fConst13 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.045522626f * fConst0));
		int iConst14 = int(std::min<float>(65537.0f, fConst13));
		iConst15 = std::min<int>(65537, std::max<int>(0, iConst14 + 1));
		float fConst16 = std::floor(fConst13);
		fConst17 = fConst13 - fConst16;
		iConst18 = std::min<int>(65537, std::max<int>(0, iConst14));
		fConst19 = fConst16 + (1.0f - fConst13);
		float fConst20 = std::tan(std::max<float>(0.0f, std::min<float>(9424.778f / fConst0, 1.5676547f)));
		fConst21 = fConst20 * std::min<float>(3.4028235e+38f, 1.0f / (fConst20 + 1.0f));
		fConst22 = 2.0f * fConst21;
		float fConst23 = std::max<float>(0.0f, 0.0029791666f * fConst0 + -1.0f);
		int iConst24 = int(std::min<float>(4097.0f, fConst23));
		iConst25 = std::min<int>(4097, std::max<int>(0, iConst24 + 1));
		float fConst26 = std::floor(fConst23);
		fConst27 = fConst23 - fConst26;
		iConst28 = std::min<int>(4097, std::max<int>(0, iConst24));
		fConst29 = fConst26 + (1.0f - fConst23);
		float fConst30 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.05266221f * fConst0));
		int iConst31 = int(std::min<float>(65537.0f, fConst30));
		iConst32 = std::min<int>(65537, std::max<int>(0, iConst31 + 1));
		float fConst33 = std::floor(fConst30);
		fConst34 = fConst30 - fConst33;
		iConst35 = std::min<int>(65537, std::max<int>(0, iConst31));
		fConst36 = fConst33 + (1.0f - fConst30);
		float fConst37 = std::max<float>(0.0f, 0.0051875f * fConst0 + -1.0f);
		int iConst38 = int(std::min<float>(4097.0f, fConst37));
		iConst39 = std::min<int>(4097, std::max<int>(0, iConst38 + 1));
		float fConst40 = std::floor(fConst37);
		fConst41 = fConst37 - fConst40;
		iConst42 = std::min<int>(4097, std::max<int>(0, iConst38));
		fConst43 = fConst40 + (1.0f - fConst37);
		float fConst44 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.0725961f * fConst0));
		int iConst45 = int(std::min<float>(65537.0f, fConst44));
		iConst46 = std::min<int>(65537, std::max<int>(0, iConst45 + 1));
		float fConst47 = std::floor(fConst44);
		fConst48 = fConst44 - fConst47;
		iConst49 = std::min<int>(65537, std::max<int>(0, iConst45));
		fConst50 = fConst47 + (1.0f - fConst44);
		float fConst51 = std::max<float>(0.0f, 0.009604166f * fConst0 + -1.0f);
		int iConst52 = int(std::min<float>(4097.0f, fConst51));
		iConst53 = std::min<int>(4097, std::max<int>(0, iConst52 + 1));
		float fConst54 = std::floor(fConst51);
		fConst55 = fConst51 - fConst54;
		iConst56 = std::min<int>(4097, std::max<int>(0, iConst52));
		fConst57 = fConst54 + (1.0f - fConst51);
		float fConst58 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.1379363f * fConst0));
		int iConst59 = int(std::min<float>(65537.0f, fConst58));
		iConst60 = std::min<int>(65537, std::max<int>(0, iConst59 + 1));
		float fConst61 = std::floor(fConst58);
		fConst62 = fConst58 - fConst61;
		iConst63 = std::min<int>(65537, std::max<int>(0, iConst59));
		fConst64 = fConst61 + (1.0f - fConst58);
		float fConst65 = std::max<float>(0.0f, 0.00077083334f * fConst0 + -1.0f);
		int iConst66 = int(std::min<float>(4097.0f, fConst65));
		iConst67 = std::min<int>(4097, std::max<int>(0, iConst66 + 1));
		float fConst68 = std::floor(fConst65);
		fConst69 = fConst65 - fConst68;
		iConst70 = std::min<int>(4097, std::max<int>(0, iConst66));
		fConst71 = fConst68 + (1.0f - fConst65);
		float fConst72 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.0382f * fConst0));
		int iConst73 = int(std::min<float>(65537.0f, fConst72));
		iConst74 = std::min<int>(65537, std::max<int>(0, iConst73 + 1));
		float fConst75 = std::floor(fConst72);
		fConst76 = fConst72 - fConst75;
		iConst77 = std::min<int>(65537, std::max<int>(0, iConst73));
		fConst78 = fConst75 + (1.0f - fConst72);
		float fConst79 = std::max<float>(0.0f, 0.014020833f * fConst0 + -1.0f);
		int iConst80 = int(std::min<float>(4097.0f, fConst79));
		iConst81 = std::min<int>(4097, std::max<int>(0, iConst80 + 1));
		float fConst82 = std::floor(fConst79);
		fConst83 = fConst79 - fConst82;
		iConst84 = std::min<int>(4097, std::max<int>(0, iConst80));
		fConst85 = fConst82 + (1.0f - fConst79);
		float fConst86 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.25449553f * fConst0));
		int iConst87 = int(std::min<float>(65537.0f, fConst86));
		iConst88 = std::min<int>(65537, std::max<int>(0, iConst87 + 1));
		float fConst89 = std::floor(fConst86);
		fConst90 = fConst86 - fConst89;
		iConst91 = std::min<int>(65537, std::max<int>(0, iConst87));
		fConst92 = fConst89 + (1.0f - fConst86);
		float fConst93 = std::max<float>(0.0f, 0.0118125f * fConst0 + -1.0f);
		int iConst94 = int(std::min<float>(4097.0f, fConst93));
		iConst95 = std::min<int>(4097, std::max<int>(0, iConst94 + 1));
		float fConst96 = std::floor(fConst93);
		fConst97 = fConst93 - fConst96;
		iConst98 = std::min<int>(4097, std::max<int>(0, iConst94));
		fConst99 = fConst96 + (1.0f - fConst93);
		float fConst100 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.1846124f * fConst0));
		int iConst101 = int(std::min<float>(65537.0f, fConst100));
		iConst102 = std::min<int>(65537, std::max<int>(0, iConst101 + 1));
		float fConst103 = std::floor(fConst100);
		fConst104 = fConst100 - fConst103;
		iConst105 = std::min<int>(65537, std::max<int>(0, iConst101));
		fConst106 = fConst103 + (1.0f - fConst100);
		float fConst107 = std::max<float>(0.0f, 0.0073958333f * fConst0 + -1.0f);
		int iConst108 = int(std::min<float>(4097.0f, fConst107));
		iConst109 = std::min<int>(4097, std::max<int>(0, iConst108 + 1));
		float fConst110 = std::floor(fConst107);
		fConst111 = fConst107 - fConst110;
		iConst112 = std::min<int>(4097, std::max<int>(0, iConst108));
		fConst113 = fConst110 + (1.0f - fConst107);
		float fConst114 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.100070566f * fConst0));
		int iConst115 = int(std::min<float>(65537.0f, fConst114));
		iConst116 = std::min<int>(65537, std::max<int>(0, iConst115 + 1));
		float fConst117 = std::floor(fConst114);
		fConst118 = fConst114 - fConst117;
		iConst119 = std::min<int>(65537, std::max<int>(0, iConst115));
		fConst120 = fConst117 + (1.0f - fConst114);
		float fConst121 = std::max<float>(0.0f, 0.016229168f * fConst0 + -1.0f);
		int iConst122 = int(std::min<float>(4097.0f, fConst121));
		iConst123 = std::min<int>(4097, std::max<int>(0, iConst122 + 1));
		float fConst124 = std::floor(fConst121);
		fConst125 = fConst121 - fConst124;
		iConst126 = std::min<int>(4097, std::max<int>(0, iConst122));
		fConst127 = fConst124 + (1.0f - fConst121);
		float fConst128 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.35081506f * fConst0));
		int iConst129 = int(std::min<float>(65537.0f, fConst128));
		iConst130 = std::min<int>(65537, std::max<int>(0, iConst129 + 1));
		float fConst131 = std::floor(fConst128);
		fConst132 = fConst128 - fConst131;
		iConst133 = std::min<int>(65537, std::max<int>(0, iConst129));
		fConst134 = fConst131 + (1.0f - fConst128);
		float fConst135 = std::max<float>(0.0f, 0.010708333f * fConst0 + -1.0f);
		int iConst136 = int(std::min<float>(4097.0f, fConst135));
		iConst137 = std::min<int>(4097, std::max<int>(0, iConst136 + 1));
		float fConst138 = std::floor(fConst135);
		fConst139 = fConst135 - fConst138;
		iConst140 = std::min<int>(4097, std::max<int>(0, iConst136));
		fConst141 = fConst138 + (1.0f - fConst135);
		float fConst142 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.15958692f * fConst0));
		int iConst143 = int(std::min<float>(65537.0f, fConst142));
		iConst144 = std::min<int>(65537, std::max<int>(0, iConst143 + 1));
		float fConst145 = std::floor(fConst142);
		fConst146 = fConst142 - fConst145;
		iConst147 = std::min<int>(65537, std::max<int>(0, iConst143));
		fConst148 = fConst145 + (1.0f - fConst142);
		float fConst149 = std::max<float>(0.0f, 0.0062916665f * fConst0 + -1.0f);
		int iConst150 = int(std::min<float>(4097.0f, fConst149));
		iConst151 = std::min<int>(4097, std::max<int>(0, iConst150 + 1));
		float fConst152 = std::floor(fConst149);
		fConst153 = fConst149 - fConst152;
		iConst154 = std::min<int>(4097, std::max<int>(0, iConst150));
		fConst155 = fConst152 + (1.0f - fConst149);
		float fConst156 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.08397765f * fConst0));
		int iConst157 = int(std::min<float>(65537.0f, fConst156));
		iConst158 = std::min<int>(65537, std::max<int>(0, iConst157 + 1));
		float fConst159 = std::floor(fConst156);
		fConst160 = fConst156 - fConst159;
		iConst161 = std::min<int>(65537, std::max<int>(0, iConst157));
		fConst162 = fConst159 + (1.0f - fConst156);
		float fConst163 = std::max<float>(0.0f, 0.015125f * fConst0 + -1.0f);
		int iConst164 = int(std::min<float>(4097.0f, fConst163));
		iConst165 = std::min<int>(4097, std::max<int>(0, iConst164 + 1));
		float fConst166 = std::floor(fConst163);
		fConst167 = fConst163 - fConst166;
		iConst168 = std::min<int>(4097, std::max<int>(0, iConst164));
		fConst169 = fConst166 + (1.0f - fConst163);
		float fConst170 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.29438952f * fConst0));
		int iConst171 = int(std::min<float>(65537.0f, fConst170));
		iConst172 = std::min<int>(65537, std::max<int>(0, iConst171 + 1));
		float fConst173 = std::floor(fConst170);
		fConst174 = fConst170 - fConst173;
		iConst175 = std::min<int>(65537, std::max<int>(0, iConst171));
		fConst176 = fConst173 + (1.0f - fConst170);
		float fConst177 = std::max<float>(0.0f, 0.0040833335f * fConst0 + -1.0f);
		int iConst178 = int(std::min<float>(4097.0f, fConst177));
		iConst179 = std::min<int>(4097, std::max<int>(0, iConst178 + 1));
		float fConst180 = std::floor(fConst177);
		fConst181 = fConst177 - fConst180;
		iConst182 = std::min<int>(4097, std::max<int>(0, iConst178));
		fConst183 = fConst180 + (1.0f - fConst177);
		float fConst184 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.06274909f * fConst0));
		int iConst185 = int(std::min<float>(65537.0f, fConst184));
		iConst186 = std::min<int>(65537, std::max<int>(0, iConst185 + 1));
		float fConst187 = std::floor(fConst184);
		fConst188 = fConst184 - fConst187;
		iConst189 = std::min<int>(65537, std::max<int>(0, iConst185));
		fConst190 = fConst187 + (1.0f - fConst184);
		float fConst191 = std::max<float>(0.0f, 0.012916666f * fConst0 + -1.0f);
		int iConst192 = int(std::min<float>(4097.0f, fConst191));
		iConst193 = std::min<int>(4097, std::max<int>(0, iConst192 + 1));
		float fConst194 = std::floor(fConst191);
		fConst195 = fConst191 - fConst194;
		iConst196 = std::min<int>(4097, std::max<int>(0, iConst192));
		fConst197 = fConst194 + (1.0f - fConst191);
		float fConst198 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.21997957f * fConst0));
		int iConst199 = int(std::min<float>(65537.0f, fConst198));
		iConst200 = std::min<int>(65537, std::max<int>(0, iConst199 + 1));
		float fConst201 = std::floor(fConst198);
		fConst202 = fConst198 - fConst201;
		iConst203 = std::min<int>(65537, std::max<int>(0, iConst199));
		fConst204 = fConst201 + (1.0f - fConst198);
		float fConst205 = std::max<float>(0.0f, 0.0085f * fConst0 + -1.0f);
		int iConst206 = int(std::min<float>(4097.0f, fConst205));
		iConst207 = std::min<int>(4097, std::max<int>(0, iConst206 + 1));
		float fConst208 = std::floor(fConst205);
		fConst209 = fConst205 - fConst208;
		iConst210 = std::min<int>(4097, std::max<int>(0, iConst206));
		fConst211 = fConst208 + (1.0f - fConst205);
		float fConst212 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.1157687f * fConst0));
		int iConst213 = int(std::min<float>(65537.0f, fConst212));
		iConst214 = std::min<int>(65537, std::max<int>(0, iConst213 + 1));
		float fConst215 = std::floor(fConst212);
		fConst216 = fConst212 - fConst215;
		iConst217 = std::min<int>(65537, std::max<int>(0, iConst213));
		fConst218 = fConst215 + (1.0f - fConst212);
		float fConst219 = std::max<float>(0.0f, 0.017333332f * fConst0 + -1.0f);
		int iConst220 = int(std::min<float>(4097.0f, fConst219));
		iConst221 = std::min<int>(4097, std::max<int>(0, iConst220 + 1));
		float fConst222 = std::floor(fConst219);
		fConst223 = fConst219 - fConst222;
		iConst224 = std::min<int>(4097, std::max<int>(0, iConst220));
		fConst225 = fConst222 + (1.0f - fConst219);
		float fConst226 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.40584004f * fConst0));
		int iConst227 = int(std::min<float>(65537.0f, fConst226));
		iConst228 = std::min<int>(65537, std::max<int>(0, iConst227 + 1));
		float fConst229 = std::floor(fConst226);
		fConst230 = fConst226 - fConst229;
		iConst231 = std::min<int>(65537, std::max<int>(0, iConst227));
		fConst232 = fConst229 + (1.0f - fConst226);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.7f);
		fHslider1 = FAUSTFLOAT(4.0f);
		fHslider2 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec22[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec20[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 512; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec18[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 16384; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec16[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 1024; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec25[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 16384; l9 = l9 + 1) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec23[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 1024; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec29[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 16384; l13 = l13 + 1) {
			fVec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec27[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2048; l15 = l15 + 1) {
			fVec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec33[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 32768; l17 = l17 + 1) {
			fVec8[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec31[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 256; l19 = l19 + 1) {
			fVec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec37[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 8192; l21 = l21 + 1) {
			fVec10[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec35[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 4096; l23 = l23 + 1) {
			fVec11[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec41[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 65536; l25 = l25 + 1) {
			fVec12[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec39[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 4096; l27 = l27 + 1) {
			fVec13[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec45[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 65536; l29 = l29 + 1) {
			fVec14[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec43[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2048; l31 = l31 + 1) {
			fVec15[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec49[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 32768; l33 = l33 + 1) {
			fVec16[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec47[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 4096; l35 = l35 + 1) {
			fVec17[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec53[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 65536; l37 = l37 + 1) {
			fVec18[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec51[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 4096; l39 = l39 + 1) {
			fVec19[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec57[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 32768; l41 = l41 + 1) {
			fVec20[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec55[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2048; l43 = l43 + 1) {
			fVec21[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec61[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 16384; l45 = l45 + 1) {
			fVec22[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec59[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 4096; l47 = l47 + 1) {
			fVec23[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec65[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 65536; l49 = l49 + 1) {
			fVec24[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec63[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 1024; l51 = l51 + 1) {
			fVec25[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec69[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 16384; l53 = l53 + 1) {
			fVec26[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec67[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 4096; l55 = l55 + 1) {
			fVec27[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec73[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 65536; l57 = l57 + 1) {
			fVec28[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec71[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2048; l59 = l59 + 1) {
			fVec29[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec77[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 32768; l61 = l61 + 1) {
			fVec30[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec75[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 4096; l63 = l63 + 1) {
			fVec31[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec81[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 65536; l65 = l65 + 1) {
			fVec32[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec79[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec0[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec1[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec2[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec3[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec4[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec5[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fRec6[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec7[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec8[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec9[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec10[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec11[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec12[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec13[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec14[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec15[l82] = 0.0f;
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
	virtual Fr_octdown* clone() {
		return new Fr_octdown();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Below", &fHslider0, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider1, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.6f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0114f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.4f), FAUSTFLOAT(0.0014f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = std::pow(0.001f, 0.045522626f / fSlow1);
		float fSlow3 = std::pow(0.001f, 0.05266221f / fSlow1);
		float fSlow4 = std::pow(0.001f, 0.0725961f / fSlow1);
		float fSlow5 = std::pow(0.001f, 0.1379363f / fSlow1);
		float fSlow6 = std::pow(0.001f, 0.0382f / fSlow1);
		float fSlow7 = std::pow(0.001f, 0.25449553f / fSlow1);
		float fSlow8 = std::pow(0.001f, 0.1846124f / fSlow1);
		float fSlow9 = std::pow(0.001f, 0.100070566f / fSlow1);
		float fSlow10 = std::pow(0.001f, 0.35081506f / fSlow1);
		float fSlow11 = std::pow(0.001f, 0.15958692f / fSlow1);
		float fSlow12 = std::pow(0.001f, 0.08397765f / fSlow1);
		float fSlow13 = std::pow(0.001f, 0.29438952f / fSlow1);
		float fSlow14 = std::pow(0.001f, 0.06274909f / fSlow1);
		float fSlow15 = std::pow(0.001f, 0.21997957f / fSlow1);
		float fSlow16 = std::pow(0.001f, 0.1157687f / fSlow1);
		float fSlow17 = std::pow(0.001f, 0.40584004f / fSlow1);
		float fSlow18 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec22[0] = std::fmod(fConst1 + fRec22[1] + 0.5f, fConst1);
			float fTemp0 = std::min<float>(fConst2 * fRec22[0], 1.0f);
			float fTemp1 = float(input0[i0]);
			fVec0[IOTA0 & 131071] = fTemp1;
			float fTemp2 = std::max<float>(0.0f, fConst1 + fRec22[0]);
			int iTemp3 = int(std::min<float>(65537.0f, fTemp2));
			float fTemp4 = std::floor(fTemp2);
			float fTemp5 = std::max<float>(0.0f, fRec22[0]);
			int iTemp6 = int(std::min<float>(65537.0f, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			float fTemp8 = fSlow0 * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6))) & 131071] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6 + 1))) & 131071]) * fTemp0 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3))) & 131071] * (fTemp4 + (1.0f - fTemp2)) + (fTemp2 - fTemp4) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3 + 1))) & 131071]) * (1.0f - fTemp0)) - fRec20[1];
			fRec20[0] = fRec20[1] + fConst5 * fTemp8;
			float fRec21 = fRec20[1] + fConst4 * fTemp8;
			float fTemp9 = fRec21 - 0.6f * fRec18[1];
			fVec1[IOTA0 & 511] = fTemp9;
			fRec18[0] = fConst12 * fVec1[(IOTA0 - iConst11) & 511] + fConst10 * fVec1[(IOTA0 - iConst8) & 511];
			float fRec19 = 0.6f * fTemp9;
			float fTemp10 = fRec18[1] + fRec19 + fRec1[1];
			fVec2[IOTA0 & 16383] = fTemp10;
			float fTemp11 = fConst19 * fVec2[(IOTA0 - iConst18) & 16383] + fConst17 * fVec2[(IOTA0 - iConst15) & 16383] - fRec16[1];
			fRec16[0] = fRec16[1] + fConst22 * fTemp11;
			float fRec17 = fRec16[1] + fConst21 * fTemp11;
			float fTemp12 = fSlow2 * fRec17;
			float fTemp13 = fRec21 - 0.6f * fRec25[1];
			fVec3[IOTA0 & 1023] = fTemp13;
			fRec25[0] = fConst29 * fVec3[(IOTA0 - iConst28) & 1023] + fConst27 * fVec3[(IOTA0 - iConst25) & 1023];
			float fRec26 = 0.6f * fTemp13;
			float fTemp14 = fRec25[1] + fRec26 + fRec2[1];
			fVec4[IOTA0 & 16383] = fTemp14;
			float fTemp15 = fConst36 * fVec4[(IOTA0 - iConst35) & 16383] + fConst34 * fVec4[(IOTA0 - iConst32) & 16383] - fRec23[1];
			fRec23[0] = fRec23[1] + fConst22 * fTemp15;
			float fRec24 = fRec23[1] + fConst21 * fTemp15;
			float fTemp16 = fSlow3 * fRec24;
			float fTemp17 = fRec21 - 0.6f * fRec29[1];
			fVec5[IOTA0 & 1023] = fTemp17;
			fRec29[0] = fConst43 * fVec5[(IOTA0 - iConst42) & 1023] + fConst41 * fVec5[(IOTA0 - iConst39) & 1023];
			float fRec30 = 0.6f * fTemp17;
			float fTemp18 = fRec29[1] + fRec30 + fRec4[1];
			fVec6[IOTA0 & 16383] = fTemp18;
			float fTemp19 = fConst50 * fVec6[(IOTA0 - iConst49) & 16383] + fConst48 * fVec6[(IOTA0 - iConst46) & 16383] - fRec27[1];
			fRec27[0] = fRec27[1] + fConst22 * fTemp19;
			float fRec28 = fRec27[1] + fConst21 * fTemp19;
			float fTemp20 = fSlow4 * fRec28;
			float fTemp21 = fRec21 - 0.6f * fRec33[1];
			fVec7[IOTA0 & 2047] = fTemp21;
			fRec33[0] = fConst57 * fVec7[(IOTA0 - iConst56) & 2047] + fConst55 * fVec7[(IOTA0 - iConst53) & 2047];
			float fRec34 = 0.6f * fTemp21;
			float fTemp22 = fRec33[1] + fRec34 + fRec8[1];
			fVec8[IOTA0 & 32767] = fTemp22;
			float fTemp23 = fConst64 * fVec8[(IOTA0 - iConst63) & 32767] + fConst62 * fVec8[(IOTA0 - iConst60) & 32767] - fRec31[1];
			fRec31[0] = fRec31[1] + fConst22 * fTemp23;
			float fRec32 = fRec31[1] + fConst21 * fTemp23;
			float fTemp24 = fSlow5 * fRec32;
			float fTemp25 = fRec21 - 0.6f * fRec37[1];
			fVec9[IOTA0 & 255] = fTemp25;
			fRec37[0] = fConst71 * fVec9[(IOTA0 - iConst70) & 255] + fConst69 * fVec9[(IOTA0 - iConst67) & 255];
			float fRec38 = 0.6f * fTemp25;
			float fTemp26 = fRec37[1] + fRec38 + fRec0[1];
			fVec10[IOTA0 & 8191] = fTemp26;
			float fTemp27 = fConst78 * fVec10[(IOTA0 - iConst77) & 8191] + fConst76 * fVec10[(IOTA0 - iConst74) & 8191] - fRec35[1];
			fRec35[0] = fRec35[1] + fConst22 * fTemp27;
			float fRec36 = fRec35[1] + fConst21 * fTemp27;
			float fTemp28 = fSlow6 * fRec36;
			float fTemp29 = fTemp28 + fTemp24;
			float fTemp30 = fRec21 - 0.6f * fRec41[1];
			fVec11[IOTA0 & 4095] = fTemp30;
			fRec41[0] = fConst85 * fVec11[(IOTA0 - iConst84) & 4095] + fConst83 * fVec11[(IOTA0 - iConst81) & 4095];
			float fRec42 = 0.6f * fTemp30;
			float fTemp31 = fRec41[1] + fRec42 + fRec12[1];
			fVec12[IOTA0 & 65535] = fTemp31;
			float fTemp32 = fConst92 * fVec12[(IOTA0 - iConst91) & 65535] + fConst90 * fVec12[(IOTA0 - iConst88) & 65535] - fRec39[1];
			fRec39[0] = fRec39[1] + fConst22 * fTemp32;
			float fRec40 = fRec39[1] + fConst21 * fTemp32;
			float fTemp33 = fSlow7 * fRec40;
			float fTemp34 = fTemp33 + fTemp29 + fTemp20;
			float fTemp35 = fRec21 - 0.6f * fRec45[1];
			fVec13[IOTA0 & 4095] = fTemp35;
			fRec45[0] = fConst99 * fVec13[(IOTA0 - iConst98) & 4095] + fConst97 * fVec13[(IOTA0 - iConst95) & 4095];
			float fRec46 = 0.6f * fTemp35;
			float fTemp36 = fRec45[1] + fRec46 + fRec10[1];
			fVec14[IOTA0 & 65535] = fTemp36;
			float fTemp37 = fConst106 * fVec14[(IOTA0 - iConst105) & 65535] + fConst104 * fVec14[(IOTA0 - iConst102) & 65535] - fRec43[1];
			fRec43[0] = fRec43[1] + fConst22 * fTemp37;
			float fRec44 = fRec43[1] + fConst21 * fTemp37;
			float fTemp38 = fSlow8 * fRec44;
			float fTemp39 = fRec21 - 0.6f * fRec49[1];
			fVec15[IOTA0 & 2047] = fTemp39;
			fRec49[0] = fConst113 * fVec15[(IOTA0 - iConst112) & 2047] + fConst111 * fVec15[(IOTA0 - iConst109) & 2047];
			float fRec50 = 0.6f * fTemp39;
			float fTemp40 = fRec49[1] + fRec50 + fRec6[1];
			fVec16[IOTA0 & 32767] = fTemp40;
			float fTemp41 = fConst120 * fVec16[(IOTA0 - iConst119) & 32767] + fConst118 * fVec16[(IOTA0 - iConst116) & 32767] - fRec47[1];
			fRec47[0] = fRec47[1] + fConst22 * fTemp41;
			float fRec48 = fRec47[1] + fConst21 * fTemp41;
			float fTemp42 = fSlow9 * fRec48;
			float fTemp43 = fRec21 - 0.6f * fRec53[1];
			fVec17[IOTA0 & 4095] = fTemp43;
			fRec53[0] = fConst127 * fVec17[(IOTA0 - iConst126) & 4095] + fConst125 * fVec17[(IOTA0 - iConst123) & 4095];
			float fRec54 = 0.6f * fTemp43;
			float fTemp44 = fRec53[1] + fRec54 + fRec14[1];
			fVec18[IOTA0 & 65535] = fTemp44;
			float fTemp45 = fConst134 * fVec18[(IOTA0 - iConst133) & 65535] + fConst132 * fVec18[(IOTA0 - iConst130) & 65535] - fRec51[1];
			fRec51[0] = fRec51[1] + fConst22 * fTemp45;
			float fRec52 = fRec51[1] + fConst21 * fTemp45;
			float fTemp46 = fSlow10 * fRec52;
			float fTemp47 = fTemp46 + fTemp42 + fTemp38 + fTemp34 + fTemp16;
			float fTemp48 = fRec21 - 0.6f * fRec57[1];
			fVec19[IOTA0 & 4095] = fTemp48;
			fRec57[0] = fConst141 * fVec19[(IOTA0 - iConst140) & 4095] + fConst139 * fVec19[(IOTA0 - iConst137) & 4095];
			float fRec58 = 0.6f * fTemp48;
			float fTemp49 = fRec57[1] + fRec58 + fRec9[1];
			fVec20[IOTA0 & 32767] = fTemp49;
			float fTemp50 = fConst148 * fVec20[(IOTA0 - iConst147) & 32767] + fConst146 * fVec20[(IOTA0 - iConst144) & 32767] - fRec55[1];
			fRec55[0] = fRec55[1] + fConst22 * fTemp50;
			float fRec56 = fRec55[1] + fConst21 * fTemp50;
			float fTemp51 = fSlow11 * fRec56;
			float fTemp52 = fRec21 - 0.6f * fRec61[1];
			fVec21[IOTA0 & 2047] = fTemp52;
			fRec61[0] = fConst155 * fVec21[(IOTA0 - iConst154) & 2047] + fConst153 * fVec21[(IOTA0 - iConst151) & 2047];
			float fRec62 = 0.6f * fTemp52;
			float fTemp53 = fRec61[1] + fRec62 + fRec5[1];
			fVec22[IOTA0 & 16383] = fTemp53;
			float fTemp54 = fConst162 * fVec22[(IOTA0 - iConst161) & 16383] + fConst160 * fVec22[(IOTA0 - iConst158) & 16383] - fRec59[1];
			fRec59[0] = fRec59[1] + fConst22 * fTemp54;
			float fRec60 = fRec59[1] + fConst21 * fTemp54;
			float fTemp55 = fSlow12 * fRec60;
			float fTemp56 = fRec21 - 0.6f * fRec65[1];
			fVec23[IOTA0 & 4095] = fTemp56;
			fRec65[0] = fConst169 * fVec23[(IOTA0 - iConst168) & 4095] + fConst167 * fVec23[(IOTA0 - iConst165) & 4095];
			float fRec66 = 0.6f * fTemp56;
			float fTemp57 = fRec65[1] + fRec66 + fRec13[1];
			fVec24[IOTA0 & 65535] = fTemp57;
			float fTemp58 = fConst176 * fVec24[(IOTA0 - iConst175) & 65535] + fConst174 * fVec24[(IOTA0 - iConst172) & 65535] - fRec63[1];
			fRec63[0] = fRec63[1] + fConst22 * fTemp58;
			float fRec64 = fRec63[1] + fConst21 * fTemp58;
			float fTemp59 = fSlow13 * fRec64;
			float fTemp60 = fRec21 - 0.6f * fRec69[1];
			fVec25[IOTA0 & 1023] = fTemp60;
			fRec69[0] = fConst183 * fVec25[(IOTA0 - iConst182) & 1023] + fConst181 * fVec25[(IOTA0 - iConst179) & 1023];
			float fRec70 = 0.6f * fTemp60;
			float fTemp61 = fRec69[1] + fRec70 + fRec3[1];
			fVec26[IOTA0 & 16383] = fTemp61;
			float fTemp62 = fConst190 * fVec26[(IOTA0 - iConst189) & 16383] + fConst188 * fVec26[(IOTA0 - iConst186) & 16383] - fRec67[1];
			fRec67[0] = fRec67[1] + fConst22 * fTemp62;
			float fRec68 = fRec67[1] + fConst21 * fTemp62;
			float fTemp63 = fSlow14 * fRec68;
			float fTemp64 = fRec21 - 0.6f * fRec73[1];
			fVec27[IOTA0 & 4095] = fTemp64;
			fRec73[0] = fConst197 * fVec27[(IOTA0 - iConst196) & 4095] + fConst195 * fVec27[(IOTA0 - iConst193) & 4095];
			float fRec74 = 0.6f * fTemp64;
			float fTemp65 = fRec73[1] + fRec74 + fRec11[1];
			fVec28[IOTA0 & 65535] = fTemp65;
			float fTemp66 = fConst204 * fVec28[(IOTA0 - iConst203) & 65535] + fConst202 * fVec28[(IOTA0 - iConst200) & 65535] - fRec71[1];
			fRec71[0] = fRec71[1] + fConst22 * fTemp66;
			float fRec72 = fRec71[1] + fConst21 * fTemp66;
			float fTemp67 = fSlow15 * fRec72;
			float fTemp68 = fRec21 - 0.6f * fRec77[1];
			fVec29[IOTA0 & 2047] = fTemp68;
			fRec77[0] = fConst211 * fVec29[(IOTA0 - iConst210) & 2047] + fConst209 * fVec29[(IOTA0 - iConst207) & 2047];
			float fRec78 = 0.6f * fTemp68;
			float fTemp69 = fRec77[1] + fRec78 + fRec7[1];
			fVec30[IOTA0 & 32767] = fTemp69;
			float fTemp70 = fConst218 * fVec30[(IOTA0 - iConst217) & 32767] + fConst216 * fVec30[(IOTA0 - iConst214) & 32767] - fRec75[1];
			fRec75[0] = fRec75[1] + fConst22 * fTemp70;
			float fRec76 = fRec75[1] + fConst21 * fTemp70;
			float fTemp71 = fSlow16 * fRec76;
			float fTemp72 = fRec21 - 0.6f * fRec81[1];
			fVec31[IOTA0 & 4095] = fTemp72;
			fRec81[0] = fConst225 * fVec31[(IOTA0 - iConst224) & 4095] + fConst223 * fVec31[(IOTA0 - iConst221) & 4095];
			float fRec82 = 0.6f * fTemp72;
			float fTemp73 = fRec81[1] + fRec82 + fRec15[1];
			fVec32[IOTA0 & 65535] = fTemp73;
			float fTemp74 = fConst232 * fVec32[(IOTA0 - iConst231) & 65535] + fConst230 * fVec32[(IOTA0 - iConst228) & 65535] - fRec79[1];
			fRec79[0] = fRec79[1] + fConst22 * fTemp74;
			float fRec80 = fRec79[1] + fConst21 * fTemp74;
			float fTemp75 = fSlow17 * fRec80;
			fRec0[0] = 0.25f * (fTemp75 + fTemp71 + fTemp67 + fTemp63 + fTemp59 + fTemp55 + fTemp51 + fTemp47 + fTemp12);
			fRec1[0] = 0.25f * (fTemp47 - (fTemp75 + fTemp71 + fTemp67 + fTemp59 + fTemp12 + fTemp51 + fTemp55 + fTemp63));
			float fTemp76 = fTemp46 + fTemp16 + fTemp38 + fTemp42;
			fRec2[0] = 0.25f * (fTemp59 + fTemp55 + fTemp51 + fTemp34 + fTemp12 - (fTemp75 + fTemp71 + fTemp67 + fTemp76 + fTemp63));
			fRec3[0] = 0.25f * (fTemp75 + fTemp71 + fTemp67 + fTemp34 + fTemp63 - (fTemp59 + fTemp55 + fTemp51 + fTemp76 + fTemp12));
			float fTemp77 = fTemp20 + fTemp33;
			float fTemp78 = fTemp46 + fTemp77 + fTemp42;
			float fTemp79 = fTemp38 + fTemp29 + fTemp16;
			fRec4[0] = 0.25f * (fTemp67 + fTemp63 + fTemp51 + fTemp12 + fTemp79 - (fTemp75 + fTemp71 + fTemp59 + fTemp55 + fTemp78));
			fRec5[0] = 0.25f * (fTemp75 + fTemp71 + fTemp59 + fTemp55 + fTemp79 - (fTemp67 + fTemp63 + fTemp51 + fTemp12 + fTemp78));
			float fTemp80 = fTemp38 + fTemp77 + fTemp16;
			float fTemp81 = fTemp46 + fTemp29 + fTemp42;
			fRec6[0] = 0.25f * (fTemp75 + fTemp71 + fTemp51 + fTemp12 + fTemp81 - (fTemp67 + fTemp63 + fTemp59 + fTemp55 + fTemp80));
			fRec7[0] = 0.25f * (fTemp67 + fTemp63 + fTemp59 + fTemp55 + fTemp81 - (fTemp75 + fTemp71 + fTemp51 + fTemp12 + fTemp80));
			float fTemp82 = fTemp24 + fTemp33;
			float fTemp83 = fTemp46 + fTemp38 + fTemp82;
			float fTemp84 = fTemp28 + fTemp20;
			float fTemp85 = fTemp42 + fTemp16 + fTemp84;
			fRec8[0] = 0.25f * (fTemp71 + fTemp63 + fTemp55 + fTemp12 + fTemp85 - (fTemp75 + fTemp67 + fTemp59 + fTemp51 + fTemp83));
			fRec9[0] = 0.25f * (fTemp75 + fTemp67 + fTemp59 + fTemp51 + fTemp85 - (fTemp71 + fTemp63 + fTemp55 + fTemp12 + fTemp83));
			float fTemp86 = fTemp42 + fTemp16 + fTemp82;
			float fTemp87 = fTemp46 + fTemp38 + fTemp84;
			fRec10[0] = 0.25f * (fTemp75 + fTemp67 + fTemp55 + fTemp12 + fTemp87 - (fTemp71 + fTemp63 + fTemp59 + fTemp51 + fTemp86));
			fRec11[0] = 0.25f * (fTemp71 + fTemp63 + fTemp59 + fTemp51 + fTemp87 - (fTemp75 + fTemp67 + fTemp55 + fTemp12 + fTemp86));
			float fTemp88 = fTemp24 + fTemp20;
			float fTemp89 = fTemp42 + fTemp38 + fTemp88;
			float fTemp90 = fTemp28 + fTemp33;
			float fTemp91 = fTemp46 + fTemp16 + fTemp90;
			fRec12[0] = 0.25f * (fTemp75 + fTemp63 + fTemp59 + fTemp12 + fTemp91 - (fTemp71 + fTemp67 + fTemp55 + fTemp51 + fTemp89));
			fRec13[0] = 0.25f * (fTemp71 + fTemp67 + fTemp55 + fTemp51 + fTemp91 - (fTemp75 + fTemp63 + fTemp59 + fTemp12 + fTemp89));
			float fTemp92 = fTemp46 + fTemp16 + fTemp88;
			float fTemp93 = fTemp42 + fTemp38 + fTemp90;
			fRec14[0] = 0.25f * (fTemp71 + fTemp67 + fTemp59 + fTemp12 + fTemp93 - (fTemp75 + fTemp63 + fTemp55 + fTemp51 + fTemp92));
			fRec15[0] = 0.25f * (fTemp75 + fTemp63 + fTemp55 + fTemp51 + fTemp93 - (fTemp71 + fTemp67 + fTemp59 + fTemp12 + fTemp92));
			output0[i0] = FAUSTFLOAT(fTemp1 + fSlow18 * (fRec0[0] + fRec2[0] + fRec4[0] + fRec6[0] + fRec8[0] + fRec10[0] + fRec12[0] + fRec14[0]));
			output1[i0] = FAUSTFLOAT(float(input1[i0]) + fSlow18 * (fRec1[0] + fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0] + fRec11[0] + fRec13[0] + fRec15[0]));
			fRec22[1] = fRec22[0];
			IOTA0 = IOTA0 + 1;
			fRec20[1] = fRec20[0];
			fRec18[1] = fRec18[0];
			fRec16[1] = fRec16[0];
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
			fRec49[1] = fRec49[0];
			fRec47[1] = fRec47[0];
			fRec53[1] = fRec53[0];
			fRec51[1] = fRec51[0];
			fRec57[1] = fRec57[0];
			fRec55[1] = fRec55[0];
			fRec61[1] = fRec61[0];
			fRec59[1] = fRec59[0];
			fRec65[1] = fRec65[0];
			fRec63[1] = fRec63[0];
			fRec69[1] = fRec69[0];
			fRec67[1] = fRec67[0];
			fRec73[1] = fRec73[0];
			fRec71[1] = fRec71[0];
			fRec77[1] = fRec77[0];
			fRec75[1] = fRec75[0];
			fRec81[1] = fRec81[0];
			fRec79[1] = fRec79[0];
			fRec0[1] = fRec0[0];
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
		}
	}
};
dsp* makeFr_octdown()    { return new Fr_octdown(); }

class Fr_tremverbSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFr_tremverbSIG0() {
		return 0;
	}
	int getNumOutputsFr_tremverbSIG0() {
		return 1;
	}
	void instanceInitFr_tremverbSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFr_tremverbSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fr_tremverbSIG0* newFr_tremverbSIG0() { return (Fr_tremverbSIG0*)new Fr_tremverbSIG0(); }
static void deleteFr_tremverbSIG0(Fr_tremverbSIG0* dsp) { delete dsp; }
static float ftbl0Fr_tremverbSIG0[65536];
class Fr_tremverb : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	int IOTA0;
	float fVec2[512];
	int iConst4;
	float fConst6;
	int iConst7;
	float fConst8;
	float fRec13[2];
	float fVec3[8192];
	int iConst11;
	float fConst13;
	int iConst14;
	float fConst15;
	float fConst17;
	float fConst18;
	float fRec11[2];
	FAUSTFLOAT fHslider2;
	float fVec4[1024];
	int iConst21;
	float fConst23;
	int iConst24;
	float fConst25;
	float fRec17[2];
	float fVec5[8192];
	int iConst28;
	float fConst30;
	int iConst31;
	float fConst32;
	float fRec15[2];
	float fVec6[1024];
	int iConst35;
	float fConst37;
	int iConst38;
	float fConst39;
	float fRec21[2];
	float fVec7[16384];
	int iConst42;
	float fConst44;
	int iConst45;
	float fConst46;
	float fRec19[2];
	float fVec8[256];
	int iConst49;
	float fConst51;
	int iConst52;
	float fConst53;
	float fRec25[2];
	float fVec9[8192];
	int iConst56;
	float fConst58;
	int iConst59;
	float fConst60;
	float fRec23[2];
	float fVec10[2048];
	int iConst63;
	float fConst65;
	int iConst66;
	float fConst67;
	float fRec29[2];
	float fVec11[16384];
	int iConst70;
	float fConst72;
	int iConst73;
	float fConst74;
	float fRec27[2];
	float fVec12[2048];
	int iConst77;
	float fConst79;
	int iConst80;
	float fConst81;
	float fRec33[2];
	float fVec13[16384];
	int iConst84;
	float fConst86;
	int iConst87;
	float fConst88;
	float fRec31[2];
	float fVec14[1024];
	int iConst91;
	float fConst93;
	int iConst94;
	float fConst95;
	float fRec37[2];
	float fVec15[16384];
	int iConst98;
	float fConst100;
	int iConst101;
	float fConst102;
	float fRec35[2];
	float fVec16[2048];
	int iConst105;
	float fConst107;
	int iConst108;
	float fConst109;
	float fRec41[2];
	float fVec17[16384];
	int iConst112;
	float fConst114;
	int iConst115;
	float fConst116;
	float fRec39[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	FAUSTFLOAT fHslider3;
 public:
	Fr_tremverb() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fr_tremverbSIG0* sig0 = newFr_tremverbSIG0();
		sig0->instanceInitFr_tremverbSIG0(sample_rate);
		sig0->fillFr_tremverbSIG0(65536, ftbl0Fr_tremverbSIG0);
		deleteFr_tremverbSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		float fConst2 = std::max<float>(0.0f, 0.001875f * fConst0 + -1.0f);
		int iConst3 = int(std::min<float>(4097.0f, fConst2));
		iConst4 = std::min<int>(4097, std::max<int>(0, iConst3 + 1));
		float fConst5 = std::floor(fConst2);
		fConst6 = fConst2 - fConst5;
		iConst7 = std::min<int>(4097, std::max<int>(0, iConst3));
		fConst8 = fConst5 + (1.0f - fConst2);
		float fConst9 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.03186584f * fConst0));
		int iConst10 = int(std::min<float>(65537.0f, fConst9));
		iConst11 = std::min<int>(65537, std::max<int>(0, iConst10 + 1));
		float fConst12 = std::floor(fConst9);
		fConst13 = fConst9 - fConst12;
		iConst14 = std::min<int>(65537, std::max<int>(0, iConst10));
		fConst15 = fConst12 + (1.0f - fConst9);
		float fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(15707.963f / fConst0, 1.5676547f)));
		fConst17 = fConst16 * std::min<float>(3.4028235e+38f, 1.0f / (fConst16 + 1.0f));
		fConst18 = 2.0f * fConst17;
		float fConst19 = std::max<float>(0.0f, 0.0029791666f * fConst0 + -1.0f);
		int iConst20 = int(std::min<float>(4097.0f, fConst19));
		iConst21 = std::min<int>(4097, std::max<int>(0, iConst20 + 1));
		float fConst22 = std::floor(fConst19);
		fConst23 = fConst19 - fConst22;
		iConst24 = std::min<int>(4097, std::max<int>(0, iConst20));
		fConst25 = fConst22 + (1.0f - fConst19);
		float fConst26 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.036863547f * fConst0));
		int iConst27 = int(std::min<float>(65537.0f, fConst26));
		iConst28 = std::min<int>(65537, std::max<int>(0, iConst27 + 1));
		float fConst29 = std::floor(fConst26);
		fConst30 = fConst26 - fConst29;
		iConst31 = std::min<int>(65537, std::max<int>(0, iConst27));
		fConst32 = fConst29 + (1.0f - fConst26);
		float fConst33 = std::max<float>(0.0f, 0.0051875f * fConst0 + -1.0f);
		int iConst34 = int(std::min<float>(4097.0f, fConst33));
		iConst35 = std::min<int>(4097, std::max<int>(0, iConst34 + 1));
		float fConst36 = std::floor(fConst33);
		fConst37 = fConst33 - fConst36;
		iConst38 = std::min<int>(4097, std::max<int>(0, iConst34));
		fConst39 = fConst36 + (1.0f - fConst33);
		float fConst40 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.05081727f * fConst0));
		int iConst41 = int(std::min<float>(65537.0f, fConst40));
		iConst42 = std::min<int>(65537, std::max<int>(0, iConst41 + 1));
		float fConst43 = std::floor(fConst40);
		fConst44 = fConst40 - fConst43;
		iConst45 = std::min<int>(65537, std::max<int>(0, iConst41));
		fConst46 = fConst43 + (1.0f - fConst40);
		float fConst47 = std::max<float>(0.0f, 0.00077083334f * fConst0 + -1.0f);
		int iConst48 = int(std::min<float>(4097.0f, fConst47));
		iConst49 = std::min<int>(4097, std::max<int>(0, iConst48 + 1));
		float fConst50 = std::floor(fConst47);
		fConst51 = fConst47 - fConst50;
		iConst52 = std::min<int>(4097, std::max<int>(0, iConst48));
		fConst53 = fConst50 + (1.0f - fConst47);
		float fConst54 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.02674f * fConst0));
		int iConst55 = int(std::min<float>(65537.0f, fConst54));
		iConst56 = std::min<int>(65537, std::max<int>(0, iConst55 + 1));
		float fConst57 = std::floor(fConst54);
		fConst58 = fConst54 - fConst57;
		iConst59 = std::min<int>(65537, std::max<int>(0, iConst55));
		fConst60 = fConst57 + (1.0f - fConst54);
		float fConst61 = std::max<float>(0.0f, 0.0073958333f * fConst0 + -1.0f);
		int iConst62 = int(std::min<float>(4097.0f, fConst61));
		iConst63 = std::min<int>(4097, std::max<int>(0, iConst62 + 1));
		float fConst64 = std::floor(fConst61);
		fConst65 = fConst61 - fConst64;
		iConst66 = std::min<int>(4097, std::max<int>(0, iConst62));
		fConst67 = fConst64 + (1.0f - fConst61);
		float fConst68 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.0700494f * fConst0));
		int iConst69 = int(std::min<float>(65537.0f, fConst68));
		iConst70 = std::min<int>(65537, std::max<int>(0, iConst69 + 1));
		float fConst71 = std::floor(fConst68);
		fConst72 = fConst68 - fConst71;
		iConst73 = std::min<int>(65537, std::max<int>(0, iConst69));
		fConst74 = fConst71 + (1.0f - fConst68);
		float fConst75 = std::max<float>(0.0f, 0.0062916665f * fConst0 + -1.0f);
		int iConst76 = int(std::min<float>(4097.0f, fConst75));
		iConst77 = std::min<int>(4097, std::max<int>(0, iConst76 + 1));
		float fConst78 = std::floor(fConst75);
		fConst79 = fConst75 - fConst78;
		iConst80 = std::min<int>(4097, std::max<int>(0, iConst76));
		fConst81 = fConst78 + (1.0f - fConst75);
		float fConst82 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.05878435f * fConst0));
		int iConst83 = int(std::min<float>(65537.0f, fConst82));
		iConst84 = std::min<int>(65537, std::max<int>(0, iConst83 + 1));
		float fConst85 = std::floor(fConst82);
		fConst86 = fConst82 - fConst85;
		iConst87 = std::min<int>(65537, std::max<int>(0, iConst83));
		fConst88 = fConst85 + (1.0f - fConst82);
		float fConst89 = std::max<float>(0.0f, 0.0040833335f * fConst0 + -1.0f);
		int iConst90 = int(std::min<float>(4097.0f, fConst89));
		iConst91 = std::min<int>(4097, std::max<int>(0, iConst90 + 1));
		float fConst92 = std::floor(fConst89);
		fConst93 = fConst89 - fConst92;
		iConst94 = std::min<int>(4097, std::max<int>(0, iConst90));
		fConst95 = fConst92 + (1.0f - fConst89);
		float fConst96 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.04392436f * fConst0));
		int iConst97 = int(std::min<float>(65537.0f, fConst96));
		iConst98 = std::min<int>(65537, std::max<int>(0, iConst97 + 1));
		float fConst99 = std::floor(fConst96);
		fConst100 = fConst96 - fConst99;
		iConst101 = std::min<int>(65537, std::max<int>(0, iConst97));
		fConst102 = fConst99 + (1.0f - fConst96);
		float fConst103 = std::max<float>(0.0f, 0.0085f * fConst0 + -1.0f);
		int iConst104 = int(std::min<float>(4097.0f, fConst103));
		iConst105 = std::min<int>(4097, std::max<int>(0, iConst104 + 1));
		float fConst106 = std::floor(fConst103);
		fConst107 = fConst103 - fConst106;
		iConst108 = std::min<int>(4097, std::max<int>(0, iConst104));
		fConst109 = fConst106 + (1.0f - fConst103);
		float fConst110 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.08103809f * fConst0));
		int iConst111 = int(std::min<float>(65537.0f, fConst110));
		iConst112 = std::min<int>(65537, std::max<int>(0, iConst111 + 1));
		float fConst113 = std::floor(fConst110);
		fConst114 = fConst110 - fConst113;
		iConst115 = std::min<int>(65537, std::max<int>(0, iConst111));
		fConst116 = fConst113 + (1.0f - fConst110);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5.5f);
		fHslider1 = FAUSTFLOAT(0.9f);
		fHslider2 = FAUSTFLOAT(2.6f);
		fHslider3 = FAUSTFLOAT(0.7f);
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
		IOTA0 = 0;
		for (int l5 = 0; l5 < 512; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec13[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 8192; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec11[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 1024; l9 = l9 + 1) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec17[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 8192; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec15[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 1024; l13 = l13 + 1) {
			fVec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec21[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 16384; l15 = l15 + 1) {
			fVec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec19[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 256; l17 = l17 + 1) {
			fVec8[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec25[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 8192; l19 = l19 + 1) {
			fVec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec23[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2048; l21 = l21 + 1) {
			fVec10[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec29[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 16384; l23 = l23 + 1) {
			fVec11[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec27[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2048; l25 = l25 + 1) {
			fVec12[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec33[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 16384; l27 = l27 + 1) {
			fVec13[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec31[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 1024; l29 = l29 + 1) {
			fVec14[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec37[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 16384; l31 = l31 + 1) {
			fVec15[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec35[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2048; l33 = l33 + 1) {
			fVec16[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec41[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 16384; l35 = l35 + 1) {
			fVec17[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec39[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec3[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec4[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec5[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec6[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec7[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec8[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec9[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec10[l44] = 0.0f;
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
	virtual Fr_tremverb* clone() {
		return new Fr_tremverb();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider2, FAUSTFLOAT(2.6f), FAUSTFLOAT(0.4f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0086f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(5.5f), FAUSTFLOAT(0.3f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0137f));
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
		float fSlow5 = 0.5f * float(fHslider1);
		float fSlow6 = float(fHslider2);
		float fSlow7 = std::pow(0.001f, 0.03186584f / fSlow6);
		float fSlow8 = std::pow(0.001f, 0.036863547f / fSlow6);
		float fSlow9 = std::pow(0.001f, 0.05081727f / fSlow6);
		float fSlow10 = std::pow(0.001f, 0.02674f / fSlow6);
		float fSlow11 = std::pow(0.001f, 0.0700494f / fSlow6);
		float fSlow12 = std::pow(0.001f, 0.05878435f / fSlow6);
		float fSlow13 = std::pow(0.001f, 0.04392436f / fSlow6);
		float fSlow14 = std::pow(0.001f, 0.08103809f / fSlow6);
		float fSlow15 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 1.0f - fSlow5 * (ftbl0Fr_tremverbSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))] + 1.0f);
			float fTemp3 = float(input1[i0]);
			float fTemp4 = fTemp3 - 0.6f * fRec13[1];
			fVec2[IOTA0 & 511] = fTemp4;
			fRec13[0] = fConst8 * fVec2[(IOTA0 - iConst7) & 511] + fConst6 * fVec2[(IOTA0 - iConst4) & 511];
			float fRec14 = 0.6f * fTemp4;
			float fTemp5 = fRec13[1] + fRec14 + fRec4[1];
			fVec3[IOTA0 & 8191] = fTemp5;
			float fTemp6 = fConst15 * fVec3[(IOTA0 - iConst14) & 8191] + fConst13 * fVec3[(IOTA0 - iConst11) & 8191] - fRec11[1];
			fRec11[0] = fRec11[1] + fConst18 * fTemp6;
			float fRec12 = fRec11[1] + fConst17 * fTemp6;
			float fTemp7 = fSlow7 * fRec12;
			float fTemp8 = float(input0[i0]);
			float fTemp9 = fTemp8 - 0.6f * fRec17[1];
			fVec4[IOTA0 & 1023] = fTemp9;
			fRec17[0] = fConst25 * fVec4[(IOTA0 - iConst24) & 1023] + fConst23 * fVec4[(IOTA0 - iConst21) & 1023];
			float fRec18 = 0.6f * fTemp9;
			float fTemp10 = fRec17[1] + fRec18 + fRec5[1];
			fVec5[IOTA0 & 8191] = fTemp10;
			float fTemp11 = fConst32 * fVec5[(IOTA0 - iConst31) & 8191] + fConst30 * fVec5[(IOTA0 - iConst28) & 8191] - fRec15[1];
			fRec15[0] = fRec15[1] + fConst18 * fTemp11;
			float fRec16 = fRec15[1] + fConst17 * fTemp11;
			float fTemp12 = fSlow8 * fRec16;
			float fTemp13 = fTemp8 - 0.6f * fRec21[1];
			fVec6[IOTA0 & 1023] = fTemp13;
			fRec21[0] = fConst39 * fVec6[(IOTA0 - iConst38) & 1023] + fConst37 * fVec6[(IOTA0 - iConst35) & 1023];
			float fRec22 = 0.6f * fTemp13;
			float fTemp14 = fRec21[1] + fRec22 + fRec7[1];
			fVec7[IOTA0 & 16383] = fTemp14;
			float fTemp15 = fConst46 * fVec7[(IOTA0 - iConst45) & 16383] + fConst44 * fVec7[(IOTA0 - iConst42) & 16383] - fRec19[1];
			fRec19[0] = fRec19[1] + fConst18 * fTemp15;
			float fRec20 = fRec19[1] + fConst17 * fTemp15;
			float fTemp16 = fSlow9 * fRec20;
			float fTemp17 = fTemp8 - 0.6f * fRec25[1];
			fVec8[IOTA0 & 255] = fTemp17;
			fRec25[0] = fConst53 * fVec8[(IOTA0 - iConst52) & 255] + fConst51 * fVec8[(IOTA0 - iConst49) & 255];
			float fRec26 = 0.6f * fTemp17;
			float fTemp18 = fRec25[1] + fRec26 + fRec3[1];
			fVec9[IOTA0 & 8191] = fTemp18;
			float fTemp19 = fConst60 * fVec9[(IOTA0 - iConst59) & 8191] + fConst58 * fVec9[(IOTA0 - iConst56) & 8191] - fRec23[1];
			fRec23[0] = fRec23[1] + fConst18 * fTemp19;
			float fRec24 = fRec23[1] + fConst17 * fTemp19;
			float fTemp20 = fSlow10 * fRec24;
			float fTemp21 = fTemp20 + fTemp16;
			float fTemp22 = fTemp8 - 0.6f * fRec29[1];
			fVec10[IOTA0 & 2047] = fTemp22;
			fRec29[0] = fConst67 * fVec10[(IOTA0 - iConst66) & 2047] + fConst65 * fVec10[(IOTA0 - iConst63) & 2047];
			float fRec30 = 0.6f * fTemp22;
			float fTemp23 = fRec29[1] + fRec30 + fRec9[1];
			fVec11[IOTA0 & 16383] = fTemp23;
			float fTemp24 = fConst74 * fVec11[(IOTA0 - iConst73) & 16383] + fConst72 * fVec11[(IOTA0 - iConst70) & 16383] - fRec27[1];
			fRec27[0] = fRec27[1] + fConst18 * fTemp24;
			float fRec28 = fRec27[1] + fConst17 * fTemp24;
			float fTemp25 = fSlow11 * fRec28;
			float fTemp26 = fTemp25 + fTemp21 + fTemp12;
			float fTemp27 = fTemp3 - 0.6f * fRec33[1];
			fVec12[IOTA0 & 2047] = fTemp27;
			fRec33[0] = fConst81 * fVec12[(IOTA0 - iConst80) & 2047] + fConst79 * fVec12[(IOTA0 - iConst77) & 2047];
			float fRec34 = 0.6f * fTemp27;
			float fTemp28 = fRec33[1] + fRec34 + fRec8[1];
			fVec13[IOTA0 & 16383] = fTemp28;
			float fTemp29 = fConst88 * fVec13[(IOTA0 - iConst87) & 16383] + fConst86 * fVec13[(IOTA0 - iConst84) & 16383] - fRec31[1];
			fRec31[0] = fRec31[1] + fConst18 * fTemp29;
			float fRec32 = fRec31[1] + fConst17 * fTemp29;
			float fTemp30 = fSlow12 * fRec32;
			float fTemp31 = fTemp3 - 0.6f * fRec37[1];
			fVec14[IOTA0 & 1023] = fTemp31;
			fRec37[0] = fConst95 * fVec14[(IOTA0 - iConst94) & 1023] + fConst93 * fVec14[(IOTA0 - iConst91) & 1023];
			float fRec38 = 0.6f * fTemp31;
			float fTemp32 = fRec37[1] + fRec38 + fRec6[1];
			fVec15[IOTA0 & 16383] = fTemp32;
			float fTemp33 = fConst102 * fVec15[(IOTA0 - iConst101) & 16383] + fConst100 * fVec15[(IOTA0 - iConst98) & 16383] - fRec35[1];
			fRec35[0] = fRec35[1] + fConst18 * fTemp33;
			float fRec36 = fRec35[1] + fConst17 * fTemp33;
			float fTemp34 = fSlow13 * fRec36;
			float fTemp35 = fTemp3 - 0.6f * fRec41[1];
			fVec16[IOTA0 & 2047] = fTemp35;
			fRec41[0] = fConst109 * fVec16[(IOTA0 - iConst108) & 2047] + fConst107 * fVec16[(IOTA0 - iConst105) & 2047];
			float fRec42 = 0.6f * fTemp35;
			float fTemp36 = fRec41[1] + fRec42 + fRec10[1];
			fVec17[IOTA0 & 16383] = fTemp36;
			float fTemp37 = fConst116 * fVec17[(IOTA0 - iConst115) & 16383] + fConst114 * fVec17[(IOTA0 - iConst112) & 16383] - fRec39[1];
			fRec39[0] = fRec39[1] + fConst18 * fTemp37;
			float fRec40 = fRec39[1] + fConst17 * fTemp37;
			float fTemp38 = fSlow14 * fRec40;
			fRec3[0] = 0.35355338f * (fTemp38 + fTemp34 + fTemp30 + fTemp26 + fTemp7);
			fRec4[0] = 0.35355338f * (fTemp26 - (fTemp38 + fTemp7 + fTemp30 + fTemp34));
			float fTemp39 = fTemp12 + fTemp25;
			fRec5[0] = 0.35355338f * (fTemp30 + fTemp21 + fTemp7 - (fTemp38 + fTemp39 + fTemp34));
			fRec6[0] = 0.35355338f * (fTemp38 + fTemp21 + fTemp34 - (fTemp30 + fTemp39 + fTemp7));
			float fTemp40 = fTemp16 + fTemp25;
			float fTemp41 = fTemp20 + fTemp12;
			fRec7[0] = 0.35355338f * (fTemp34 + fTemp7 + fTemp41 - (fTemp38 + fTemp30 + fTemp40));
			fRec8[0] = 0.35355338f * (fTemp38 + fTemp30 + fTemp41 - (fTemp34 + fTemp7 + fTemp40));
			float fTemp42 = fTemp16 + fTemp12;
			float fTemp43 = fTemp20 + fTemp25;
			fRec9[0] = 0.35355338f * (fTemp38 + fTemp7 + fTemp43 - (fTemp34 + fTemp30 + fTemp42));
			fRec10[0] = 0.35355338f * (fTemp34 + fTemp30 + fTemp43 - (fTemp38 + fTemp7 + fTemp42));
			output0[i0] = FAUSTFLOAT(fTemp8 + fSlow15 * (fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0]) * fTemp2);
			output1[i0] = FAUSTFLOAT(fTemp3 + fSlow15 * (fRec4[0] + fRec6[0] + fRec8[0] + fRec10[0]) * fTemp2);
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			IOTA0 = IOTA0 + 1;
			fRec13[1] = fRec13[0];
			fRec11[1] = fRec11[0];
			fRec17[1] = fRec17[0];
			fRec15[1] = fRec15[0];
			fRec21[1] = fRec21[0];
			fRec19[1] = fRec19[0];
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
dsp* makeFr_tremverb()    { return new Fr_tremverb(); }

class Fc_squash2 : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst4;
	float fConst5;
	float fConst6;
	float fRec0[2];
	float fRec3[2];
	FAUSTFLOAT fHslider2;
 public:
	Fc_squash2() {}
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
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(9424.778f / fConst0, 1.5676547f)));
		fConst4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = fConst3 * fConst4;
		fConst6 = 2.0f * fConst5;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.18f);
		fHslider1 = FAUSTFLOAT(0.55f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec2[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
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
	virtual Fc_squash2* clone() {
		return new Fc_squash2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.18f), FAUSTFLOAT(0.03f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.00077f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Sustain", &fHslider1, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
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
		int iSlow1 = std::fabs(fSlow0) < 1.1920929e-07f;
		float fSlow2 = ((iSlow1) ? 0.0f : std::exp(-(fConst1 / ((iSlow1) ? 1.0f : fSlow0))));
		float fSlow3 = float(fHslider1);
		float fSlow4 = 3.858296f * std::pow(1e+01f, 0.05f * float(fHslider2));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec2[1]) ? fConst2 : fSlow2);
			fRec2[0] = fTemp1 * (1.0f - fTemp2) + fRec2[1] * fTemp2;
			float fTemp3 = 0.125f * (fTemp0 / std::pow(fRec2[0] + 0.02f, fSlow3));
			float fTemp4 = fTemp3 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst6 * fTemp4;
			float fRec1 = fConst4 * fTemp4;
			float fTemp5 = fTemp3 - fRec3[1];
			fRec3[0] = fRec3[1] + fConst6 * fTemp5;
			float fRec4 = fRec3[1] + fConst5 * fTemp5;
			float fTemp6 = fRec4 + 1.2589254f * fRec1;
			float fTemp7 = fSlow4 * float((fTemp6 > 0.0f) - (fTemp6 < 0.0f)) * (1.0f - std::exp(-0.3f * std::fabs(fTemp6)));
			output0[i0] = FAUSTFLOAT(fTemp7);
			output1[i0] = FAUSTFLOAT(fTemp7);
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFc_squash2()    { return new Fc_squash2(); }

class Fc_opto2 : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
 public:
	Fc_opto2() {}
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
		fConst1 = std::exp(-(2.857143f / fConst0));
		fConst2 = std::exp(-(5e+01f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(28.0f);
		fHslider1 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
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
	virtual Fc_opto2* clone() {
		return new Fc_opto2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Peak", &fHslider0, FAUSTFLOAT(28.0f), FAUSTFLOAT(5.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.043f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 0.5f * std::pow(1e+01f, 0.05f * (float(fHslider1) + 6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? fConst2 : fConst1);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			float fTemp3 = fSlow1 * fTemp0 * std::pow(1e+01f, -0.0325f * std::max<float>(0.0f, fSlow0 + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec0[0]))));
			output0[i0] = FAUSTFLOAT(fTemp3);
			output1[i0] = FAUSTFLOAT(fTemp3);
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFc_opto2()    { return new Fc_opto2(); }

class Fc_bass : public dsp {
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
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fRec10[2];
	float fRec11[2];
	float fConst8;
	float fConst9;
	float fRec9[2];
	FAUSTFLOAT fHslider2;
 public:
	Fc_bass() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(816.8141f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 1.4142135f;
		fConst3 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst4 = 2.0f * fConst3;
		fConst5 = 2.0f * fConst1;
		fConst6 = std::exp(-(1e+01f / fConst0));
		fConst7 = std::exp(-(333.33334f / fConst0));
		fConst8 = std::exp(-(4.0f / fConst0));
		fConst9 = std::exp(-(5e+01f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(26.0f);
		fHslider1 = FAUSTFLOAT(4.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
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
			fRec0[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec10[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec11[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec9[l7] = 0.0f;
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
	virtual Fc_bass* clone() {
		return new Fc_bass();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Threshold", &fHslider0, FAUSTFLOAT(26.0f), FAUSTFLOAT(5.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.043f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Ratio", &fHslider1, FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.011f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 0.05f * (1.0f / float(fHslider1) + -1.0f);
		float fSlow2 = std::pow(1e+01f, 0.05f * (float(fHslider2) + 5.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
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
			float fTemp6 = fTemp0 - (1.4142135f * (fRec7 + fRec3) + fRec8 + fRec4);
			float fTemp7 = std::fabs(fTemp6);
			float fTemp8 = ((fTemp7 > fRec0[1]) ? fConst7 : fConst6);
			fRec0[0] = fTemp7 * (1.0f - fTemp8) + fRec0[1] * fTemp8;
			float fTemp9 = fRec8 - (fConst2 * fRec10[1] + fRec11[1]);
			fRec10[0] = fRec10[1] + fConst4 * fTemp9;
			float fTemp10 = fRec10[1] + fConst3 * fTemp9;
			fRec11[0] = fRec11[1] + fConst5 * fTemp10;
			float fRec12 = fRec11[1] + fConst1 * fTemp10;
			float fTemp11 = std::fabs(fRec12);
			float fTemp12 = ((fTemp11 > fRec9[1]) ? fConst9 : fConst8);
			fRec9[0] = fTemp11 * (1.0f - fTemp12) + fRec9[1] * fTemp12;
			float fTemp13 = fSlow2 * (fRec12 * std::pow(1e+01f, fSlow1 * std::max<float>(0.0f, fSlow0 + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec9[0])))) + fTemp6 * std::pow(1e+01f, fSlow1 * std::max<float>(0.0f, fSlow0 + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec0[0])))));
			output0[i0] = FAUSTFLOAT(fTemp13);
			output1[i0] = FAUSTFLOAT(fTemp13);
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFc_bass()    { return new Fc_bass(); }

class Fc_blend : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
 public:
	Fc_blend() {}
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
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.09f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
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
	virtual Fc_blend* clone() {
		return new Fc_blend();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.09f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00058f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Blend", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow4 = 0.175f * fSlow3;
		float fSlow5 = 0.5f * (1.0f - fSlow3);
		float fSlow6 = std::pow(1e+01f, 0.05f * float(fHslider2));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? fConst2 : fSlow2);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			float fTemp3 = fSlow6 * fTemp0 * (fSlow5 + fSlow4 / (fRec0[0] + 0.015f));
			output0[i0] = FAUSTFLOAT(fTemp3);
			output1[i0] = FAUSTFLOAT(fTemp3);
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFc_blend()    { return new Fc_blend(); }

class Fc_gate2 : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fRec1[2];
 public:
	Fc_gate2() {}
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
		fConst2 = std::exp(-(2e+03f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.1f);
		fHslider1 = FAUSTFLOAT(0.015f);
		fHslider2 = FAUSTFLOAT(3.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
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
	virtual Fc_gate2* clone() {
		return new Fc_gate2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Hold", &fHslider0, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.00079f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Threshold", &fHslider1, FAUSTFLOAT(0.015f), FAUSTFLOAT(0.001f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.000199f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Hardness", &fHslider2, FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.007f));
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
		float fSlow3 = 1.0f / float(fHslider1);
		float fSlow4 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? fConst2 : fSlow2);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			float fTemp3 = std::min<float>(1.0f, std::pow(fSlow3 * fRec0[0], fSlow4));
			fVec0[0] = fTemp3;
			fRec1[0] = 0.985f * (fRec1[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp3));
			float fTemp4 = 0.5f * fTemp0 * (fRec1[0] + fTemp3);
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			fRec0[1] = fRec0[0];
			fVec0[1] = fVec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFc_gate2()    { return new Fc_gate2(); }

class Fc_swellgate : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	float fConst3;
	float fConst4;
	float fRec2[2];
	float fConst5;
	FAUSTFLOAT fHslider1;
	float fConst6;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
 public:
	Fc_swellgate() {}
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
		fConst1 = std::exp(-(5.0f / fConst0));
		fConst2 = std::exp(-(12.5f / fConst0));
		fConst3 = std::exp(-(33.333332f / fConst0));
		fConst4 = std::exp(-(1e+03f / fConst0));
		fConst5 = std::exp(-(2.5e+02f / fConst0));
		fConst6 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.6f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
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
	virtual Fc_swellgate* clone() {
		return new Fc_swellgate();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Sensitivity", &fHslider0, FAUSTFLOAT(1.6f), FAUSTFLOAT(1.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00295f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.03f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00197f));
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
		float fSlow1 = float(fHslider1);
		int iSlow2 = std::fabs(fSlow1) < 1.1920929e-07f;
		float fSlow3 = ((iSlow2) ? 0.0f : std::exp(-(fConst6 / ((iSlow2) ? 1.0f : fSlow1))));
		float fSlow4 = 0.5f * std::pow(1e+01f, 0.05f * (float(fHslider2) + 2.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec1[1]) ? fConst2 : fConst1);
			fRec1[0] = fTemp1 * (1.0f - fTemp2) + fRec1[1] * fTemp2;
			float fTemp3 = ((fTemp1 > fRec2[1]) ? fConst4 : fConst3);
			fRec2[0] = fTemp1 * (1.0f - fTemp3) + fRec2[1] * fTemp3;
			float fTemp4 = float(1 - (fRec2[0] > (fSlow0 * fRec1[0] + 0.004f)));
			float fTemp5 = ((fTemp4 > fRec0[1]) ? fSlow3 : fConst5);
			fRec0[0] = fTemp4 * (1.0f - fTemp5) + fRec0[1] * fTemp5;
			float fTemp6 = fSlow4 * fTemp0 * fRec0[0];
			output0[i0] = FAUSTFLOAT(fTemp6);
			output1[i0] = FAUSTFLOAT(fTemp6);
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFc_swellgate()    { return new Fc_swellgate(); }
