namespace gx_buffb {

// generated from file '../src/plugins/buffb.dsp' by dsp2cc:
// Code generated with Faust (https://faust.grame.fr)


namespace pluginlib {
namespace buffb {

class Dsp: public PluginDef {
private:
	int fSampleRate;
	FAUSTFLOAT fVslider0;
	double fRec0[2];
	double fConst0;
	double fConst2;
	double fConst4;
	double fConst6;
	double fConst8;
	double fConst9;
	double fConst10;
	double fConst12;
	double fConst13;
	double fConst14;
	double fConst15;
	double fConst16;
	double fConst17;
	double fConst18;
	double fConst20;
	double fConst22;
	double fConst24;
	double fConst25;
	double fConst26;
	double fConst27;
	double fConst28;
	double fConst29;
	double fRec1[5];
	double fConst30;
	double fConst32;
	double fConst33;
	double fConst34;
	double fConst35;
	double fConst36;
	double fConst37;
	FAUSTFLOAT fVslider1;
	double fRec2[2];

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
	id = "buffb";
	name = N_("Buffer Booster");
	groups = 0;
	description = N_("Buffer Booster"); // description (tooltip)
	category = N_("Tone Control");       // category
	shortname = N_("Buffer Boost");     // shortname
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
	for (int l1 = 0; l1 < 5; l1 = l1 + 1) fRec1[l1] = 0.0;
	for (int l2 = 0; l2 < 2; l2 = l2 + 1) fRec2[l2] = 0.0;
}

void Dsp::clear_state_f_static(PluginDef *p)
{
	static_cast<Dsp*>(p)->clear_state_f();
}

inline void Dsp::init(unsigned int sample_rate)
{
	fSampleRate = sample_rate;
	fConst0 = std::min<double>(1.92e+05, std::max<double>(1.0, double(fSampleRate)));
	double fConst1 = 2.88228949502788e-20 * fConst0;
	fConst2 = fConst0 * (fConst0 * (-3.1353376203179e-14 - fConst1) + -9.57866164137552e-13) + -4.00199516463868e-12;
	double fConst3 = 3.01067992749548e-20 * fConst0;
	fConst4 = fConst0 * (fConst0 * (fConst3 + 3.28941142776728e-14) + 4.37053187936949e-12);
	double fConst5 = 6.84245438067155e-19 * fConst0;
	fConst6 = fConst0 * (fConst5 + 7.47593506310745e-13);
	double fConst7 = 2.84995035519639e-20 * fConst0;
	fConst8 = 6.45077038297955e-16 - fConst7;
	fConst9 = 2.97690025361778e-20 * fConst0;
	fConst10 = mydsp_faustpower3_f(fConst0);
	double fConst11 = 6.76568239458587e-19 * fConst0;
	fConst12 = mydsp_faustpower2_f(fConst0);
	fConst13 = fConst12 * (-6.87046313489645e-12 - fConst11);
	fConst14 = fConst4 + 2.10094331121784e-11;
	fConst15 = fConst6 + 9.93302699856702e-11;
	fConst16 = fConst0 * (fConst0 * (3.1353376203179e-14 - fConst1) + -9.57866164137552e-13) + 4.00199516463868e-12;
	fConst17 = fConst0 * (fConst0 * (fConst3 + -3.28941142776728e-14) + 4.37053187936949e-12) + -2.10094331121784e-11;
	fConst18 = fConst0 * (7.47593506310745e-13 - fConst5) + -9.93302699856702e-11;
	double fConst19 = 1.15291579801115e-19 * fConst0;
	fConst20 = fConst12 * (fConst19 + -6.27067524063581e-14) + 8.00399032927735e-12;
	double fConst21 = 1.20427197099819e-19 * fConst0;
	fConst22 = fConst12 * (6.57882285553455e-14 - fConst21) + -4.20188662243568e-11;
	double fConst23 = 1.36849087613431e-18 * fConst12;
	fConst24 = fConst23 + -1.9866053997134e-10;
	fConst25 = 1.9157323282751e-12 - 1.72937369701673e-19 * fConst12;
	fConst26 = 1.80640795649729e-19 * fConst12 + -8.74106375873897e-12;
	fConst27 = fConst12 * (fConst19 + 6.27067524063581e-14) + -8.00399032927735e-12;
	fConst28 = fConst12 * (-6.57882285553455e-14 - fConst21) + 4.20188662243568e-11;
	fConst29 = 1.9866053997134e-10 - fConst23;
	fConst30 = 1.19076010144711e-19 * fConst0;
	double fConst31 = 1.13998014207856e-19 * fConst0;
	fConst32 = fConst31 + -1.29015407659591e-15;
	fConst33 = fConst31 + 1.29015407659591e-15;
	fConst34 = -6.45077038297955e-16 - fConst7;
	fConst35 = fConst12 * (fConst11 + -6.87046313489645e-12);
	fConst36 = mydsp_faustpower4_f(fConst0);
	fConst37 = 1.37409262697929e-11 * fConst12;
	clear_state_f();
}

void Dsp::init_static(unsigned int sample_rate, PluginDef *p)
{
	static_cast<Dsp*>(p)->init(sample_rate);
}

inline void Dsp::compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0)
{
	double fSlow0 = 0.007000000000000006 * double(fVslider0);
	double fSlow1 = 0.007000000000000006 * double(fVslider1);
	for (int i0 = 0; i0 < count; i0 = i0 + 1) {
		fRec0[0] = fSlow0 + 0.993 * fRec0[1];
		double fTemp0 = fConst2 * fRec0[0];
		fRec1[0] = double(input0[i0]) - (fRec1[1] * (fConst0 * (fConst29 + fRec0[0] * (fConst28 + fConst27 * fRec0[0])) + 1.90994846474349e-09) + fRec1[2] * (fConst12 * (fRec0[0] * (fConst26 + fConst25 * fRec0[0]) + -1.49518701262149e-12) + 2.86492269711524e-09) + fRec1[3] * (fConst0 * (fConst24 + fRec0[0] * (fConst22 + fConst20 * fRec0[0])) + 1.90994846474349e-09) + fRec1[4] * (fConst0 * (fConst18 + fRec0[0] * (fConst17 + fConst16 * fRec0[0])) + 4.77487116185873e-10)) / (fConst0 * (fConst15 + fRec0[0] * (fConst14 + fTemp0)) + 4.77487116185873e-10);
		fRec2[0] = fSlow1 + 0.993 * fRec2[1];
		output0[i0] = FAUSTFLOAT(fRec2[0] * (fRec1[2] * (fConst37 + fConst36 * fRec0[0] * (1.78614015217067e-19 - 1.70997021311783e-19 * fRec0[0])) + fRec1[0] * (fConst35 + fConst10 * fRec0[0] * (fConst9 + fConst34 * fRec0[0] + -3.02300377935444e-13)) + fConst10 * (fRec1[1] * (fRec0[0] * (fConst33 * fRec0[0] + 6.04600755870888e-13 - fConst30) + -1.35313647891717e-18) + fRec1[3] * (fRec0[0] * (fConst32 * fRec0[0] + -6.04600755870888e-13 - fConst30) + 1.35313647891717e-18)) + fRec1[4] * (fConst13 + fConst10 * fRec0[0] * (fConst9 + fConst8 * fRec0[0] + 3.02300377935444e-13))) / (fConst0 * (fConst6 + fRec0[0] * (fConst4 + fTemp0 + 2.10094331121784e-11) + 9.93302699856702e-11) + 4.77487116185873e-10));
		fRec0[1] = fRec0[0];
		for (int j0 = 4; j0 > 0; j0 = j0 - 1) {
			fRec1[j0] = fRec1[j0 - 1];
		}
		fRec2[1] = fRec2[0];
	}
}

void Dsp::compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0, PluginDef *p)
{
	static_cast<Dsp*>(p)->compute(count, input0, output0);
}

int Dsp::register_par(const ParamReg& reg)
{
	reg.registerFloatVar("buffb.Intensity",N_("Intensity"),"S","",&fVslider0, 0.5, 0.0, 1.0, 0.01, 0);
	reg.registerFloatVar("buffb.Volume",N_("Volume"),"S","",&fVslider1, 0.5, 0.0, 1.0, 0.01, 0);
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

} // end namespace buffb
} // end namespace pluginlib

} // gx_buffb
