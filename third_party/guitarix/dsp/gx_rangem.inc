namespace gx_rangem {

// generated from file '../src/plugins/rangem.dsp' by dsp2cc:
// Code generated with Faust (https://faust.grame.fr)


namespace pluginlib {
namespace rangem {

class Dsp: public PluginDef {
private:
	int fSampleRate;
	FAUSTFLOAT fVslider0;
	double fRec0[2];
	double fConst2;
	double fConst4;
	double fConst6;
	double fConst8;
	double fConst9;
	double fConst10;
	double fConst11;
	double fConst12;
	double fConst14;
	double fConst16;
	double fConst18;
	double fConst19;
	double fConst20;
	double fConst21;
	FAUSTFLOAT fVslider1;
	double fRec1[4];
	double fConst22;
	double fConst24;
	double fConst25;
	double fConst26;
	double fConst27;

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
	id = "rangem";
	name = N_("Rangemaster");
	groups = 0;
	description = N_("High Frequency Booster"); // description (tooltip)
	category = N_("Tone Control");       // category
	shortname = N_("Rangemaster");     // shortname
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
	for (int l1 = 0; l1 < 4; l1 = l1 + 1) fRec1[l1] = 0.0;
}

void Dsp::clear_state_f_static(PluginDef *p)
{
	static_cast<Dsp*>(p)->clear_state_f();
}

inline void Dsp::init(unsigned int sample_rate)
{
	fSampleRate = sample_rate;
	double fConst0 = std::min<double>(1.92e+05, std::max<double>(1.0, double(fSampleRate)));
	double fConst1 = 9.6103977657166e-17 * fConst0;
	fConst2 = fConst0 * (fConst0 * (-1.29828683375003e-11 - fConst1) + -3.77055394062117e-11) + -6.47756445986258e-23;
	double fConst3 = 6.03049472237275e-17 * fConst0;
	fConst4 = fConst0 * (fConst0 * (1.26333088694976e-11 - fConst3) + 1.95791953523286e-11);
	double fConst5 = 4.37071753217797e-15 * fConst0;
	fConst6 = fConst0 * (fConst0 * (fConst5 + 2.23510911173716e-10) + 1.20972656728663e-08);
	double fConst7 = 8.31466608544754e-13 * fConst0;
	fConst8 = 2.24531902904193e-12 - fConst7;
	fConst9 = 8.32852386225662e-13 * fConst0;
	fConst10 = fConst0 * (fConst0 * (fConst1 + -1.29828683375003e-11) + 3.77055394062117e-11) + -6.47756445986258e-23;
	fConst11 = fConst0 * (fConst0 * (fConst3 + 1.26333088694976e-11) + -1.95791953523286e-11);
	fConst12 = fConst0 * (fConst0 * (2.23510911173716e-10 - fConst5) + -1.20972656728663e-08);
	double fConst13 = 2.88311932971498e-16 * fConst0;
	fConst14 = fConst0 * (fConst0 * (1.29828683375003e-11 - fConst13) + 3.77055394062117e-11) + -1.94326933795877e-22;
	double fConst15 = 1.80914841671183e-16 * fConst0;
	fConst16 = fConst0 * (fConst0 * (-1.26333088694976e-11 - fConst15) + -1.95791953523286e-11);
	double fConst17 = 1.31121525965339e-14 * fConst0;
	fConst18 = fConst0 * (fConst0 * (fConst17 + -2.23510911173716e-10) + -1.20972656728663e-08);
	fConst19 = fConst0 * (fConst0 * (fConst13 + 1.29828683375003e-11) + -3.77055394062117e-11) + -1.94326933795877e-22;
	fConst20 = fConst0 * (fConst0 * (fConst15 + -1.26333088694976e-11) + 1.95791953523286e-11);
	fConst21 = fConst0 * (fConst0 * (-2.23510911173716e-10 - fConst17) + 1.20972656728663e-08);
	fConst22 = 2.49855715867699e-12 * fConst0;
	double fConst23 = 2.49439982563426e-12 * fConst0;
	fConst24 = fConst23 + -2.24531902904193e-12;
	fConst25 = -2.24531902904193e-12 - fConst23;
	fConst26 = fConst7 + 2.24531902904193e-12;
	fConst27 = mydsp_faustpower2_f(fConst0);
	clear_state_f();
}

void Dsp::init_static(unsigned int sample_rate, PluginDef *p)
{
	static_cast<Dsp*>(p)->init(sample_rate);
}

inline void Dsp::compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0)
{
	double fSlow0 = 0.007000000000000006 * (1.0 - double(fVslider0));
	double fSlow1 = 0.01 * double(fVslider1);
	double fSlow2 = 1.0 - fSlow1;
	for (int i0 = 0; i0 < count; i0 = i0 + 1) {
		fRec0[0] = fSlow0 + 0.993 * fRec0[1];
		double fTemp0 = fConst6 + fRec0[0] * (fConst4 + fConst2 * fRec0[0] + 3.36357739377656e-23) + 4.663130715952e-08;
		double fTemp1 = double(input0[i0]);
		fRec1[0] = fSlow1 * fTemp1 - (fRec1[1] * (fConst21 + fRec0[0] * (fConst20 + fConst19 * fRec0[0] + 1.00907321813297e-22) + 1.3989392147856e-07) + fRec1[2] * (fConst18 + fRec0[0] * (fConst16 + fConst14 * fRec0[0] + 1.00907321813297e-22) + 1.3989392147856e-07) + fRec1[3] * (fConst12 + fRec0[0] * (fConst11 + fConst10 * fRec0[0] + 3.36357739377656e-23) + 4.663130715952e-08)) / fTemp0;
		output0[i0] = FAUSTFLOAT(fSlow2 * fTemp1 + fConst27 * ((fRec1[0] * (fConst26 * fRec0[0] + -2.24906122742367e-12 - fConst9) + fRec1[1] * (fConst22 + fConst25 * fRec0[0] + 2.24906122742367e-12) + fRec1[2] * (fConst24 * fRec0[0] + 2.24906122742367e-12 - fConst22) + fRec1[3] * (fConst9 + fConst8 * fRec0[0] + -2.24906122742367e-12)) / fTemp0));
		fRec0[1] = fRec0[0];
		for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
			fRec1[j0] = fRec1[j0 - 1];
		}
	}
}

void Dsp::compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0, PluginDef *p)
{
	static_cast<Dsp*>(p)->compute(count, input0, output0);
}

int Dsp::register_par(const ParamReg& reg)
{
	reg.registerFloatVar("rangem.Boost",N_("Boost"),"S","",&fVslider0, 0.5, 0.0, 1.0, 0.01, 0);
	reg.registerFloatVar("rangem.wet_dry",N_("wet/dry"),"S",N_("percentage of processed signal in output signal"),&fVslider1, 1e+02, 0.0, 1e+02, 1.0, 0);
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

} // end namespace rangem
} // end namespace pluginlib

} // gx_rangem
