namespace gx_flanger_gx {

// generated from file '../src/plugins/flanger_gx.dsp' by dsp2cc:
// Code generated with Faust (https://faust.grame.fr)


namespace pluginlib {
namespace flanger_gx {

class Dsp: public PluginDef {
private:
	int fSampleRate;
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	double fConst0;
	double fConst1;
	double fRec2[2];
	double fRec3[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	double fConst2;
	int IOTA0;
	double fVec1[2048];
	double fVec2[2048];
	double fRec1[2];
	FAUSTFLOAT fHslider5;
	double fVec3[4096];
	double fRec0[2];

	void clear_state_f();
	int load_ui_f(const UiBuilder& b, int form);
	static const char *glade_def;
	void init(unsigned int sample_rate);
	void compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0);
	int register_par(const ParamReg& reg);

	static void clear_state_f_static(PluginDef*);
	static int load_ui_f_static(const UiBuilder& b, int form);
	static void init_static(unsigned int sample_rate, PluginDef*);
	static void compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0, PluginDef*);
	static int register_params_static(const ParamReg& reg);
	static void del_instance(PluginDef *p);
public:
	Dsp();
	~Dsp();
};



Dsp::Dsp()
	: PluginDef() {
	version = PLUGINDEF_VERSION;
	flags = 0;
	id = "flanger_mono_gx";
	name = N_("Flanger GX");
	groups = 0;
	description = ""; // description (tooltip)
	category = N_("Modulation");       // category
	shortname = "";     // shortname
	mono_audio = compute_static;
	stereo_audio = 0;
	set_samplerate = init_static;
	activate_plugin = 0;
	register_params = register_params_static;
	load_ui = 0;
	clear_state = clear_state_f_static;
	delete_instance = del_instance;
}

Dsp::~Dsp() {
}

inline void Dsp::clear_state_f()
{
	for (int l0 = 0; l0 < 2; l0 = l0 + 1) iVec0[l0] = 0;
	for (int l1 = 0; l1 < 2; l1 = l1 + 1) fRec2[l1] = 0.0;
	for (int l2 = 0; l2 < 2; l2 = l2 + 1) fRec3[l2] = 0.0;
	for (int l3 = 0; l3 < 2048; l3 = l3 + 1) fVec1[l3] = 0.0;
	for (int l4 = 0; l4 < 2048; l4 = l4 + 1) fVec2[l4] = 0.0;
	for (int l5 = 0; l5 < 2; l5 = l5 + 1) fRec1[l5] = 0.0;
	for (int l6 = 0; l6 < 4096; l6 = l6 + 1) fVec3[l6] = 0.0;
	for (int l7 = 0; l7 < 2; l7 = l7 + 1) fRec0[l7] = 0.0;
}

void Dsp::clear_state_f_static(PluginDef *p)
{
	static_cast<Dsp*>(p)->clear_state_f();
}

inline void Dsp::init(unsigned int sample_rate)
{
	fSampleRate = sample_rate;
	fConst0 = std::min<double>(1.92e+05, std::max<double>(1.0, double(fSampleRate)));
	fConst1 = 6.283185307179586 / fConst0;
	fConst2 = 0.5 * fConst0;
	IOTA0 = 0;
	clear_state_f();
}

void Dsp::init_static(unsigned int sample_rate, PluginDef *p)
{
	static_cast<Dsp*>(p)->init(sample_rate);
}

inline void Dsp::compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0)
{
	double fSlow0 = double(fHslider0);
	double fSlow1 = 0.3333333333333333 * double(fHslider1) * (std::fabs(fSlow0) + 2.0);
	double fSlow2 = fConst1 * double(fHslider2);
	double fSlow3 = std::cos(fSlow2);
	double fSlow4 = std::sin(fSlow2);
	double fSlow5 = 0.0005 * double(fHslider3);
	double fSlow6 = 0.001 * double(fHslider4);
	double fSlow7 = double(fHslider5);
	double fSlow8 = 0.01 * fSlow7 * std::min<double>(1.0, fSlow0 + 1.0);
	double fSlow9 = 2.0 - fSlow8;
	double fSlow10 = 0.01 * fSlow7 * std::min<double>(1.0, 1.0 - fSlow0);
	double fSlow11 = 2.0 - fSlow10;
	for (int i0 = 0; i0 < count; i0 = i0 + 1) {
		iVec0[0] = 1;
		fRec2[0] = fSlow4 * fRec3[1] + fSlow3 * fRec2[1];
		fRec3[0] = double(1 - iVec0[1]) + fSlow3 * fRec3[1] - fSlow4 * fRec2[1];
		double fTemp0 = fSlow6 + fSlow5 * (fRec2[0] + 1.0);
		double fTemp1 = fConst2 * fTemp0;
		double fTemp2 = std::floor(fTemp1);
		double fTemp3 = fTemp2 + (1.0 - fTemp1);
		double fTemp4 = double(input0[i0]);
		fVec1[IOTA0 & 2047] = fTemp4;
		int iTemp5 = int(fTemp1);
		int iTemp6 = std::min<int>(1025, std::max<int>(0, iTemp5));
		int iTemp7 = std::min<int>(1025, std::max<int>(0, iTemp5 + 1));
		double fTemp8 = fTemp1 - fTemp2;
		double fTemp9 = fTemp8 * fVec1[(IOTA0 - iTemp7) & 2047] + fSlow1 * fRec1[1] + fVec1[(IOTA0 - iTemp6) & 2047] * fTemp3;
		fVec2[IOTA0 & 2047] = fTemp9;
		fRec1[0] = fTemp3 * fVec2[(IOTA0 - iTemp6) & 2047] + fTemp8 * fVec2[(IOTA0 - iTemp7) & 2047];
		double fTemp10 = fSlow9 * fTemp4 + fSlow8 * fRec1[0];
		double fTemp11 = fTemp10 - fSlow1 * fRec0[1];
		fVec3[IOTA0 & 4095] = fTemp11;
		double fTemp12 = fConst0 * fTemp0;
		int iTemp13 = int(fTemp12);
		double fTemp14 = std::floor(fTemp12);
		fRec0[0] = fVec3[(IOTA0 - std::min<int>(2049, std::max<int>(0, iTemp13))) & 4095] * (fTemp14 + (1.0 - fTemp12)) + (fTemp12 - fTemp14) * fVec3[(IOTA0 - std::min<int>(2049, std::max<int>(0, iTemp13 + 1))) & 4095];
		output0[i0] = FAUSTFLOAT(0.25 * (fSlow11 * fTemp10 + fSlow10 * fRec0[0]));
		iVec0[1] = iVec0[0];
		fRec2[1] = fRec2[0];
		fRec3[1] = fRec3[0];
		IOTA0 = IOTA0 + 1;
		fRec1[1] = fRec1[0];
		fRec0[1] = fRec0[0];
	}
}

void Dsp::compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0, PluginDef *p)
{
	static_cast<Dsp*>(p)->compute(count, input0, output0);
}

int Dsp::register_par(const ParamReg& reg)
{
	reg.registerFloatVar("flanger_mono_gx.depth",N_("Depth"),"S","",&fHslider4, 0.5, 0.0, 5.0, 0.01, 0);
	reg.registerFloatVar("flanger_mono_gx.feedback",N_("Feedback"),"S","",&fHslider1, -0.707, -0.99, 0.99, 0.01, 0);
	reg.registerFloatVar("flanger_mono_gx.freq",N_("Speed"),"SL","",&fHslider2, 0.2, 0.05, 1e+01, 1.06, 0);
	reg.registerFloatVar("flanger_mono_gx.mix",N_("Mix"),"S","",&fHslider0, 0.0, -1.0, 1.0, 0.1, 0);
	reg.registerFloatVar("flanger_mono_gx.wet",N_("Wet"),"S","",&fHslider5, 1e+02, 0.0, 1e+02, 1.0, 0);
	reg.registerFloatVar("flanger_mono_gx.width",N_("Width"),"S","",&fHslider3, 5.0, 0.0, 1e+01, 0.01, 0);
	return 0;
}

int Dsp::register_params_static(const ParamReg& reg)
{
	return static_cast<Dsp*>(reg.plugin)->register_par(reg);
}





PluginDef *plugin() {
	return new Dsp();
}

void Dsp::del_instance(PluginDef *p)
{
	delete static_cast<Dsp*>(p);
}

} // end namespace flanger_gx
} // end namespace pluginlib

} // gx_flanger_gx
