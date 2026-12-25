namespace gx_bitdowner {

// generated from file '../src/faust/bitdowner.dsp' by dsp2cc:
// Code generated with Faust (https://faust.grame.fr)


namespace bitdowner {

class Dsp: public PluginDef {
private:
	int fSampleRate;
	FAUSTFLOAT fVslider0;
	FAUSTFLOAT fVslider1;
	double fRec0[2];
	FAUSTFLOAT fVslider2;
	int iRec2[2];
	double fRec1[2];
	FAUSTFLOAT fVslider3;
	double fRec3[2];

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
	id = "bitdowner";
	name = N_("BitDowner");
	groups = 0;
	description = ""; // description (tooltip)
	category = N_("Distortion");       // category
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
	for (int l0 = 0; l0 < 2; l0 = l0 + 1) fRec0[l0] = 0.0;
	for (int l1 = 0; l1 < 2; l1 = l1 + 1) iRec2[l1] = 0;
	for (int l2 = 0; l2 < 2; l2 = l2 + 1) fRec1[l2] = 0.0;
	for (int l3 = 0; l3 < 2; l3 = l3 + 1) fRec3[l3] = 0.0;
}

void Dsp::clear_state_f_static(PluginDef *p)
{
	static_cast<Dsp*>(p)->clear_state_f();
}

inline void Dsp::init(unsigned int sample_rate)
{
	fSampleRate = sample_rate;
	clear_state_f();
}

void Dsp::init_static(unsigned int sample_rate, PluginDef *p)
{
	static_cast<Dsp*>(p)->init(sample_rate);
}

inline void Dsp::compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0)
{
	int iSlow0 = int(double(fVslider0));
	int iSlow1 = iSlow0 > 1;
	double fSlow2 = 0.0010000000000000009 * std::pow(1e+01, 0.05 * double(fVslider1));
	double fSlow3 = std::pow(2.0, double(fVslider2) + -1.0);
	double fSlow4 = 1.0 / fSlow3;
	int iSlow5 = iSlow0 + -1;
	double fSlow6 = 0.0010000000000000009 * std::pow(1e+01, 0.05 * double(fVslider3));
	for (int i0 = 0; i0 < count; i0 = i0 + 1) {
		fRec0[0] = fSlow2 + 0.999 * fRec0[1];
		double fTemp0 = fSlow4 * std::floor(fSlow3 * double(input0[i0]) * fRec0[0]);
		double fTemp1 = ((fTemp0 > 1.0) ? 1.0 : ((fTemp0 < -1.0) ? -1.0 : fTemp0));
		iRec2[0] = ((iRec2[1] < iSlow5) ? iRec2[1] + 1 : 0);
		fRec1[0] = ((iRec2[0] == 0) ? fTemp1 : fRec1[1]);
		fRec3[0] = fSlow6 + 0.999 * fRec3[1];
		output0[i0] = FAUSTFLOAT(fRec3[0] * ((iSlow1) ? fRec1[0] : fTemp1));
		fRec0[1] = fRec0[0];
		iRec2[1] = iRec2[0];
		fRec1[1] = fRec1[0];
		fRec3[1] = fRec3[0];
	}
}

void Dsp::compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0, PluginDef *p)
{
	static_cast<Dsp*>(p)->compute(count, input0, output0);
}

int Dsp::register_par(const ParamReg& reg)
{
	reg.registerFloatVar("bitdowner.bit_down",N_("Bit Down"),"S","",&fVslider2, 16.0, 1.0, 16.0, 0.1, 0);
	reg.registerFloatVar("bitdowner.downsampling",N_("Smpl Down"),"S",N_("Downsampling (samples to skip ba.count)"),&fVslider0, 1.0, 1.0, 2e+02, 1.0, 0);
	reg.registerFloatVar("bitdowner.input_gain",N_("Input"),"S",N_("Gain (dB)"),&fVslider1, 0.0, -4e+01, 4e+01, 0.1, 0);
	reg.registerFloatVar("bitdowner.volume",N_("Volume"),"S",N_("Volume (dB)"),&fVslider3, 0.0, -9e+01, 12.0, 0.1, 0);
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

} // end namespace bitdowner

} // gx_bitdowner
