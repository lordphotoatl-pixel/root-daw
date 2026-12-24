namespace gx_compressor {

// generated from file '../src/faust/compressor.dsp' by dsp2cc:
// Code generated with Faust (https://faust.grame.fr)


namespace compressor {

class Dsp: public PluginDef {
private:
	int fSampleRate;
	double fConst1;
	FAUSTFLOAT fEntry0;
	double fConst2;
	double fConst3;
	double fRec4[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	double fRec3[2];
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT fEntry2;
	double fRec0[2];
	int iRec1[2];
	double fRec2[2];
	FAUSTFLOAT fVbargraph0;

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
	id = "compressor";
	name = N_("Compressor");
	groups = 0;
	description = ""; // description (tooltip)
	category = N_("Guitar Effects");       // category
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
	for (int l0 = 0; l0 < 2; l0 = l0 + 1) fRec4[l0] = 0.0;
	for (int l1 = 0; l1 < 2; l1 = l1 + 1) fRec3[l1] = 0.0;
	for (int l2 = 0; l2 < 2; l2 = l2 + 1) fRec0[l2] = 0.0;
	for (int l3 = 0; l3 < 2; l3 = l3 + 1) iRec1[l3] = 0;
	for (int l4 = 0; l4 < 2; l4 = l4 + 1) fRec2[l4] = 0.0;
}

void Dsp::clear_state_f_static(PluginDef *p)
{
	static_cast<Dsp*>(p)->clear_state_f();
}

inline void Dsp::init(unsigned int sample_rate)
{
	fSampleRate = sample_rate;
	double fConst0 = std::min<double>(1.92e+05, std::max<double>(1.0, double(fSampleRate)));
	fConst1 = 1.0 / fConst0;
	fConst2 = std::exp(-(1e+01 / fConst0));
	fConst3 = 1.0 - fConst2;
	clear_state_f();
}

void Dsp::init_static(unsigned int sample_rate, PluginDef *p)
{
	static_cast<Dsp*>(p)->init(sample_rate);
}

inline void Dsp::compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0)
{
	double fSlow0 = double(fEntry0);
	double fSlow1 = std::exp(-(fConst1 / std::max<double>(fConst1, double(fHslider0))));
	double fSlow2 = std::exp(-(fConst1 / std::max<double>(fConst1, double(fHslider1))));
	double fSlow3 = double(fEntry1);
	double fSlow4 = 1.0 / (fSlow3 + 0.001);
	double fSlow5 = 1.0 - double(fEntry2);
	for (int i0 = 0; i0 < count; i0 = i0 + 1) {
		int iTemp0 = iRec1[1] < 2048;
		double fTemp1 = double(input0[i0]);
		fRec4[0] = fConst2 * fRec4[1] + fConst3 * std::fabs(fTemp1 + 1e-20);
		double fTemp2 = fSlow2 * double(fRec3[1] < fRec4[0]) + fSlow1 * double(fRec3[1] >= fRec4[0]);
		fRec3[0] = fRec3[1] * fTemp2 + fRec4[0] * (1.0 - fTemp2);
		double fTemp3 = std::max<double>(0.0, fSlow3 + (2e+01 * std::log10(std::max<double>(2.2250738585072014e-308, fRec3[0])) - fSlow0));
		double fTemp4 = std::min<double>(1.0, std::max<double>(0.0, fSlow4 * fTemp3));
		double fTemp5 = fSlow5 * (fTemp3 * fTemp4 / (1.0 - fSlow5 * fTemp4));
		double fTemp6 = std::max<double>(fConst1, std::fabs(fTemp5));
		fRec0[0] = ((iTemp0) ? std::max<double>(fRec0[1], fTemp6) : fTemp6);
		iRec1[0] = ((iTemp0) ? iRec1[1] + 1 : 1);
		fRec2[0] = ((iTemp0) ? fRec2[1] : fRec0[1]);
		fVbargraph0 = FAUSTFLOAT(fRec2[0]);
		output0[i0] = FAUSTFLOAT(fTemp1 * std::pow(1e+01, 0.05 * fTemp5));
		fRec4[1] = fRec4[0];
		fRec3[1] = fRec3[0];
		fRec0[1] = fRec0[0];
		iRec1[1] = iRec1[0];
		fRec2[1] = fRec2[0];
	}
}

void Dsp::compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0, PluginDef *p)
{
	static_cast<Dsp*>(p)->compute(count, input0, output0);
}

int Dsp::register_par(const ParamReg& reg)
{
	reg.registerFloatVar("compressor.attack",N_("Attack"),"S","",&fHslider1, 0.002, 0.0, 1.0, 0.001, 0);
	reg.registerFloatVar("compressor.knee",N_("Knee"),"S","",&fEntry1, 3.0, 0.0, 2e+01, 0.1, 0);
	reg.registerFloatVar("compressor.ratio",N_("Ratio"),"S","",&fEntry2, 2.0, 1.0, 2e+01, 0.1, 0);
	reg.registerFloatVar("compressor.release",N_("Release"),"S","",&fHslider0, 0.5, 0.0, 1e+01, 0.01, 0);
	reg.registerFloatVar("compressor.threshold",N_("Threshold"),"S","",&fEntry0, -2e+01, -96.0, 1e+01, 0.1, 0);
	reg.registerFloatVar("compressor.v1","","SOLN","",&fVbargraph0, 0, 0.0, 4e+01, 0, 0);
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

} // end namespace compressor

} // gx_compressor
