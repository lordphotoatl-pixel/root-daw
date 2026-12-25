namespace gx_hfb {

// generated from file '../src/plugins/hfb.dsp' by dsp2cc:
// Code generated with Faust (https://faust.grame.fr)


namespace pluginlib {
namespace hfb {

class Dsp: public PluginDef {
private:
	int fSampleRate;
	FAUSTFLOAT fVslider0;
	double fRec0[2];
	double fConst0;
	double fConst2;
	double fConst3;
	FAUSTFLOAT fVslider1;
	double fRec1[2];
	double fConst5;
	double fConst6;
	double fConst7;
	double fConst8;
	double fConst9;
	double fConst10;
	double fConst11;
	double fRec2[3];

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
	id = "hfb";
	name = N_("HF Brightener");
	groups = 0;
	description = N_("High Frequency Brightener"); // description (tooltip)
	category = N_("Tone Control");       // category
	shortname = N_("HF Brighten");     // shortname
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
	for (int l0 = 0; l0 < 2; l0 = l0 + 1) fRec0[l0] = 0.0;
	for (int l1 = 0; l1 < 2; l1 = l1 + 1) fRec1[l1] = 0.0;
	for (int l2 = 0; l2 < 3; l2 = l2 + 1) fRec2[l2] = 0.0;
}

void Dsp::clear_state_f_static(PluginDef *p)
{
	static_cast<Dsp*>(p)->clear_state_f();
}

inline void Dsp::init(unsigned int sample_rate)
{
	fSampleRate = sample_rate;
	fConst0 = std::min<double>(1.92e+05, std::max<double>(1.0, double(fSampleRate)));
	double fConst1 = 1.17023754306854e-09 * fConst0;
	fConst2 = -6.50608604711861e-08 - fConst1;
	fConst3 = 1.18275520407517e-09 * fConst0;
	double fConst4 = 2.36551040815034e-10 * fConst0;
	fConst5 = fConst4 + 1.32257544516629e-08;
	fConst6 = mydsp_faustpower2_f(fConst0);
	fConst7 = 1.06027340359031e-06 * fConst0;
	fConst8 = fConst3 + 6.61287722583147e-08;
	fConst9 = fConst4 + -1.32257544516629e-08;
	fConst10 = 6.50608604711861e-08 - fConst1;
	fConst11 = fConst3 + -6.61287722583147e-08;
	clear_state_f();
}

void Dsp::init_static(unsigned int sample_rate, PluginDef *p)
{
	static_cast<Dsp*>(p)->init(sample_rate);
}

inline void Dsp::compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0)
{
	double fSlow0 = 0.007000000000000006 * double(fVslider0);
	double fSlow1 = 0.007000000000000006 * (1.0 - double(fVslider1));
	for (int i0 = 0; i0 < count; i0 = i0 + 1) {
		fRec0[0] = fSlow0 + 0.993 * fRec0[1];
		double fTemp0 = fConst2 * fRec0[0];
		fRec1[0] = fSlow1 + 0.993 * fRec1[1];
		double fTemp1 = fConst5 * fRec1[0];
		double fTemp2 = fConst6 * (fRec0[0] * (5.12666523663255e-23 * fRec0[0] + -1.59041010538546e-09) - 3.18082021077091e-10 * fRec1[0]);
		fRec2[0] = double(input0[i0]) - (fRec2[1] * (fConst6 * (fRec0[0] * (2.34047508613708e-09 * fRec0[0] + -2.36551040815034e-09) - 4.73102081630068e-10 * fRec1[0]) + 8.81716963444196e-05) + fRec2[2] * (fConst0 * (fRec0[0] * (fConst11 + fConst10 * fRec0[0]) + fConst9 * fRec1[0] + -7.88503469383447e-07) + 4.40858481722098e-05)) / (fConst0 * (fRec0[0] * (fConst8 + fTemp0) + fTemp1 + 7.88503469383447e-07) + 4.40858481722098e-05);
		output0[i0] = FAUSTFLOAT((fRec2[0] * (fTemp2 - fConst7) + fConst6 * fRec2[1] * (6.36164042154183e-10 * fRec1[0] + fRec0[0] * (3.18082021077092e-09 - 1.02533304732651e-22 * fRec0[0])) + fRec2[2] * (fConst7 + fTemp2)) / (fConst0 * (fTemp1 + fRec0[0] * (fConst3 + fTemp0 + 6.61287722583147e-08) + 7.88503469383447e-07) + 4.40858481722098e-05));
		fRec0[1] = fRec0[0];
		fRec1[1] = fRec1[0];
		fRec2[2] = fRec2[1];
		fRec2[1] = fRec2[0];
	}
}

void Dsp::compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0, PluginDef *p)
{
	static_cast<Dsp*>(p)->compute(count, input0, output0);
}

int Dsp::register_par(const ParamReg& reg)
{
	reg.registerFloatVar("hfb.Intensity",N_("Intensity"),"S","",&fVslider0, 0.5, 0.0, 1.0, 0.01, 0);
	reg.registerFloatVar("hfb.Volume",N_("Volume"),"S","",&fVslider1, 0.5, 0.0, 1.0, 0.01, 0);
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

} // end namespace hfb
} // end namespace pluginlib

} // gx_hfb
