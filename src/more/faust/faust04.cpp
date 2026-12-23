// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

/* link with : "" */
const static float fFfi_marimbaSIG0Wave0[250] = {1.0f,0.776725f,0.625723f,0.855223f,0.760159f,0.698373f,0.768011f,0.641127f,0.244034f,0.707754f,0.634013f,0.247527f,0.660849f,0.450396f,0.567783f,0.106361f,0.716814f,0.66392f,0.291208f,0.310599f,0.801495f,0.635292f,0.307435f,0.874124f,0.497668f,0.487088f,0.459115f,0.733455f,0.541818f,0.441318f,0.31392f,0.40309f,0.685353f,0.60314f,0.400552f,0.453511f,0.634386f,0.291547f,0.131605f,0.368507f,0.839907f,0.60216f,0.288296f,0.57967f,0.0242493f,0.262746f,0.368588f,0.890284f,0.408963f,0.556072f,0.884427f,0.83211f,0.612015f,0.757176f,0.919477f,1.0f,0.827963f,0.89241f,0.0357408f,0.480789f,0.752872f,0.0546301f,0.235937f,0.362938f,0.444472f,0.101751f,0.703418f,0.453136f,0.316629f,0.490394f,0.982508f,0.551622f,0.602009f,0.666957f,0.77683f,0.905662f,0.0987197f,0.402968f,0.829452f,0.307645f,0.64048f,0.983971f,0.584205f,0.650365f,0.334447f,0.58357f,0.540191f,0.672534f,0.245712f,0.687298f,0.883058f,0.79295f,0.600619f,0.572682f,0.122612f,0.388248f,0.290658f,0.380255f,0.290967f,0.567819f,0.0737721f,0.42099f,0.0786578f,0.393995f,0.268983f,0.260614f,0.494086f,0.238026f,0.0987824f,0.277879f,0.440563f,0.0770212f,0.450591f,0.128137f,0.0368275f,0.128699f,0.329605f,0.374512f,0.36359f,0.272594f,0.379052f,0.305241f,0.0741129f,0.345728f,0.29935f,0.221284f,0.0261391f,0.293202f,0.361885f,0.11433f,0.239005f,0.434156f,0.329583f,0.21946f,0.284175f,0.198555f,0.431976f,0.302985f,1.0f,0.146221f,0.140701f,0.264243f,0.185997f,0.426322f,0.30478f,0.34399f,0.19543f,0.386955f,0.1876f,0.172812f,0.0434115f,0.303761f,0.069454f,0.453943f,0.832451f,0.317817f,0.940601f,1.0f,0.180658f,0.737921f,0.832297f,0.402352f,0.126786f,0.594398f,0.485455f,0.32447f,0.365102f,0.777922f,0.588272f,0.401353f,0.610735f,0.158693f,0.0746072f,0.825099f,0.925459f,0.65377f,0.260792f,0.719384f,0.559908f,0.37259f,0.360035f,0.622939f,0.210271f,0.444595f,0.311286f,0.464309f,0.557231f,0.52408f,0.0701056f,0.320749f,0.19446f,0.727609f,0.522062f,0.394004f,0.235035f,0.395646f,0.494796f,0.517318f,0.109752f,0.692849f,0.00632009f,0.0207583f,0.00306107f,0.0637191f,0.081661f,0.03511f,0.127814f,0.202294f,0.0764145f,0.263127f,0.400199f,0.267278f,0.633385f,1.0f,0.739902f,0.413763f,0.41811f,0.612715f,0.672374f,0.339674f,0.21172f,0.459645f,0.1025f,0.32589f,0.148154f,0.265442f,0.0974305f,0.286438f,0.275213f,0.109111f,0.575089f,0.370283f,0.29411f,0.259826f,0.0648719f,0.583418f,0.282663f,0.182004f,0.117421f,0.417727f,0.16965f,0.24853f,0.122819f,0.185486f,0.0433618f,0.373849f,0.252768f,0.195103f,0.0927835f,0.166543f};
class Ffi_marimbaSIG0 {
  private:
	int fFfi_marimbaSIG0Wave0_idx;
  public:
	int getNumInputsFfi_marimbaSIG0() {
		return 0;
	}
	int getNumOutputsFfi_marimbaSIG0() {
		return 1;
	}
	void instanceInitFfi_marimbaSIG0(int sample_rate) {
		fFfi_marimbaSIG0Wave0_idx = 0;
	}
	void fillFfi_marimbaSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			table[i1] = fFfi_marimbaSIG0Wave0[fFfi_marimbaSIG0Wave0_idx];
			fFfi_marimbaSIG0Wave0_idx = (1 + fFfi_marimbaSIG0Wave0_idx) % 250;
		}
	}
};
static Ffi_marimbaSIG0* newFfi_marimbaSIG0() { return (Ffi_marimbaSIG0*)new Ffi_marimbaSIG0(); }
static void deleteFfi_marimbaSIG0(Ffi_marimbaSIG0* dsp) { delete dsp; }
static float Ffi_marimba_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Ffi_marimbaSIG0[250];
class Ffi_marimba : public dsp {
 private:
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec4[2];
	int IOTA0;
	float fVec0[2048];
	float fConst2;
	FAUSTFLOAT fHslider0;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	float fRec2[3];
	float fRec5[2];
	float fConst7;
	float fConst8;
	float fConst9;
	float fConst10;
	float fConst11;
	FAUSTFLOAT fHslider1;
	float fConst13;
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec7[2];
	float fConst14;
	FAUSTFLOAT fHslider2;
	float fConst15;
	float fConst16;
	float fConst17;
	int iRec15[2];
	float fConst18;
	float fConst19;
	float fRec11[2];
	float fConst20;
	float fRec12[2];
	float fRec8[2];
	float fRec9[2];
	FAUSTFLOAT fHslider3;
	float fVec2[2];
	float fConst21;
	float fRec6[2];
	float fRec16[2];
	float fConst22;
	float fConst23;
	float fConst24;
	float fConst25;
	float fConst27;
	float fConst28;
	float fRec17[2];
	float fRec18[2];
	float fConst29;
	float fConst30;
	float fConst31;
	float fConst32;
	float fConst34;
	float fConst35;
	float fRec19[2];
	float fRec20[2];
	float fConst36;
	float fConst37;
	float fConst38;
	float fConst39;
	float fConst41;
	float fConst42;
	float fRec21[2];
	float fRec22[2];
	float fConst43;
	float fConst44;
	float fConst45;
	float fConst46;
	float fConst48;
	float fConst49;
	float fRec23[2];
	float fRec24[2];
	float fConst50;
	float fConst51;
	float fConst52;
	float fConst53;
	float fConst55;
	float fConst56;
	float fRec25[2];
	float fRec26[2];
	float fConst57;
	float fConst58;
	float fConst59;
	float fConst60;
	float fConst62;
	float fConst63;
	float fRec27[2];
	float fRec28[2];
	float fConst64;
	float fConst65;
	float fConst66;
	float fConst67;
	float fConst69;
	float fConst70;
	float fRec29[2];
	float fRec30[2];
	float fConst71;
	float fConst72;
	float fConst73;
	float fConst74;
	float fConst76;
	float fConst77;
	float fRec31[2];
	float fRec32[2];
	float fConst78;
	float fConst79;
	float fConst80;
	float fConst81;
	float fConst83;
	float fConst84;
	float fRec33[2];
	float fRec34[2];
	float fConst85;
	float fConst86;
	float fConst87;
	float fConst88;
	float fConst90;
	float fConst91;
	float fRec35[2];
	float fRec36[2];
	float fConst92;
	float fConst93;
	float fConst94;
	float fConst95;
	float fConst97;
	float fConst98;
	float fRec37[2];
	float fRec38[2];
	float fConst99;
	float fConst100;
	float fConst101;
	float fConst102;
	float fConst104;
	float fConst105;
	float fRec39[2];
	float fRec40[2];
	float fConst106;
	float fConst107;
	float fConst108;
	float fConst109;
	float fConst111;
	float fConst112;
	float fRec41[2];
	float fRec42[2];
	float fConst113;
	float fConst114;
	float fConst115;
	float fConst116;
	float fConst118;
	float fConst119;
	float fRec43[2];
	float fRec44[2];
	float fConst120;
	float fConst121;
	float fConst122;
	float fConst123;
	float fConst125;
	float fConst126;
	float fRec45[2];
	float fRec46[2];
	float fConst127;
	float fConst128;
	float fConst129;
	float fConst130;
	float fConst132;
	float fConst133;
	float fRec47[2];
	float fRec48[2];
	float fConst134;
	float fConst135;
	float fConst136;
	float fConst137;
	float fConst139;
	float fConst140;
	float fRec49[2];
	float fRec50[2];
	float fConst141;
	float fConst142;
	float fConst143;
	float fConst144;
	float fConst146;
	float fConst147;
	float fRec51[2];
	float fRec52[2];
	float fConst148;
	float fConst149;
	float fConst150;
	float fConst151;
	float fConst153;
	float fConst154;
	float fRec53[2];
	float fRec54[2];
	float fConst155;
	float fConst156;
	float fConst157;
	float fConst158;
	float fConst160;
	float fConst161;
	float fRec55[2];
	float fRec56[2];
	float fConst162;
	float fConst163;
	float fConst164;
	float fConst165;
	float fConst167;
	float fConst168;
	float fRec57[2];
	float fRec58[2];
	float fConst169;
	float fConst170;
	float fConst171;
	float fConst172;
	float fConst174;
	float fConst175;
	float fRec59[2];
	float fRec60[2];
	float fConst176;
	float fConst177;
	float fConst178;
	float fConst179;
	float fConst181;
	float fConst182;
	float fRec61[2];
	float fRec62[2];
	float fConst183;
	float fConst184;
	float fConst185;
	float fConst186;
	float fConst188;
	float fConst189;
	float fRec63[2];
	float fRec64[2];
	float fConst190;
	float fConst191;
	float fConst192;
	float fConst193;
	float fConst195;
	float fConst196;
	float fRec65[2];
	float fRec66[2];
	float fConst197;
	float fConst198;
	float fConst199;
	float fConst200;
	float fConst202;
	float fConst203;
	float fRec67[2];
	float fRec68[2];
	float fConst204;
	float fConst205;
	float fConst206;
	float fConst207;
	float fConst209;
	float fConst210;
	float fRec69[2];
	float fRec70[2];
	float fConst211;
	float fConst212;
	float fConst213;
	float fConst214;
	float fConst216;
	float fConst217;
	float fRec71[2];
	float fRec72[2];
	float fConst218;
	float fConst219;
	float fConst220;
	float fConst221;
	float fConst223;
	float fConst224;
	float fRec73[2];
	float fRec74[2];
	float fConst225;
	float fConst226;
	float fConst227;
	float fConst228;
	float fConst230;
	float fConst231;
	float fRec75[2];
	float fRec76[2];
	float fConst232;
	float fConst233;
	float fConst234;
	float fConst235;
	float fConst237;
	float fConst238;
	float fRec77[2];
	float fRec78[2];
	float fConst239;
	float fConst240;
	float fConst241;
	float fConst242;
	float fConst244;
	float fConst245;
	float fRec79[2];
	float fRec80[2];
	float fConst246;
	float fConst247;
	float fConst248;
	float fConst249;
	float fConst251;
	float fConst252;
	float fRec81[2];
	float fRec82[2];
	float fConst253;
	float fConst254;
	float fConst255;
	float fConst256;
	float fConst258;
	float fConst259;
	float fRec83[2];
	float fRec84[2];
	float fConst260;
	float fConst261;
	float fConst262;
	float fConst263;
	float fConst265;
	float fConst266;
	float fRec85[2];
	float fRec86[2];
	float fConst267;
	float fConst268;
	float fConst269;
	float fConst270;
	float fConst272;
	float fConst273;
	float fRec87[2];
	float fRec88[2];
	float fConst274;
	float fConst275;
	float fConst276;
	float fConst277;
	float fConst279;
	float fConst280;
	float fRec89[2];
	float fRec90[2];
	float fConst281;
	float fConst282;
	float fConst283;
	float fConst284;
	float fConst286;
	float fConst287;
	float fRec91[2];
	float fRec92[2];
	float fConst288;
	float fConst289;
	float fConst290;
	float fConst291;
	float fConst293;
	float fConst294;
	float fRec93[2];
	float fRec94[2];
	float fConst295;
	float fConst296;
	float fConst297;
	float fConst298;
	float fConst300;
	float fConst301;
	float fRec95[2];
	float fRec96[2];
	float fConst302;
	float fConst303;
	float fConst304;
	float fConst305;
	float fConst307;
	float fConst308;
	float fRec97[2];
	float fRec98[2];
	float fConst309;
	float fConst310;
	float fConst311;
	float fConst312;
	float fConst314;
	float fConst315;
	float fRec99[2];
	float fRec100[2];
	float fConst316;
	float fConst317;
	float fConst318;
	float fConst319;
	float fConst321;
	float fConst322;
	float fRec101[2];
	float fRec102[2];
	float fConst323;
	float fConst324;
	float fConst325;
	float fConst326;
	float fConst328;
	float fConst329;
	float fRec103[2];
	float fRec104[2];
	float fConst330;
	float fConst331;
	float fConst332;
	float fConst333;
	float fConst335;
	float fConst336;
	float fRec105[2];
	float fRec106[2];
	float fConst337;
	float fConst338;
	float fConst339;
	float fConst340;
	float fConst342;
	float fConst343;
	float fRec107[2];
	float fRec108[2];
	float fConst344;
	float fConst345;
	float fConst346;
	float fConst347;
	float fConst349;
	float fConst350;
	float fRec109[2];
	float fRec110[2];
	float fConst351;
	float fConst352;
	float fConst353;
	float fConst354;
	float fConst356;
	float fConst357;
	float fRec111[2];
	float fRec112[2];
	float fConst358;
	float fConst359;
	float fConst360;
	float fConst362;
	float fConst363;
	float fRec113[2];
	float fVec3[2];
	float fRec114[2];
	float fVec4[2048];
	float fRec3[3];
 public:
	Ffi_marimba() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Ffi_marimbaSIG0* sig0 = newFfi_marimbaSIG0();
		sig0->instanceInitFfi_marimbaSIG0(sample_rate);
		sig0->fillFfi_marimbaSIG0(250, ftbl0Ffi_marimbaSIG0);
		deleteFfi_marimbaSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = std::pow(0.95f, 4.41e+04f / fConst0);
		fConst2 = 0.00882353f * fConst0 + 4.0f;
		fConst3 = 6.2831855f / fConst0;
		fConst4 = 0.9801f * Ffi_marimba_faustpower2_f(1.0f - fConst1);
		fConst5 = 1.0f / fConst0;
		fConst6 = 0.5f * fConst0;
		fConst7 = 614.1971f / fConst0;
		fConst8 = tanhf(5.4078685e+14f / fConst0);
		fConst9 = Ffi_marimba_faustpower2_f(fConst8);
		fConst10 = 1.0f - fConst9;
		fConst11 = fConst6 + -1.0f;
		float fConst12 = Ffi_marimba_faustpower2_f(fConst8 + 1.0f);
		fConst13 = 11025.0f * (fConst12 / fConst0);
		fConst14 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		fConst15 = 3.1415927f / fConst0;
		fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(31.415926f / fConst0, 1.5676547f)));
		fConst17 = fConst16 + 1.4142135f;
		fConst18 = fConst16 * std::min<float>(3.4028235e+38f, 1.0f / (fConst16 * fConst17 + 1.0f));
		fConst19 = 2.0f * fConst18;
		fConst20 = 2.0f * fConst16;
		fConst21 = 4.0f / fConst12;
		fConst22 = 603.7827f / fConst0;
		fConst23 = tanhf(1.3190577e+10f / fConst0);
		fConst24 = Ffi_marimba_faustpower2_f(fConst23);
		fConst25 = 1.0f - fConst24;
		float fConst26 = Ffi_marimba_faustpower2_f(fConst23 + 1.0f);
		fConst27 = 11025.0f * (fConst26 / fConst0);
		fConst28 = 4.0f / fConst26;
		fConst29 = 598.0618f / fConst0;
		fConst30 = tanhf(1.8347802e+09f / fConst0);
		fConst31 = Ffi_marimba_faustpower2_f(fConst30);
		fConst32 = 1.0f - fConst31;
		float fConst33 = Ffi_marimba_faustpower2_f(fConst30 + 1.0f);
		fConst34 = 11025.0f * (fConst33 / fConst0);
		fConst35 = 4.0f / fConst33;
		fConst36 = 582.445f / fConst0;
		fConst37 = tanhf(7.610025e+07f / fConst0);
		fConst38 = Ffi_marimba_faustpower2_f(fConst37);
		fConst39 = 1.0f - fConst38;
		float fConst40 = Ffi_marimba_faustpower2_f(fConst37 + 1.0f);
		fConst41 = 11025.0f * (fConst40 / fConst0);
		fConst42 = 4.0f / fConst40;
		fConst43 = 570.1425f / fConst0;
		fConst44 = tanhf(15714331.0f / fConst0);
		fConst45 = Ffi_marimba_faustpower2_f(fConst44);
		fConst46 = 1.0f - fConst45;
		float fConst47 = Ffi_marimba_faustpower2_f(fConst44 + 1.0f);
		fConst48 = 11025.0f * (fConst47 / fConst0);
		fConst49 = 4.0f / fConst47;
		fConst50 = 562.14716f / fConst0;
		fConst51 = tanhf(6991109.5f / fConst0);
		fConst52 = Ffi_marimba_faustpower2_f(fConst51);
		fConst53 = 1.0f - fConst52;
		float fConst54 = Ffi_marimba_faustpower2_f(fConst51 + 1.0f);
		fConst55 = 11025.0f * (fConst54 / fConst0);
		fConst56 = 4.0f / fConst54;
		fConst57 = 548.09485f / fConst0;
		fConst58 = tanhf(2176735.0f / fConst0);
		fConst59 = Ffi_marimba_faustpower2_f(fConst58);
		fConst60 = 1.0f - fConst59;
		float fConst61 = Ffi_marimba_faustpower2_f(fConst58 + 1.0f);
		fConst62 = 11025.0f * (fConst61 / fConst0);
		fConst63 = 4.0f / fConst61;
		fConst64 = 539.9235f / fConst0;
		fConst65 = tanhf(1229488.4f / fConst0);
		fConst66 = Ffi_marimba_faustpower2_f(fConst65);
		fConst67 = 1.0f - fConst66;
		float fConst68 = Ffi_marimba_faustpower2_f(fConst65 + 1.0f);
		fConst69 = 11025.0f * (fConst68 / fConst0);
		fConst70 = 4.0f / fConst68;
		fConst71 = 528.11743f / fConst0;
		fConst72 = tanhf(595611.0f / fConst0);
		fConst73 = Ffi_marimba_faustpower2_f(fConst72);
		fConst74 = 1.0f - fConst73;
		float fConst75 = Ffi_marimba_faustpower2_f(fConst72 + 1.0f);
		fConst76 = 11025.0f * (fConst75 / fConst0);
		fConst77 = 4.0f / fConst75;
		fConst78 = 496.94656f / fConst0;
		fConst79 = tanhf(129789.27f / fConst0);
		fConst80 = Ffi_marimba_faustpower2_f(fConst79);
		fConst81 = 1.0f - fConst80;
		float fConst82 = Ffi_marimba_faustpower2_f(fConst79 + 1.0f);
		fConst83 = 11025.0f * (fConst82 / fConst0);
		fConst84 = 4.0f / fConst82;
		fConst85 = 488.8224f / fConst0;
		fConst86 = tanhf(93205.28f / fConst0);
		fConst87 = Ffi_marimba_faustpower2_f(fConst86);
		fConst88 = 1.0f - fConst87;
		float fConst89 = Ffi_marimba_faustpower2_f(fConst86 + 1.0f);
		fConst90 = 11025.0f * (fConst89 / fConst0);
		fConst91 = 4.0f / fConst89;
		fConst92 = 481.18518f / fConst0;
		fConst93 = tanhf(69570.96f / fConst0);
		fConst94 = Ffi_marimba_faustpower2_f(fConst93);
		fConst95 = 1.0f - fConst94;
		float fConst96 = Ffi_marimba_faustpower2_f(fConst93 + 1.0f);
		fConst97 = 11025.0f * (fConst96 / fConst0);
		fConst98 = 4.0f / fConst96;
		fConst99 = 477.62576f / fConst0;
		fConst100 = tanhf(61048.945f / fConst0);
		fConst101 = Ffi_marimba_faustpower2_f(fConst100);
		fConst102 = 1.0f - fConst101;
		float fConst103 = Ffi_marimba_faustpower2_f(fConst100 + 1.0f);
		fConst104 = 11025.0f * (fConst103 / fConst0);
		fConst105 = 4.0f / fConst103;
		fConst106 = 469.47333f / fConst0;
		fConst107 = tanhf(45817.375f / fConst0);
		fConst108 = Ffi_marimba_faustpower2_f(fConst107);
		fConst109 = 1.0f - fConst108;
		float fConst110 = Ffi_marimba_faustpower2_f(fConst107 + 1.0f);
		fConst111 = 11025.0f * (fConst110 / fConst0);
		fConst112 = 4.0f / fConst110;
		fConst113 = 454.11407f / fConst0;
		fConst114 = tanhf(27798.389f / fConst0);
		fConst115 = Ffi_marimba_faustpower2_f(fConst114);
		fConst116 = 1.0f - fConst115;
		float fConst117 = Ffi_marimba_faustpower2_f(fConst114 + 1.0f);
		fConst118 = 11025.0f * (fConst117 / fConst0);
		fConst119 = 4.0f / fConst117;
		fConst120 = 419.33035f / fConst0;
		fConst121 = tanhf(10482.216f / fConst0);
		fConst122 = Ffi_marimba_faustpower2_f(fConst121);
		fConst123 = 1.0f - fConst122;
		float fConst124 = Ffi_marimba_faustpower2_f(fConst121 + 1.0f);
		fConst125 = 11025.0f * (fConst124 / fConst0);
		fConst126 = 4.0f / fConst124;
		fConst127 = 415.5039f / fConst0;
		fConst128 = tanhf(9517.609f / fConst0);
		fConst129 = Ffi_marimba_faustpower2_f(fConst128);
		fConst130 = 1.0f - fConst129;
		float fConst131 = Ffi_marimba_faustpower2_f(fConst128 + 1.0f);
		fConst132 = 11025.0f * (fConst131 / fConst0);
		fConst133 = 4.0f / fConst131;
		fConst134 = 408.3505f / fConst0;
		fConst135 = tanhf(7984.68f / fConst0);
		fConst136 = Ffi_marimba_faustpower2_f(fConst135);
		fConst137 = 1.0f - fConst136;
		float fConst138 = Ffi_marimba_faustpower2_f(fConst135 + 1.0f);
		fConst139 = 11025.0f * (fConst138 / fConst0);
		fConst140 = 4.0f / fConst138;
		fConst141 = 399.12363f / fConst0;
		fConst142 = tanhf(6422.1055f / fConst0);
		fConst143 = Ffi_marimba_faustpower2_f(fConst142);
		fConst144 = 1.0f - fConst143;
		float fConst145 = Ffi_marimba_faustpower2_f(fConst142 + 1.0f);
		fConst146 = 11025.0f * (fConst145 / fConst0);
		fConst147 = 4.0f / fConst145;
		fConst148 = 374.96793f / fConst0;
		fConst149 = tanhf(3784.1924f / fConst0);
		fConst150 = Ffi_marimba_faustpower2_f(fConst149);
		fConst151 = 1.0f - fConst150;
		float fConst152 = Ffi_marimba_faustpower2_f(fConst149 + 1.0f);
		fConst153 = 11025.0f * (fConst152 / fConst0);
		fConst154 = 4.0f / fConst152;
		fConst155 = 357.59494f / fConst0;
		fConst156 = tanhf(2670.5825f / fConst0);
		fConst157 = Ffi_marimba_faustpower2_f(fConst156);
		fConst158 = 1.0f - fConst157;
		float fConst159 = Ffi_marimba_faustpower2_f(fConst156 + 1.0f);
		fConst160 = 11025.0f * (fConst159 / fConst0);
		fConst161 = 4.0f / fConst159;
		fConst162 = 352.07513f / fConst0;
		fConst163 = tanhf(2402.3777f / fConst0);
		fConst164 = Ffi_marimba_faustpower2_f(fConst163);
		fConst165 = 1.0f - fConst164;
		float fConst166 = Ffi_marimba_faustpower2_f(fConst163 + 1.0f);
		fConst167 = 11025.0f * (fConst166 / fConst0);
		fConst168 = 4.0f / fConst166;
		fConst169 = 347.52298f / fConst0;
		fConst170 = tanhf(2205.224f / fConst0);
		fConst171 = Ffi_marimba_faustpower2_f(fConst170);
		fConst172 = 1.0f - fConst171;
		float fConst173 = Ffi_marimba_faustpower2_f(fConst170 + 1.0f);
		fConst174 = 11025.0f * (fConst173 / fConst0);
		fConst175 = 4.0f / fConst173;
		fConst176 = 306.24466f / fConst0;
		fConst177 = tanhf(1077.6412f / fConst0);
		fConst178 = Ffi_marimba_faustpower2_f(fConst177);
		fConst179 = 1.0f - fConst178;
		float fConst180 = Ffi_marimba_faustpower2_f(fConst177 + 1.0f);
		fConst181 = 11025.0f * (fConst180 / fConst0);
		fConst182 = 4.0f / fConst180;
		fConst183 = 299.0526f / fConst0;
		fConst184 = tanhf(960.6614f / fConst0);
		fConst185 = Ffi_marimba_faustpower2_f(fConst184);
		fConst186 = 1.0f - fConst185;
		float fConst187 = Ffi_marimba_faustpower2_f(fConst184 + 1.0f);
		fConst188 = 11025.0f * (fConst187 / fConst0);
		fConst189 = 4.0f / fConst187;
		fConst190 = 292.0616f / fConst0;
		fConst191 = tanhf(861.2646f / fConst0);
		fConst192 = Ffi_marimba_faustpower2_f(fConst191);
		fConst193 = 1.0f - fConst192;
		float fConst194 = Ffi_marimba_faustpower2_f(fConst191 + 1.0f);
		fConst195 = 11025.0f * (fConst194 / fConst0);
		fConst196 = 4.0f / fConst194;
		fConst197 = 282.67422f / fConst0;
		fConst198 = tanhf(746.50134f / fConst0);
		fConst199 = Ffi_marimba_faustpower2_f(fConst198);
		fConst200 = 1.0f - fConst199;
		float fConst201 = Ffi_marimba_faustpower2_f(fConst198 + 1.0f);
		fConst202 = 11025.0f * (fConst201 / fConst0);
		fConst203 = 4.0f / fConst201;
		fConst204 = 253.9585f / fConst0;
		fConst205 = tanhf(493.60773f / fConst0);
		fConst206 = Ffi_marimba_faustpower2_f(fConst205);
		fConst207 = 1.0f - fConst206;
		float fConst208 = Ffi_marimba_faustpower2_f(fConst205 + 1.0f);
		fConst209 = 11025.0f * (fConst208 / fConst0);
		fConst210 = 4.0f / fConst208;
		fConst211 = 247.21822f / fConst0;
		fConst212 = tanhf(450.07376f / fConst0);
		fConst213 = Ffi_marimba_faustpower2_f(fConst212);
		fConst214 = 1.0f - fConst213;
		float fConst215 = Ffi_marimba_faustpower2_f(fConst212 + 1.0f);
		fConst216 = 11025.0f * (fConst215 / fConst0);
		fConst217 = 4.0f / fConst215;
		fConst218 = 234.14322f / fConst0;
		fConst219 = tanhf(378.0506f / fConst0);
		fConst220 = Ffi_marimba_faustpower2_f(fConst219);
		fConst221 = 1.0f - fConst220;
		float fConst222 = Ffi_marimba_faustpower2_f(fConst219 + 1.0f);
		fConst223 = 11025.0f * (fConst222 / fConst0);
		fConst224 = 4.0f / fConst222;
		fConst225 = 210.35696f / fConst0;
		fConst226 = tanhf(279.38458f / fConst0);
		fConst227 = Ffi_marimba_faustpower2_f(fConst226);
		fConst228 = 1.0f - fConst227;
		float fConst229 = Ffi_marimba_faustpower2_f(fConst226 + 1.0f);
		fConst230 = 11025.0f * (fConst229 / fConst0);
		fConst231 = 4.0f / fConst229;
		fConst232 = 205.34329f / fConst0;
		fConst233 = tanhf(262.72568f / fConst0);
		fConst234 = Ffi_marimba_faustpower2_f(fConst233);
		fConst235 = 1.0f - fConst234;
		float fConst236 = Ffi_marimba_faustpower2_f(fConst233 + 1.0f);
		fConst237 = 11025.0f * (fConst236 / fConst0);
		fConst238 = 4.0f / fConst236;
		fConst239 = 199.64381f / fConst0;
		fConst240 = tanhf(245.21318f / fConst0);
		fConst241 = Ffi_marimba_faustpower2_f(fConst240);
		fConst242 = 1.0f - fConst241;
		float fConst243 = Ffi_marimba_faustpower2_f(fConst240 + 1.0f);
		fConst244 = 11025.0f * (fConst243 / fConst0);
		fConst245 = 4.0f / fConst243;
		fConst246 = 183.11087f / fConst0;
		fConst247 = tanhf(201.79384f / fConst0);
		fConst248 = Ffi_marimba_faustpower2_f(fConst247);
		fConst249 = 1.0f - fConst248;
		float fConst250 = Ffi_marimba_faustpower2_f(fConst247 + 1.0f);
		fConst251 = 11025.0f * (fConst250 / fConst0);
		fConst252 = 4.0f / fConst250;
		fConst253 = 164.7137f / fConst0;
		fConst254 = tanhf(163.85168f / fConst0);
		fConst255 = Ffi_marimba_faustpower2_f(fConst254);
		fConst256 = 1.0f - fConst255;
		float fConst257 = Ffi_marimba_faustpower2_f(fConst254 + 1.0f);
		fConst258 = 11025.0f * (fConst257 / fConst0);
		fConst259 = 4.0f / fConst257;
		fConst260 = 160.28091f / fConst0;
		fConst261 = tanhf(156.02972f / fConst0);
		fConst262 = Ffi_marimba_faustpower2_f(fConst261);
		fConst263 = 1.0f - fConst262;
		float fConst264 = Ffi_marimba_faustpower2_f(fConst261 + 1.0f);
		fConst265 = 11025.0f * (fConst264 / fConst0);
		fConst266 = 4.0f / fConst264;
		fConst267 = 149.67772f / fConst0;
		fConst268 = tanhf(139.06583f / fConst0);
		fConst269 = Ffi_marimba_faustpower2_f(fConst268);
		fConst270 = 1.0f - fConst269;
		float fConst271 = Ffi_marimba_faustpower2_f(fConst268 + 1.0f);
		fConst272 = 11025.0f * (fConst271 / fConst0);
		fConst273 = 4.0f / fConst271;
		fConst274 = 125.862885f / fConst0;
		fConst275 = tanhf(108.38648f / fConst0);
		fConst276 = Ffi_marimba_faustpower2_f(fConst275);
		fConst277 = 1.0f - fConst276;
		float fConst278 = Ffi_marimba_faustpower2_f(fConst275 + 1.0f);
		fConst279 = 11025.0f * (fConst278 / fConst0);
		fConst280 = 4.0f / fConst278;
		fConst281 = 118.97305f / fConst0;
		fConst282 = tanhf(101.07401f / fConst0);
		fConst283 = Ffi_marimba_faustpower2_f(fConst282);
		fConst284 = 1.0f - fConst283;
		float fConst285 = Ffi_marimba_faustpower2_f(fConst282 + 1.0f);
		fConst286 = 11025.0f * (fConst285 / fConst0);
		fConst287 = 4.0f / fConst285;
		fConst288 = 116.467636f / fConst0;
		fConst289 = tanhf(98.562675f / fConst0);
		fConst290 = Ffi_marimba_faustpower2_f(fConst289);
		fConst291 = 1.0f - fConst290;
		float fConst292 = Ffi_marimba_faustpower2_f(fConst289 + 1.0f);
		fConst293 = 11025.0f * (fConst292 / fConst0);
		fConst294 = 4.0f / fConst292;
		fConst295 = 91.08859f / fConst0;
		fConst296 = tanhf(76.91636f / fConst0);
		fConst297 = Ffi_marimba_faustpower2_f(fConst296);
		fConst298 = 1.0f - fConst297;
		float fConst299 = Ffi_marimba_faustpower2_f(fConst296 + 1.0f);
		fConst300 = 11025.0f * (fConst299 / fConst0);
		fConst301 = 4.0f / fConst299;
		fConst302 = 82.239044f / fConst0;
		fConst303 = tanhf(70.743744f / fConst0);
		fConst304 = Ffi_marimba_faustpower2_f(fConst303);
		fConst305 = 1.0f - fConst304;
		float fConst306 = Ffi_marimba_faustpower2_f(fConst303 + 1.0f);
		fConst307 = 11025.0f * (fConst306 / fConst0);
		fConst308 = 4.0f / fConst306;
		fConst309 = 66.00549f / fConst0;
		fConst310 = tanhf(60.895264f / fConst0);
		fConst311 = Ffi_marimba_faustpower2_f(fConst310);
		fConst312 = 1.0f - fConst311;
		float fConst313 = Ffi_marimba_faustpower2_f(fConst310 + 1.0f);
		fConst314 = 11025.0f * (fConst313 / fConst0);
		fConst315 = 4.0f / fConst313;
		fConst316 = 57.75504f / fConst0;
		fConst317 = tanhf(56.52343f / fConst0);
		fConst318 = Ffi_marimba_faustpower2_f(fConst317);
		fConst319 = 1.0f - fConst318;
		float fConst320 = Ffi_marimba_faustpower2_f(fConst317 + 1.0f);
		fConst321 = 11025.0f * (fConst320 / fConst0);
		fConst322 = 4.0f / fConst320;
		fConst323 = 44.34955f / fConst0;
		fConst324 = tanhf(50.195442f / fConst0);
		fConst325 = Ffi_marimba_faustpower2_f(fConst324);
		fConst326 = 1.0f - fConst325;
		float fConst327 = Ffi_marimba_faustpower2_f(fConst324 + 1.0f);
		fConst328 = 11025.0f * (fConst327 / fConst0);
		fConst329 = 4.0f / fConst327;
		fConst330 = 29.681076f / fConst0;
		fConst331 = tanhf(44.219154f / fConst0);
		fConst332 = Ffi_marimba_faustpower2_f(fConst331);
		fConst333 = 1.0f - fConst332;
		float fConst334 = Ffi_marimba_faustpower2_f(fConst331 + 1.0f);
		fConst335 = 11025.0f * (fConst334 / fConst0);
		fConst336 = 4.0f / fConst334;
		fConst337 = 25.33107f / fConst0;
		fConst338 = tanhf(42.61365f / fConst0);
		fConst339 = Ffi_marimba_faustpower2_f(fConst338);
		fConst340 = 1.0f - fConst339;
		float fConst341 = Ffi_marimba_faustpower2_f(fConst338 + 1.0f);
		fConst342 = 11025.0f * (fConst341 / fConst0);
		fConst343 = 4.0f / fConst341;
		fConst344 = 12.047034f / fConst0;
		fConst345 = tanhf(38.12609f / fConst0);
		fConst346 = Ffi_marimba_faustpower2_f(fConst345);
		fConst347 = 1.0f - fConst346;
		float fConst348 = Ffi_marimba_faustpower2_f(fConst345 + 1.0f);
		fConst349 = 11025.0f * (fConst348 / fConst0);
		fConst350 = 4.0f / fConst348;
		fConst351 = 10.409856f / fConst0;
		fConst352 = tanhf(37.613186f / fConst0);
		fConst353 = Ffi_marimba_faustpower2_f(fConst352);
		fConst354 = 1.0f - fConst353;
		float fConst355 = Ffi_marimba_faustpower2_f(fConst352 + 1.0f);
		fConst356 = 11025.0f * (fConst355 / fConst0);
		fConst357 = 4.0f / fConst355;
		fConst358 = tanhf(35.433723f / fConst0);
		fConst359 = Ffi_marimba_faustpower2_f(fConst358);
		fConst360 = 1.0f - fConst359;
		float fConst361 = Ffi_marimba_faustpower2_f(fConst358 + 1.0f);
		fConst362 = 11025.0f * (fConst361 / fConst0);
		fConst363 = 4.0f / fConst361;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(2.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(5e+03f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec4[l1] = 0.0f;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 2048; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 3; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec7[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec15[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec11[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec12[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec8[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec9[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec2[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec16[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec17[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec18[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec19[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec20[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec21[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec22[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec23[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec24[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec25[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec26[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec27[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec28[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec29[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec30[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec31[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec32[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec33[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec34[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec35[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec36[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec37[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec38[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec39[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec40[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec41[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec42[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec43[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec44[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec45[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec46[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec47[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec48[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec49[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec50[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec51[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec52[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec53[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec54[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec55[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec56[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec57[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec58[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec59[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec60[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec61[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec62[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec63[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec64[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec65[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec66[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec67[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec68[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec69[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec70[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec71[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec72[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec73[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec74[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fRec75[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec76[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec77[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec78[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec79[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec80[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec81[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec82[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec83[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec84[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec85[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec86[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fRec87[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec88[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec89[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec90[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec91[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec92[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec93[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec94[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec95[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec96[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec97[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			fRec98[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			fRec99[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			fRec100[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 2; l99 = l99 + 1) {
			fRec101[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = l100 + 1) {
			fRec102[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fRec103[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = l102 + 1) {
			fRec104[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 2; l103 = l103 + 1) {
			fRec105[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fRec106[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = l105 + 1) {
			fRec107[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = l106 + 1) {
			fRec108[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec109[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = l108 + 1) {
			fRec110[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 2; l109 = l109 + 1) {
			fRec111[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = l110 + 1) {
			fRec112[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = l111 + 1) {
			fRec113[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fVec3[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = l113 + 1) {
			fRec114[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2048; l114 = l114 + 1) {
			fVec4[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 3; l115 = l115 + 1) {
			fRec3[l115] = 0.0f;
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
	virtual Ffi_marimba* clone() {
		return new Ffi_marimba();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Strike at", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Mallet", &fHslider2, FAUSTFLOAT(5e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.5f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst3 * fSlow0;
		float fSlow2 = std::cos(fSlow1);
		float fSlow3 = fConst1 * (fConst1 - 2.0f * fSlow2) + 1.0f;
		float fSlow4 = std::sin(fSlow1);
		float fSlow5 = fConst6 * (fConst5 * (0.31830987f * (fConst0 * (std::atan2(fConst1 * fSlow4, 1.0f - fConst1 * fSlow2) / fSlow0) + fConst1 * (fSlow4 * (1.0f - fConst4 / fSlow3) / fSlow3)) + 2.0f) - 1.0f / fSlow0);
		float fSlow6 = -1.499995f - fSlow5;
		int iSlow7 = int(std::min<float>(fConst2, std::max<float>(-4.0f, fSlow6)));
		int iSlow8 = int(std::min<float>(fConst2, float(std::max<int>(0, iSlow7 + 4))));
		float fSlow9 = fSlow5 + std::floor(fSlow6);
		float fSlow10 = -3.0f - fSlow9;
		float fSlow11 = -2.0f - fSlow9;
		float fSlow12 = -1.0f - fSlow9;
		float fSlow13 = fSlow9 * fSlow12;
		float fSlow14 = fSlow13 * fSlow11;
		float fSlow15 = 0.041666668f * fSlow14 * fSlow10;
		int iSlow16 = int(std::min<float>(fConst2, float(std::max<int>(0, iSlow7 + 3))));
		float fSlow17 = 0.16666667f * fSlow14;
		int iSlow18 = int(std::min<float>(fConst2, float(std::max<int>(0, iSlow7 + 2))));
		float fSlow19 = 0.25f * fSlow13;
		int iSlow20 = int(std::min<float>(fConst2, float(std::max<int>(0, iSlow7 + 1))));
		float fSlow21 = 0.16666667f * fSlow9;
		int iSlow22 = int(std::min<float>(fConst2, float(std::max<int>(0, iSlow7))));
		float fSlow23 = 0.041666668f * fSlow12;
		float fSlow24 = -4.0f - fSlow9;
		float fSlow25 = fConst9 + fConst10 * Ffi_marimba_faustpower2_f(std::sin(fConst7 * fSlow0));
		float fSlow26 = std::min<float>(fConst8 / fSlow25, 3.4028235e+38f) + 1.0f;
		int iSlow27 = 50 * int(float(fHslider1));
		float fSlow28 = std::min<float>(fConst13 / fSlow25 * (((195.505f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 49] : 0.0f), 3.4028235e+38f);
		float fSlow29 = float(fButton0);
		float fSlow30 = std::tan(std::max<float>(0.0f, std::min<float>(fConst15 * float(fHslider2), 1.5676547f)));
		float fSlow31 = fSlow30 + 1.4142135f;
		float fSlow32 = fSlow30 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow30 * fSlow31 + 1.0f));
		float fSlow33 = 2.0f * fSlow32;
		float fSlow34 = 2.0f * fSlow30;
		float fSlow35 = float(fHslider3);
		float fSlow36 = std::min<float>(fConst21 * fSlow25, 3.4028235e+38f);
		float fSlow37 = fConst24 + fConst25 * Ffi_marimba_faustpower2_f(std::sin(fConst22 * fSlow0));
		float fSlow38 = std::min<float>(fConst23 / fSlow37, 3.4028235e+38f) + 1.0f;
		float fSlow39 = std::min<float>(fConst27 / fSlow37 * (((192.19f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 48] : 0.0f), 3.4028235e+38f);
		float fSlow40 = std::min<float>(fConst28 * fSlow37, 3.4028235e+38f);
		float fSlow41 = fConst31 + fConst32 * Ffi_marimba_faustpower2_f(std::sin(fConst29 * fSlow0));
		float fSlow42 = std::min<float>(fConst30 / fSlow41, 3.4028235e+38f) + 1.0f;
		float fSlow43 = std::min<float>(fConst34 / fSlow41 * (((190.369f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 47] : 0.0f), 3.4028235e+38f);
		float fSlow44 = std::min<float>(fConst35 * fSlow41, 3.4028235e+38f);
		float fSlow45 = fConst38 + fConst39 * Ffi_marimba_faustpower2_f(std::sin(fConst36 * fSlow0));
		float fSlow46 = std::min<float>(fConst37 / fSlow45, 3.4028235e+38f) + 1.0f;
		float fSlow47 = std::min<float>(fConst41 / fSlow45 * (((185.398f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 46] : 0.0f), 3.4028235e+38f);
		float fSlow48 = std::min<float>(fConst42 * fSlow45, 3.4028235e+38f);
		float fSlow49 = fConst45 + fConst46 * Ffi_marimba_faustpower2_f(std::sin(fConst43 * fSlow0));
		float fSlow50 = std::min<float>(fConst44 / fSlow49, 3.4028235e+38f) + 1.0f;
		float fSlow51 = std::min<float>(fConst48 / fSlow49 * (((181.482f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 45] : 0.0f), 3.4028235e+38f);
		float fSlow52 = std::min<float>(fConst49 * fSlow49, 3.4028235e+38f);
		float fSlow53 = fConst52 + fConst53 * Ffi_marimba_faustpower2_f(std::sin(fConst50 * fSlow0));
		float fSlow54 = std::min<float>(fConst51 / fSlow53, 3.4028235e+38f) + 1.0f;
		float fSlow55 = std::min<float>(fConst55 / fSlow53 * (((178.937f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 44] : 0.0f), 3.4028235e+38f);
		float fSlow56 = std::min<float>(fConst56 * fSlow53, 3.4028235e+38f);
		float fSlow57 = fConst59 + fConst60 * Ffi_marimba_faustpower2_f(std::sin(fConst57 * fSlow0));
		float fSlow58 = std::min<float>(fConst58 / fSlow57, 3.4028235e+38f) + 1.0f;
		float fSlow59 = std::min<float>(fConst62 / fSlow57 * (((174.464f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 43] : 0.0f), 3.4028235e+38f);
		float fSlow60 = std::min<float>(fConst63 * fSlow57, 3.4028235e+38f);
		float fSlow61 = fConst66 + fConst67 * Ffi_marimba_faustpower2_f(std::sin(fConst64 * fSlow0));
		float fSlow62 = std::min<float>(fConst65 / fSlow61, 3.4028235e+38f) + 1.0f;
		float fSlow63 = std::min<float>(fConst69 / fSlow61 * (((171.863f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 42] : 0.0f), 3.4028235e+38f);
		float fSlow64 = std::min<float>(fConst70 * fSlow61, 3.4028235e+38f);
		float fSlow65 = fConst73 + fConst74 * Ffi_marimba_faustpower2_f(std::sin(fConst71 * fSlow0));
		float fSlow66 = std::min<float>(fConst72 / fSlow65, 3.4028235e+38f) + 1.0f;
		float fSlow67 = std::min<float>(fConst76 / fSlow65 * (((168.105f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 41] : 0.0f), 3.4028235e+38f);
		float fSlow68 = std::min<float>(fConst77 * fSlow65, 3.4028235e+38f);
		float fSlow69 = fConst80 + fConst81 * Ffi_marimba_faustpower2_f(std::sin(fConst78 * fSlow0));
		float fSlow70 = std::min<float>(fConst79 / fSlow69, 3.4028235e+38f) + 1.0f;
		float fSlow71 = std::min<float>(fConst83 / fSlow69 * (((158.183f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 40] : 0.0f), 3.4028235e+38f);
		float fSlow72 = std::min<float>(fConst84 * fSlow69, 3.4028235e+38f);
		float fSlow73 = fConst87 + fConst88 * Ffi_marimba_faustpower2_f(std::sin(fConst85 * fSlow0));
		float fSlow74 = std::min<float>(fConst86 / fSlow73, 3.4028235e+38f) + 1.0f;
		float fSlow75 = std::min<float>(fConst90 / fSlow73 * (((155.597f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 39] : 0.0f), 3.4028235e+38f);
		float fSlow76 = std::min<float>(fConst91 * fSlow73, 3.4028235e+38f);
		float fSlow77 = fConst94 + fConst95 * Ffi_marimba_faustpower2_f(std::sin(fConst92 * fSlow0));
		float fSlow78 = std::min<float>(fConst93 / fSlow77, 3.4028235e+38f) + 1.0f;
		float fSlow79 = std::min<float>(fConst97 / fSlow77 * (((153.166f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 38] : 0.0f), 3.4028235e+38f);
		float fSlow80 = std::min<float>(fConst98 * fSlow77, 3.4028235e+38f);
		float fSlow81 = fConst101 + fConst102 * Ffi_marimba_faustpower2_f(std::sin(fConst99 * fSlow0));
		float fSlow82 = std::min<float>(fConst100 / fSlow81, 3.4028235e+38f) + 1.0f;
		float fSlow83 = std::min<float>(fConst104 / fSlow81 * (((152.033f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 37] : 0.0f), 3.4028235e+38f);
		float fSlow84 = std::min<float>(fConst105 * fSlow81, 3.4028235e+38f);
		float fSlow85 = fConst108 + fConst109 * Ffi_marimba_faustpower2_f(std::sin(fConst106 * fSlow0));
		float fSlow86 = std::min<float>(fConst107 / fSlow85, 3.4028235e+38f) + 1.0f;
		float fSlow87 = std::min<float>(fConst111 / fSlow85 * (((149.438f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 36] : 0.0f), 3.4028235e+38f);
		float fSlow88 = std::min<float>(fConst112 * fSlow85, 3.4028235e+38f);
		float fSlow89 = fConst115 + fConst116 * Ffi_marimba_faustpower2_f(std::sin(fConst113 * fSlow0));
		float fSlow90 = std::min<float>(fConst114 / fSlow89, 3.4028235e+38f) + 1.0f;
		float fSlow91 = std::min<float>(fConst118 / fSlow89 * (((144.549f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 35] : 0.0f), 3.4028235e+38f);
		float fSlow92 = std::min<float>(fConst119 * fSlow89, 3.4028235e+38f);
		float fSlow93 = fConst122 + fConst123 * Ffi_marimba_faustpower2_f(std::sin(fConst120 * fSlow0));
		float fSlow94 = std::min<float>(fConst121 / fSlow93, 3.4028235e+38f) + 1.0f;
		float fSlow95 = std::min<float>(fConst125 / fSlow93 * (((133.477f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 34] : 0.0f), 3.4028235e+38f);
		float fSlow96 = std::min<float>(fConst126 * fSlow93, 3.4028235e+38f);
		float fSlow97 = fConst129 + fConst130 * Ffi_marimba_faustpower2_f(std::sin(fConst127 * fSlow0));
		float fSlow98 = std::min<float>(fConst128 / fSlow97, 3.4028235e+38f) + 1.0f;
		float fSlow99 = std::min<float>(fConst132 / fSlow97 * (((132.259f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 33] : 0.0f), 3.4028235e+38f);
		float fSlow100 = std::min<float>(fConst133 * fSlow97, 3.4028235e+38f);
		float fSlow101 = fConst136 + fConst137 * Ffi_marimba_faustpower2_f(std::sin(fConst134 * fSlow0));
		float fSlow102 = std::min<float>(fConst135 / fSlow101, 3.4028235e+38f) + 1.0f;
		float fSlow103 = std::min<float>(fConst139 / fSlow101 * (((129.982f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 32] : 0.0f), 3.4028235e+38f);
		float fSlow104 = std::min<float>(fConst140 * fSlow101, 3.4028235e+38f);
		float fSlow105 = fConst143 + fConst144 * Ffi_marimba_faustpower2_f(std::sin(fConst141 * fSlow0));
		float fSlow106 = std::min<float>(fConst142 / fSlow105, 3.4028235e+38f) + 1.0f;
		float fSlow107 = std::min<float>(fConst146 / fSlow105 * (((127.045f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 31] : 0.0f), 3.4028235e+38f);
		float fSlow108 = std::min<float>(fConst147 * fSlow105, 3.4028235e+38f);
		float fSlow109 = fConst150 + fConst151 * Ffi_marimba_faustpower2_f(std::sin(fConst148 * fSlow0));
		float fSlow110 = std::min<float>(fConst149 / fSlow109, 3.4028235e+38f) + 1.0f;
		float fSlow111 = std::min<float>(fConst153 / fSlow109 * (((119.356f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 30] : 0.0f), 3.4028235e+38f);
		float fSlow112 = std::min<float>(fConst154 * fSlow109, 3.4028235e+38f);
		float fSlow113 = fConst157 + fConst158 * Ffi_marimba_faustpower2_f(std::sin(fConst155 * fSlow0));
		float fSlow114 = std::min<float>(fConst156 / fSlow113, 3.4028235e+38f) + 1.0f;
		float fSlow115 = std::min<float>(fConst160 / fSlow113 * (((113.826f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 29] : 0.0f), 3.4028235e+38f);
		float fSlow116 = std::min<float>(fConst161 * fSlow113, 3.4028235e+38f);
		float fSlow117 = fConst164 + fConst165 * Ffi_marimba_faustpower2_f(std::sin(fConst162 * fSlow0));
		float fSlow118 = std::min<float>(fConst163 / fSlow117, 3.4028235e+38f) + 1.0f;
		float fSlow119 = std::min<float>(fConst167 / fSlow117 * (((112.069f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 28] : 0.0f), 3.4028235e+38f);
		float fSlow120 = std::min<float>(fConst168 * fSlow117, 3.4028235e+38f);
		float fSlow121 = fConst171 + fConst172 * Ffi_marimba_faustpower2_f(std::sin(fConst169 * fSlow0));
		float fSlow122 = std::min<float>(fConst170 / fSlow121, 3.4028235e+38f) + 1.0f;
		float fSlow123 = std::min<float>(fConst174 / fSlow121 * (((110.62f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 27] : 0.0f), 3.4028235e+38f);
		float fSlow124 = std::min<float>(fConst175 * fSlow121, 3.4028235e+38f);
		float fSlow125 = fConst178 + fConst179 * Ffi_marimba_faustpower2_f(std::sin(fConst176 * fSlow0));
		float fSlow126 = std::min<float>(fConst177 / fSlow125, 3.4028235e+38f) + 1.0f;
		float fSlow127 = std::min<float>(fConst181 / fSlow125 * (((97.4807f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 26] : 0.0f), 3.4028235e+38f);
		float fSlow128 = std::min<float>(fConst182 * fSlow125, 3.4028235e+38f);
		float fSlow129 = fConst185 + fConst186 * Ffi_marimba_faustpower2_f(std::sin(fConst183 * fSlow0));
		float fSlow130 = std::min<float>(fConst184 / fSlow129, 3.4028235e+38f) + 1.0f;
		float fSlow131 = std::min<float>(fConst188 / fSlow129 * (((95.1914f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 25] : 0.0f), 3.4028235e+38f);
		float fSlow132 = std::min<float>(fConst189 * fSlow129, 3.4028235e+38f);
		float fSlow133 = fConst192 + fConst193 * Ffi_marimba_faustpower2_f(std::sin(fConst190 * fSlow0));
		float fSlow134 = std::min<float>(fConst191 / fSlow133, 3.4028235e+38f) + 1.0f;
		float fSlow135 = std::min<float>(fConst195 / fSlow133 * (((92.9661f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 24] : 0.0f), 3.4028235e+38f);
		float fSlow136 = std::min<float>(fConst196 * fSlow133, 3.4028235e+38f);
		float fSlow137 = fConst199 + fConst200 * Ffi_marimba_faustpower2_f(std::sin(fConst197 * fSlow0));
		float fSlow138 = std::min<float>(fConst198 / fSlow137, 3.4028235e+38f) + 1.0f;
		float fSlow139 = std::min<float>(fConst202 / fSlow137 * (((89.978f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 23] : 0.0f), 3.4028235e+38f);
		float fSlow140 = std::min<float>(fConst203 * fSlow137, 3.4028235e+38f);
		float fSlow141 = fConst206 + fConst207 * Ffi_marimba_faustpower2_f(std::sin(fConst204 * fSlow0));
		float fSlow142 = std::min<float>(fConst205 / fSlow141, 3.4028235e+38f) + 1.0f;
		float fSlow143 = std::min<float>(fConst209 / fSlow141 * (((80.8375f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 22] : 0.0f), 3.4028235e+38f);
		float fSlow144 = std::min<float>(fConst210 * fSlow141, 3.4028235e+38f);
		float fSlow145 = fConst213 + fConst214 * Ffi_marimba_faustpower2_f(std::sin(fConst211 * fSlow0));
		float fSlow146 = std::min<float>(fConst212 / fSlow145, 3.4028235e+38f) + 1.0f;
		float fSlow147 = std::min<float>(fConst216 / fSlow145 * (((78.692f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 21] : 0.0f), 3.4028235e+38f);
		float fSlow148 = std::min<float>(fConst217 * fSlow145, 3.4028235e+38f);
		float fSlow149 = fConst220 + fConst221 * Ffi_marimba_faustpower2_f(std::sin(fConst218 * fSlow0));
		float fSlow150 = std::min<float>(fConst219 / fSlow149, 3.4028235e+38f) + 1.0f;
		float fSlow151 = std::min<float>(fConst223 / fSlow149 * (((74.5301f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 20] : 0.0f), 3.4028235e+38f);
		float fSlow152 = std::min<float>(fConst224 * fSlow149, 3.4028235e+38f);
		float fSlow153 = fConst227 + fConst228 * Ffi_marimba_faustpower2_f(std::sin(fConst225 * fSlow0));
		float fSlow154 = std::min<float>(fConst226 / fSlow153, 3.4028235e+38f) + 1.0f;
		float fSlow155 = std::min<float>(fConst230 / fSlow153 * (((66.9587f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 19] : 0.0f), 3.4028235e+38f);
		float fSlow156 = std::min<float>(fConst231 * fSlow153, 3.4028235e+38f);
		float fSlow157 = fConst234 + fConst235 * Ffi_marimba_faustpower2_f(std::sin(fConst232 * fSlow0));
		float fSlow158 = std::min<float>(fConst233 / fSlow157, 3.4028235e+38f) + 1.0f;
		float fSlow159 = std::min<float>(fConst237 / fSlow157 * (((65.3628f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 18] : 0.0f), 3.4028235e+38f);
		float fSlow160 = std::min<float>(fConst238 * fSlow157, 3.4028235e+38f);
		float fSlow161 = fConst241 + fConst242 * Ffi_marimba_faustpower2_f(std::sin(fConst239 * fSlow0));
		float fSlow162 = std::min<float>(fConst240 / fSlow161, 3.4028235e+38f) + 1.0f;
		float fSlow163 = std::min<float>(fConst244 / fSlow161 * (((63.5486f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 17] : 0.0f), 3.4028235e+38f);
		float fSlow164 = std::min<float>(fConst245 * fSlow161, 3.4028235e+38f);
		float fSlow165 = fConst248 + fConst249 * Ffi_marimba_faustpower2_f(std::sin(fConst246 * fSlow0));
		float fSlow166 = std::min<float>(fConst247 / fSlow165, 3.4028235e+38f) + 1.0f;
		float fSlow167 = std::min<float>(fConst251 / fSlow165 * (((58.286f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 16] : 0.0f), 3.4028235e+38f);
		float fSlow168 = std::min<float>(fConst252 * fSlow165, 3.4028235e+38f);
		float fSlow169 = fConst255 + fConst256 * Ffi_marimba_faustpower2_f(std::sin(fConst253 * fSlow0));
		float fSlow170 = std::min<float>(fConst254 / fSlow169, 3.4028235e+38f) + 1.0f;
		float fSlow171 = std::min<float>(fConst258 / fSlow169 * (((52.43f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 15] : 0.0f), 3.4028235e+38f);
		float fSlow172 = std::min<float>(fConst259 * fSlow169, 3.4028235e+38f);
		float fSlow173 = fConst262 + fConst263 * Ffi_marimba_faustpower2_f(std::sin(fConst260 * fSlow0));
		float fSlow174 = std::min<float>(fConst261 / fSlow173, 3.4028235e+38f) + 1.0f;
		float fSlow175 = std::min<float>(fConst265 / fSlow173 * (((51.019f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 14] : 0.0f), 3.4028235e+38f);
		float fSlow176 = std::min<float>(fConst266 * fSlow173, 3.4028235e+38f);
		float fSlow177 = fConst269 + fConst270 * Ffi_marimba_faustpower2_f(std::sin(fConst267 * fSlow0));
		float fSlow178 = std::min<float>(fConst268 / fSlow177, 3.4028235e+38f) + 1.0f;
		float fSlow179 = std::min<float>(fConst272 / fSlow177 * (((47.6439f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 13] : 0.0f), 3.4028235e+38f);
		float fSlow180 = std::min<float>(fConst273 * fSlow177, 3.4028235e+38f);
		float fSlow181 = fConst276 + fConst277 * Ffi_marimba_faustpower2_f(std::sin(fConst274 * fSlow0));
		float fSlow182 = std::min<float>(fConst275 / fSlow181, 3.4028235e+38f) + 1.0f;
		float fSlow183 = std::min<float>(fConst279 / fSlow181 * (((40.0634f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 12] : 0.0f), 3.4028235e+38f);
		float fSlow184 = std::min<float>(fConst280 * fSlow181, 3.4028235e+38f);
		float fSlow185 = fConst283 + fConst284 * Ffi_marimba_faustpower2_f(std::sin(fConst281 * fSlow0));
		float fSlow186 = std::min<float>(fConst282 / fSlow185, 3.4028235e+38f) + 1.0f;
		float fSlow187 = std::min<float>(fConst286 / fSlow185 * (((37.8703f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 11] : 0.0f), 3.4028235e+38f);
		float fSlow188 = std::min<float>(fConst287 * fSlow185, 3.4028235e+38f);
		float fSlow189 = fConst290 + fConst291 * Ffi_marimba_faustpower2_f(std::sin(fConst288 * fSlow0));
		float fSlow190 = std::min<float>(fConst289 / fSlow189, 3.4028235e+38f) + 1.0f;
		float fSlow191 = std::min<float>(fConst293 / fSlow189 * (((37.0728f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 10] : 0.0f), 3.4028235e+38f);
		float fSlow192 = std::min<float>(fConst294 * fSlow189, 3.4028235e+38f);
		float fSlow193 = fConst297 + fConst298 * Ffi_marimba_faustpower2_f(std::sin(fConst295 * fSlow0));
		float fSlow194 = std::min<float>(fConst296 / fSlow193, 3.4028235e+38f) + 1.0f;
		float fSlow195 = std::min<float>(fConst300 / fSlow193 * (((28.9944f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 9] : 0.0f), 3.4028235e+38f);
		float fSlow196 = std::min<float>(fConst301 * fSlow193, 3.4028235e+38f);
		float fSlow197 = fConst304 + fConst305 * Ffi_marimba_faustpower2_f(std::sin(fConst302 * fSlow0));
		float fSlow198 = std::min<float>(fConst303 / fSlow197, 3.4028235e+38f) + 1.0f;
		float fSlow199 = std::min<float>(fConst307 / fSlow197 * (((26.1775f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 8] : 0.0f), 3.4028235e+38f);
		float fSlow200 = std::min<float>(fConst308 * fSlow197, 3.4028235e+38f);
		float fSlow201 = fConst311 + fConst312 * Ffi_marimba_faustpower2_f(std::sin(fConst309 * fSlow0));
		float fSlow202 = std::min<float>(fConst310 / fSlow201, 3.4028235e+38f) + 1.0f;
		float fSlow203 = std::min<float>(fConst314 / fSlow201 * (((21.0102f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 7] : 0.0f), 3.4028235e+38f);
		float fSlow204 = std::min<float>(fConst315 * fSlow201, 3.4028235e+38f);
		float fSlow205 = fConst318 + fConst319 * Ffi_marimba_faustpower2_f(std::sin(fConst316 * fSlow0));
		float fSlow206 = std::min<float>(fConst317 / fSlow205, 3.4028235e+38f) + 1.0f;
		float fSlow207 = std::min<float>(fConst321 / fSlow205 * (((18.384f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 6] : 0.0f), 3.4028235e+38f);
		float fSlow208 = std::min<float>(fConst322 * fSlow205, 3.4028235e+38f);
		float fSlow209 = fConst325 + fConst326 * Ffi_marimba_faustpower2_f(std::sin(fConst323 * fSlow0));
		float fSlow210 = std::min<float>(fConst324 / fSlow209, 3.4028235e+38f) + 1.0f;
		float fSlow211 = std::min<float>(fConst328 / fSlow209 * (((14.1169f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 5] : 0.0f), 3.4028235e+38f);
		float fSlow212 = std::min<float>(fConst329 * fSlow209, 3.4028235e+38f);
		float fSlow213 = fConst332 + fConst333 * Ffi_marimba_faustpower2_f(std::sin(fConst330 * fSlow0));
		float fSlow214 = std::min<float>(fConst331 / fSlow213, 3.4028235e+38f) + 1.0f;
		float fSlow215 = std::min<float>(fConst335 / fSlow213 * (((9.44778f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 4] : 0.0f), 3.4028235e+38f);
		float fSlow216 = std::min<float>(fConst336 * fSlow213, 3.4028235e+38f);
		float fSlow217 = fConst339 + fConst340 * Ffi_marimba_faustpower2_f(std::sin(fConst337 * fSlow0));
		float fSlow218 = std::min<float>(fConst338 / fSlow217, 3.4028235e+38f) + 1.0f;
		float fSlow219 = std::min<float>(fConst342 / fSlow217 * (((8.06313f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 3] : 0.0f), 3.4028235e+38f);
		float fSlow220 = std::min<float>(fConst343 * fSlow217, 3.4028235e+38f);
		float fSlow221 = fConst346 + fConst347 * Ffi_marimba_faustpower2_f(std::sin(fConst344 * fSlow0));
		float fSlow222 = std::min<float>(fConst345 / fSlow221, 3.4028235e+38f) + 1.0f;
		float fSlow223 = std::min<float>(fConst349 / fSlow221 * (((3.83469f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 2] : 0.0f), 3.4028235e+38f);
		float fSlow224 = std::min<float>(fConst350 * fSlow221, 3.4028235e+38f);
		float fSlow225 = fConst353 + fConst354 * Ffi_marimba_faustpower2_f(std::sin(fConst351 * fSlow0));
		float fSlow226 = std::min<float>(fConst352 / fSlow225, 3.4028235e+38f) + 1.0f;
		float fSlow227 = std::min<float>(fConst356 / fSlow225 * (((3.31356f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 1] : 0.0f), 3.4028235e+38f);
		float fSlow228 = std::min<float>(fConst357 * fSlow225, 3.4028235e+38f);
		float fSlow229 = fConst359 + fConst360 * Ffi_marimba_faustpower2_f(std::sin(fConst15 * fSlow0));
		float fSlow230 = std::min<float>(fConst358 / fSlow229, 3.4028235e+38f) + 1.0f;
		float fSlow231 = std::min<float>(fConst362 / fSlow229 * ((fSlow0 < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27] : 0.0f), 3.4028235e+38f);
		float fSlow232 = std::min<float>(fConst363 * fSlow229, 3.4028235e+38f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iRec0[0] = 0;
			fRec4[0] = fConst1 * (fRec4[1] + std::min<float>(3.4028235e+38f, fRec3[2] - fRec3[1]));
			float fTemp0 = 0.99f * (fRec4[0] + fRec3[1]) + float(iRec0[1]);
			fVec0[IOTA0 & 2047] = fTemp0;
			fRec2[0] = fSlow24 * (fSlow10 * (fSlow11 * (fSlow23 * fVec0[(IOTA0 - iSlow22) & 2047] + fSlow21 * fVec0[(IOTA0 - iSlow20) & 2047]) - fSlow19 * fVec0[(IOTA0 - iSlow18) & 2047]) + fSlow17 * fVec0[(IOTA0 - iSlow16) & 2047]) - fSlow15 * fVec0[(IOTA0 - iSlow8) & 2047];
			fRec5[0] = fRec5[1] + fRec6[1];
			fVec1[0] = fSlow29;
			iRec7[0] = (iRec7[1] + (iRec7[1] > 0)) * (fSlow29 <= fVec1[1]) + (fSlow29 > fVec1[1]);
			float fTemp1 = fConst14 * float(iRec7[0]);
			iRec15[0] = 1103515245 * iRec15[1] + 12345;
			float fTemp2 = 4.656613e-10f * float(iRec15[0]);
			float fTemp3 = fTemp2 - (fConst17 * fRec11[1] + fRec12[1]);
			fRec11[0] = fRec11[1] + fConst19 * fTemp3;
			float fTemp4 = fRec11[1] + fConst18 * fTemp3;
			fRec12[0] = fRec12[1] + fConst20 * fTemp4;
			float fRec13 = fTemp4;
			float fRec14 = fRec12[1] + fConst16 * fTemp4;
			float fTemp5 = fRec14 + 1.4142135f * fRec13;
			float fTemp6 = fTemp2 - (fTemp5 + fSlow31 * fRec8[1] + fRec9[1]);
			fRec8[0] = fRec8[1] + fSlow33 * fTemp6;
			float fTemp7 = fRec8[1] + fSlow32 * fTemp6;
			fRec9[0] = fRec9[1] + fSlow34 * fTemp7;
			float fRec10 = fRec9[1] + fSlow30 * fTemp7;
			float fTemp8 = fSlow35 * fRec10 * std::max<float>(0.0f, std::min<float>(fTemp1, 2.0f - fTemp1));
			fVec2[0] = fTemp8;
			float fTemp9 = fTemp8 + fVec2[1];
			fRec6[0] = fRec6[1] + fSlow36 * (fTemp9 * fSlow28 - (fRec5[1] + fSlow26 * fRec6[1]));
			fRec16[0] = fRec16[1] + fRec17[1];
			fRec17[0] = fRec17[1] + fSlow40 * (fTemp9 * fSlow39 - (fRec16[1] + fSlow38 * fRec17[1]));
			fRec18[0] = fRec18[1] + fRec19[1];
			fRec19[0] = fRec19[1] + fSlow44 * (fTemp9 * fSlow43 - (fRec18[1] + fSlow42 * fRec19[1]));
			fRec20[0] = fRec20[1] + fRec21[1];
			fRec21[0] = fRec21[1] + fSlow48 * (fTemp9 * fSlow47 - (fRec20[1] + fSlow46 * fRec21[1]));
			fRec22[0] = fRec22[1] + fRec23[1];
			fRec23[0] = fRec23[1] + fSlow52 * (fTemp9 * fSlow51 - (fRec22[1] + fSlow50 * fRec23[1]));
			fRec24[0] = fRec24[1] + fRec25[1];
			fRec25[0] = fRec25[1] + fSlow56 * (fTemp9 * fSlow55 - (fRec24[1] + fSlow54 * fRec25[1]));
			fRec26[0] = fRec26[1] + fRec27[1];
			fRec27[0] = fRec27[1] + fSlow60 * (fTemp9 * fSlow59 - (fRec26[1] + fSlow58 * fRec27[1]));
			fRec28[0] = fRec28[1] + fRec29[1];
			fRec29[0] = fRec29[1] + fSlow64 * (fTemp9 * fSlow63 - (fRec28[1] + fSlow62 * fRec29[1]));
			fRec30[0] = fRec30[1] + fRec31[1];
			fRec31[0] = fRec31[1] + fSlow68 * (fTemp9 * fSlow67 - (fRec30[1] + fSlow66 * fRec31[1]));
			fRec32[0] = fRec32[1] + fRec33[1];
			fRec33[0] = fRec33[1] + fSlow72 * (fTemp9 * fSlow71 - (fRec32[1] + fSlow70 * fRec33[1]));
			fRec34[0] = fRec34[1] + fRec35[1];
			fRec35[0] = fRec35[1] + fSlow76 * (fTemp9 * fSlow75 - (fRec34[1] + fSlow74 * fRec35[1]));
			fRec36[0] = fRec36[1] + fRec37[1];
			fRec37[0] = fRec37[1] + fSlow80 * (fTemp9 * fSlow79 - (fRec36[1] + fSlow78 * fRec37[1]));
			fRec38[0] = fRec38[1] + fRec39[1];
			fRec39[0] = fRec39[1] + fSlow84 * (fTemp9 * fSlow83 - (fRec38[1] + fSlow82 * fRec39[1]));
			fRec40[0] = fRec40[1] + fRec41[1];
			fRec41[0] = fRec41[1] + fSlow88 * (fTemp9 * fSlow87 - (fRec40[1] + fSlow86 * fRec41[1]));
			fRec42[0] = fRec42[1] + fRec43[1];
			fRec43[0] = fRec43[1] + fSlow92 * (fTemp9 * fSlow91 - (fRec42[1] + fSlow90 * fRec43[1]));
			fRec44[0] = fRec44[1] + fRec45[1];
			fRec45[0] = fRec45[1] + fSlow96 * (fTemp9 * fSlow95 - (fRec44[1] + fSlow94 * fRec45[1]));
			fRec46[0] = fRec46[1] + fRec47[1];
			fRec47[0] = fRec47[1] + fSlow100 * (fTemp9 * fSlow99 - (fRec46[1] + fSlow98 * fRec47[1]));
			fRec48[0] = fRec48[1] + fRec49[1];
			fRec49[0] = fRec49[1] + fSlow104 * (fTemp9 * fSlow103 - (fRec48[1] + fSlow102 * fRec49[1]));
			fRec50[0] = fRec50[1] + fRec51[1];
			fRec51[0] = fRec51[1] + fSlow108 * (fTemp9 * fSlow107 - (fRec50[1] + fSlow106 * fRec51[1]));
			fRec52[0] = fRec52[1] + fRec53[1];
			fRec53[0] = fRec53[1] + fSlow112 * (fTemp9 * fSlow111 - (fRec52[1] + fSlow110 * fRec53[1]));
			fRec54[0] = fRec54[1] + fRec55[1];
			fRec55[0] = fRec55[1] + fSlow116 * (fTemp9 * fSlow115 - (fRec54[1] + fSlow114 * fRec55[1]));
			fRec56[0] = fRec56[1] + fRec57[1];
			fRec57[0] = fRec57[1] + fSlow120 * (fTemp9 * fSlow119 - (fRec56[1] + fSlow118 * fRec57[1]));
			fRec58[0] = fRec58[1] + fRec59[1];
			fRec59[0] = fRec59[1] + fSlow124 * (fTemp9 * fSlow123 - (fRec58[1] + fSlow122 * fRec59[1]));
			fRec60[0] = fRec60[1] + fRec61[1];
			fRec61[0] = fRec61[1] + fSlow128 * (fTemp9 * fSlow127 - (fRec60[1] + fSlow126 * fRec61[1]));
			fRec62[0] = fRec62[1] + fRec63[1];
			fRec63[0] = fRec63[1] + fSlow132 * (fTemp9 * fSlow131 - (fRec62[1] + fSlow130 * fRec63[1]));
			fRec64[0] = fRec64[1] + fRec65[1];
			fRec65[0] = fRec65[1] + fSlow136 * (fTemp9 * fSlow135 - (fRec64[1] + fSlow134 * fRec65[1]));
			fRec66[0] = fRec66[1] + fRec67[1];
			fRec67[0] = fRec67[1] + fSlow140 * (fTemp9 * fSlow139 - (fRec66[1] + fSlow138 * fRec67[1]));
			fRec68[0] = fRec68[1] + fRec69[1];
			fRec69[0] = fRec69[1] + fSlow144 * (fTemp9 * fSlow143 - (fRec68[1] + fSlow142 * fRec69[1]));
			fRec70[0] = fRec70[1] + fRec71[1];
			fRec71[0] = fRec71[1] + fSlow148 * (fTemp9 * fSlow147 - (fRec70[1] + fSlow146 * fRec71[1]));
			fRec72[0] = fRec72[1] + fRec73[1];
			fRec73[0] = fRec73[1] + fSlow152 * (fTemp9 * fSlow151 - (fRec72[1] + fSlow150 * fRec73[1]));
			fRec74[0] = fRec74[1] + fRec75[1];
			fRec75[0] = fRec75[1] + fSlow156 * (fTemp9 * fSlow155 - (fRec74[1] + fSlow154 * fRec75[1]));
			fRec76[0] = fRec76[1] + fRec77[1];
			fRec77[0] = fRec77[1] + fSlow160 * (fTemp9 * fSlow159 - (fRec76[1] + fSlow158 * fRec77[1]));
			fRec78[0] = fRec78[1] + fRec79[1];
			fRec79[0] = fRec79[1] + fSlow164 * (fTemp9 * fSlow163 - (fRec78[1] + fSlow162 * fRec79[1]));
			fRec80[0] = fRec80[1] + fRec81[1];
			fRec81[0] = fRec81[1] + fSlow168 * (fTemp9 * fSlow167 - (fRec80[1] + fSlow166 * fRec81[1]));
			fRec82[0] = fRec82[1] + fRec83[1];
			fRec83[0] = fRec83[1] + fSlow172 * (fTemp9 * fSlow171 - (fRec82[1] + fSlow170 * fRec83[1]));
			fRec84[0] = fRec84[1] + fRec85[1];
			fRec85[0] = fRec85[1] + fSlow176 * (fTemp9 * fSlow175 - (fRec84[1] + fSlow174 * fRec85[1]));
			fRec86[0] = fRec86[1] + fRec87[1];
			fRec87[0] = fRec87[1] + fSlow180 * (fTemp9 * fSlow179 - (fRec86[1] + fSlow178 * fRec87[1]));
			fRec88[0] = fRec88[1] + fRec89[1];
			fRec89[0] = fRec89[1] + fSlow184 * (fTemp9 * fSlow183 - (fRec88[1] + fSlow182 * fRec89[1]));
			fRec90[0] = fRec90[1] + fRec91[1];
			fRec91[0] = fRec91[1] + fSlow188 * (fTemp9 * fSlow187 - (fRec90[1] + fSlow186 * fRec91[1]));
			fRec92[0] = fRec92[1] + fRec93[1];
			fRec93[0] = fRec93[1] + fSlow192 * (fTemp9 * fSlow191 - (fRec92[1] + fSlow190 * fRec93[1]));
			fRec94[0] = fRec94[1] + fRec95[1];
			fRec95[0] = fRec95[1] + fSlow196 * (fTemp9 * fSlow195 - (fRec94[1] + fSlow194 * fRec95[1]));
			fRec96[0] = fRec96[1] + fRec97[1];
			fRec97[0] = fRec97[1] + fSlow200 * (fTemp9 * fSlow199 - (fRec96[1] + fSlow198 * fRec97[1]));
			fRec98[0] = fRec98[1] + fRec99[1];
			fRec99[0] = fRec99[1] + fSlow204 * (fTemp9 * fSlow203 - (fRec98[1] + fSlow202 * fRec99[1]));
			fRec100[0] = fRec100[1] + fRec101[1];
			fRec101[0] = fRec101[1] + fSlow208 * (fTemp9 * fSlow207 - (fRec100[1] + fSlow206 * fRec101[1]));
			fRec102[0] = fRec102[1] + fRec103[1];
			fRec103[0] = fRec103[1] + fSlow212 * (fTemp9 * fSlow211 - (fRec102[1] + fSlow210 * fRec103[1]));
			fRec104[0] = fRec104[1] + fRec105[1];
			fRec105[0] = fRec105[1] + fSlow216 * (fTemp9 * fSlow215 - (fRec104[1] + fSlow214 * fRec105[1]));
			fRec106[0] = fRec106[1] + fRec107[1];
			fRec107[0] = fRec107[1] + fSlow220 * (fTemp9 * fSlow219 - (fRec106[1] + fSlow218 * fRec107[1]));
			fRec108[0] = fRec108[1] + fRec109[1];
			fRec109[0] = fRec109[1] + fSlow224 * (fTemp9 * fSlow223 - (fRec108[1] + fSlow222 * fRec109[1]));
			fRec110[0] = fRec110[1] + fRec111[1];
			fRec111[0] = fRec111[1] + fSlow228 * (fTemp9 * fSlow227 - (fRec110[1] + fSlow226 * fRec111[1]));
			fRec112[0] = fRec112[1] + fRec113[1];
			fRec113[0] = fRec113[1] + fSlow232 * (fSlow231 * fTemp9 - (fRec112[1] + fSlow230 * fRec113[1]));
			fVec3[0] = fRec113[0] + fRec111[0] + fRec109[0] + fRec107[0] + fRec105[0] + fRec103[0] + fRec101[0] + fRec99[0] + fRec97[0] + fRec95[0] + fRec93[0] + fRec91[0] + fRec89[0] + fRec87[0] + fRec85[0] + fRec83[0] + fRec81[0] + fRec79[0] + fRec77[0] + fRec75[0] + fRec73[0] + fRec71[0] + fRec69[0] + fRec67[0] + fRec65[0] + fRec63[0] + fRec61[0] + fRec59[0] + fRec57[0] + fRec55[0] + fRec53[0] + fRec51[0] + fRec49[0] + fRec47[0] + fRec45[0] + fRec43[0] + fRec41[0] + fRec39[0] + fRec37[0] + fRec35[0] + fRec33[0] + fRec31[0] + fRec29[0] + fRec27[0] + fRec25[0] + fRec23[0] + fRec21[0] + fRec19[0] + fRec17[0] + fRec6[0];
			fRec114[0] = fConst1 * (fRec114[1] + std::min<float>(3.4028235e+38f, fRec2[2] - fRec2[1]));
			float fTemp10 = 0.99f * (fRec114[0] + fRec2[1]) + 0.02f * fVec3[1];
			fVec4[IOTA0 & 2047] = fTemp10;
			fRec3[0] = fSlow24 * (fSlow10 * (fSlow11 * (fSlow23 * fVec4[(IOTA0 - iSlow22) & 2047] + fSlow21 * fVec4[(IOTA0 - iSlow20) & 2047]) - fSlow19 * fVec4[(IOTA0 - iSlow18) & 2047]) + fSlow17 * fVec4[(IOTA0 - iSlow16) & 2047]) - fSlow15 * fVec4[(IOTA0 - iSlow8) & 2047];
			float fRec1 = fRec3[0];
			output0[i0] = FAUSTFLOAT(fRec1);
			iRec0[1] = iRec0[0];
			fRec4[1] = fRec4[0];
			IOTA0 = IOTA0 + 1;
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec5[1] = fRec5[0];
			fVec1[1] = fVec1[0];
			iRec7[1] = iRec7[0];
			iRec15[1] = iRec15[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fVec2[1] = fVec2[0];
			fRec6[1] = fRec6[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
			fRec47[1] = fRec47[0];
			fRec48[1] = fRec48[0];
			fRec49[1] = fRec49[0];
			fRec50[1] = fRec50[0];
			fRec51[1] = fRec51[0];
			fRec52[1] = fRec52[0];
			fRec53[1] = fRec53[0];
			fRec54[1] = fRec54[0];
			fRec55[1] = fRec55[0];
			fRec56[1] = fRec56[0];
			fRec57[1] = fRec57[0];
			fRec58[1] = fRec58[0];
			fRec59[1] = fRec59[0];
			fRec60[1] = fRec60[0];
			fRec61[1] = fRec61[0];
			fRec62[1] = fRec62[0];
			fRec63[1] = fRec63[0];
			fRec64[1] = fRec64[0];
			fRec65[1] = fRec65[0];
			fRec66[1] = fRec66[0];
			fRec67[1] = fRec67[0];
			fRec68[1] = fRec68[0];
			fRec69[1] = fRec69[0];
			fRec70[1] = fRec70[0];
			fRec71[1] = fRec71[0];
			fRec72[1] = fRec72[0];
			fRec73[1] = fRec73[0];
			fRec74[1] = fRec74[0];
			fRec75[1] = fRec75[0];
			fRec76[1] = fRec76[0];
			fRec77[1] = fRec77[0];
			fRec78[1] = fRec78[0];
			fRec79[1] = fRec79[0];
			fRec80[1] = fRec80[0];
			fRec81[1] = fRec81[0];
			fRec82[1] = fRec82[0];
			fRec83[1] = fRec83[0];
			fRec84[1] = fRec84[0];
			fRec85[1] = fRec85[0];
			fRec86[1] = fRec86[0];
			fRec87[1] = fRec87[0];
			fRec88[1] = fRec88[0];
			fRec89[1] = fRec89[0];
			fRec90[1] = fRec90[0];
			fRec91[1] = fRec91[0];
			fRec92[1] = fRec92[0];
			fRec93[1] = fRec93[0];
			fRec94[1] = fRec94[0];
			fRec95[1] = fRec95[0];
			fRec96[1] = fRec96[0];
			fRec97[1] = fRec97[0];
			fRec98[1] = fRec98[0];
			fRec99[1] = fRec99[0];
			fRec100[1] = fRec100[0];
			fRec101[1] = fRec101[0];
			fRec102[1] = fRec102[0];
			fRec103[1] = fRec103[0];
			fRec104[1] = fRec104[0];
			fRec105[1] = fRec105[0];
			fRec106[1] = fRec106[0];
			fRec107[1] = fRec107[0];
			fRec108[1] = fRec108[0];
			fRec109[1] = fRec109[0];
			fRec110[1] = fRec110[0];
			fRec111[1] = fRec111[0];
			fRec112[1] = fRec112[0];
			fRec113[1] = fRec113[0];
			fVec3[1] = fVec3[0];
			fRec114[1] = fRec114[0];
			fRec3[2] = fRec3[1];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFfi_marimba()    { return new Ffi_marimba(); }

/* link with : "" */
static float Ffi_djembe_faustpower2_f(float value) {
	return value * value;
}
class Ffi_djembe : public dsp {
 private:
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	FAUSTFLOAT fHslider2;
	int iRec10[2];
	float fRec6[2];
	float fRec7[2];
	float fRec3[2];
	float fRec4[2];
	FAUSTFLOAT fHslider3;
	float fVec1[2];
	float fConst7;
	float fConst8;
	float fRec1[2];
	float fRec11[2];
	float fConst9;
	float fConst10;
	float fConst11;
	float fConst13;
	float fConst14;
	float fRec12[2];
	float fRec13[2];
	float fConst15;
	float fConst16;
	float fConst17;
	float fConst19;
	float fConst20;
	float fRec14[2];
	float fRec15[2];
	float fConst21;
	float fConst22;
	float fConst23;
	float fConst25;
	float fConst26;
	float fRec16[2];
	float fRec17[2];
	float fConst27;
	float fConst28;
	float fConst29;
	float fConst31;
	float fConst32;
	float fRec18[2];
	float fRec19[2];
	float fConst33;
	float fConst34;
	float fConst35;
	float fConst37;
	float fConst38;
	float fRec20[2];
	float fRec21[2];
	float fConst39;
	float fConst40;
	float fConst41;
	float fConst43;
	float fConst44;
	float fRec22[2];
	float fRec23[2];
	float fConst45;
	float fConst46;
	float fConst47;
	float fConst49;
	float fConst50;
	float fRec24[2];
	float fRec25[2];
	float fConst51;
	float fConst52;
	float fConst53;
	float fConst55;
	float fConst56;
	float fRec26[2];
	float fRec27[2];
	float fConst57;
	float fConst58;
	float fConst59;
	float fConst61;
	float fConst62;
	float fRec28[2];
	float fRec29[2];
	float fConst63;
	float fConst64;
	float fConst65;
	float fConst67;
	float fConst68;
	float fRec30[2];
	float fRec31[2];
	float fConst69;
	float fConst70;
	float fConst71;
	float fConst73;
	float fConst74;
	float fRec32[2];
	float fRec33[2];
	float fConst75;
	float fConst76;
	float fConst77;
	float fConst79;
	float fConst80;
	float fRec34[2];
	float fRec35[2];
	float fConst81;
	float fConst82;
	float fConst83;
	float fConst85;
	float fConst86;
	float fRec36[2];
	float fRec37[2];
	float fConst87;
	float fConst88;
	float fConst89;
	float fConst91;
	float fConst92;
	float fRec38[2];
	float fRec39[2];
	float fConst93;
	float fConst94;
	float fConst95;
	float fConst97;
	float fConst98;
	float fRec40[2];
	float fRec41[2];
	float fConst99;
	float fConst100;
	float fConst101;
	float fConst103;
	float fConst104;
	float fRec42[2];
	float fRec43[2];
	float fConst105;
	float fConst106;
	float fConst107;
	float fConst109;
	float fConst110;
	float fRec44[2];
	float fRec45[2];
	float fConst111;
	float fConst112;
	float fConst113;
	float fConst115;
	float fConst116;
	float fRec46[2];
	float fRec47[2];
	float fConst117;
	float fConst118;
	float fConst119;
	float fConst121;
	float fConst122;
	float fRec48[2];
 public:
	Ffi_djembe() {}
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
		fConst2 = tanhf(115.12926f / fConst0);
		fConst3 = Ffi_djembe_faustpower2_f(fConst2);
		fConst4 = 1.0f - fConst3;
		fConst5 = 0.002f * fConst0;
		float fConst6 = Ffi_djembe_faustpower2_f(fConst2 + 1.0f);
		fConst7 = 27.5625f * (fConst6 / fConst0);
		fConst8 = 4.0f / fConst6;
		fConst9 = tanhf(57.56463f / fConst0);
		fConst10 = Ffi_djembe_faustpower2_f(fConst9);
		fConst11 = 1.0f - fConst10;
		float fConst12 = Ffi_djembe_faustpower2_f(fConst9 + 1.0f);
		fConst13 = 30.540167f * (fConst12 / fConst0);
		fConst14 = 4.0f / fConst12;
		fConst15 = tanhf(38.37642f / fConst0);
		fConst16 = Ffi_djembe_faustpower2_f(fConst15);
		fConst17 = 1.0f - fConst16;
		float fConst18 = Ffi_djembe_faustpower2_f(fConst15 + 1.0f);
		fConst19 = 34.02778f * (fConst18 / fConst0);
		fConst20 = 4.0f / fConst18;
		fConst21 = tanhf(28.782314f / fConst0);
		fConst22 = Ffi_djembe_faustpower2_f(fConst21);
		fConst23 = 1.0f - fConst22;
		float fConst24 = Ffi_djembe_faustpower2_f(fConst21 + 1.0f);
		fConst25 = 38.14879f * (fConst24 / fConst0);
		fConst26 = 4.0f / fConst24;
		fConst27 = tanhf(23.02585f / fConst0);
		fConst28 = Ffi_djembe_faustpower2_f(fConst27);
		fConst29 = 1.0f - fConst28;
		float fConst30 = Ffi_djembe_faustpower2_f(fConst27 + 1.0f);
		fConst31 = 43.066406f * (fConst30 / fConst0);
		fConst32 = 4.0f / fConst30;
		fConst33 = tanhf(19.18821f / fConst0);
		fConst34 = Ffi_djembe_faustpower2_f(fConst33);
		fConst35 = 1.0f - fConst34;
		float fConst36 = Ffi_djembe_faustpower2_f(fConst33 + 1.0f);
		fConst37 = 49.0f * (fConst36 / fConst0);
		fConst38 = 4.0f / fConst36;
		fConst39 = tanhf(16.447037f / fConst0);
		fConst40 = Ffi_djembe_faustpower2_f(fConst39);
		fConst41 = 1.0f - fConst40;
		float fConst42 = Ffi_djembe_faustpower2_f(fConst39 + 1.0f);
		fConst43 = 56.25f * (fConst42 / fConst0);
		fConst44 = 4.0f / fConst42;
		fConst45 = tanhf(14.391157f / fConst0);
		fConst46 = Ffi_djembe_faustpower2_f(fConst45);
		fConst47 = 1.0f - fConst46;
		float fConst48 = Ffi_djembe_faustpower2_f(fConst45 + 1.0f);
		fConst49 = 65.23669f * (fConst48 / fConst0);
		fConst50 = 4.0f / fConst48;
		fConst51 = tanhf(12.792139f / fConst0);
		fConst52 = Ffi_djembe_faustpower2_f(fConst51);
		fConst53 = 1.0f - fConst52;
		float fConst54 = Ffi_djembe_faustpower2_f(fConst51 + 1.0f);
		fConst55 = 76.5625f * (fConst54 / fConst0);
		fConst56 = 4.0f / fConst54;
		fConst57 = tanhf(11.512925f / fConst0);
		fConst58 = Ffi_djembe_faustpower2_f(fConst57);
		fConst59 = 1.0f - fConst58;
		float fConst60 = Ffi_djembe_faustpower2_f(fConst57 + 1.0f);
		fConst61 = 91.1157f * (fConst60 / fConst0);
		fConst62 = 4.0f / fConst60;
		fConst63 = tanhf(10.466296f / fConst0);
		fConst64 = Ffi_djembe_faustpower2_f(fConst63);
		fConst65 = 1.0f - fConst64;
		float fConst66 = Ffi_djembe_faustpower2_f(fConst63 + 1.0f);
		fConst67 = 110.25f * (fConst66 / fConst0);
		fConst68 = 4.0f / fConst66;
		fConst69 = tanhf(9.594105f / fConst0);
		fConst70 = Ffi_djembe_faustpower2_f(fConst69);
		fConst71 = 1.0f - fConst70;
		float fConst72 = Ffi_djembe_faustpower2_f(fConst69 + 1.0f);
		fConst73 = 136.11111f * (fConst72 / fConst0);
		fConst74 = 4.0f / fConst72;
		fConst75 = tanhf(8.856096f / fConst0);
		fConst76 = Ffi_djembe_faustpower2_f(fConst75);
		fConst77 = 1.0f - fConst76;
		float fConst78 = Ffi_djembe_faustpower2_f(fConst75 + 1.0f);
		fConst79 = 172.26562f * (fConst78 / fConst0);
		fConst80 = 4.0f / fConst78;
		fConst81 = tanhf(8.223518f / fConst0);
		fConst82 = Ffi_djembe_faustpower2_f(fConst81);
		fConst83 = 1.0f - fConst82;
		float fConst84 = Ffi_djembe_faustpower2_f(fConst81 + 1.0f);
		fConst85 = 225.0f * (fConst84 / fConst0);
		fConst86 = 4.0f / fConst84;
		fConst87 = tanhf(7.6752834f / fConst0);
		fConst88 = Ffi_djembe_faustpower2_f(fConst87);
		fConst89 = 1.0f - fConst88;
		float fConst90 = Ffi_djembe_faustpower2_f(fConst87 + 1.0f);
		fConst91 = 306.25f * (fConst90 / fConst0);
		fConst92 = 4.0f / fConst90;
		fConst93 = tanhf(7.1955786f / fConst0);
		fConst94 = Ffi_djembe_faustpower2_f(fConst93);
		fConst95 = 1.0f - fConst94;
		float fConst96 = Ffi_djembe_faustpower2_f(fConst93 + 1.0f);
		fConst97 = 441.0f * (fConst96 / fConst0);
		fConst98 = 4.0f / fConst96;
		fConst99 = tanhf(6.7723093f / fConst0);
		fConst100 = Ffi_djembe_faustpower2_f(fConst99);
		fConst101 = 1.0f - fConst100;
		float fConst102 = Ffi_djembe_faustpower2_f(fConst99 + 1.0f);
		fConst103 = 689.0625f * (fConst102 / fConst0);
		fConst104 = 4.0f / fConst102;
		fConst105 = tanhf(6.3960695f / fConst0);
		fConst106 = Ffi_djembe_faustpower2_f(fConst105);
		fConst107 = 1.0f - fConst106;
		float fConst108 = Ffi_djembe_faustpower2_f(fConst105 + 1.0f);
		fConst109 = 1225.0f * (fConst108 / fConst0);
		fConst110 = 4.0f / fConst108;
		fConst111 = tanhf(6.0594344f / fConst0);
		fConst112 = Ffi_djembe_faustpower2_f(fConst111);
		fConst113 = 1.0f - fConst112;
		float fConst114 = Ffi_djembe_faustpower2_f(fConst111 + 1.0f);
		fConst115 = 2756.25f * (fConst114 / fConst0);
		fConst116 = 4.0f / fConst114;
		fConst117 = tanhf(5.7564626f / fConst0);
		fConst118 = Ffi_djembe_faustpower2_f(fConst117);
		fConst119 = 1.0f - fConst118;
		float fConst120 = Ffi_djembe_faustpower2_f(fConst117 + 1.0f);
		fConst121 = 11025.0f * (fConst120 / fConst0);
		fConst122 = 4.0f / fConst120;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.3f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec10[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec1[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec1[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec11[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec13[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec14[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec15[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec16[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec17[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec18[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec19[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec20[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec21[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec22[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec23[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec24[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec25[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec26[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec27[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec28[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec29[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec30[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec31[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec32[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec33[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec34[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec35[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec36[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec37[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec38[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec39[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec40[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec41[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec42[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec43[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec44[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec45[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec46[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec47[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec48[l47] = 0.0f;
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
	virtual Ffi_djembe* clone() {
		return new Ffi_djembe();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Strike at", &fHslider2, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Sharp", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00495f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst3 + fConst4 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 3.8e+03f)));
		float fSlow2 = std::min<float>(fConst2 / fSlow1, 3.4028235e+38f) + 1.0f;
		float fSlow3 = float(fButton0);
		float fSlow4 = 1.0f / std::max<float>(1.0f, fConst5 * float(fHslider1));
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * (1.5e+04f * fSlow5 + 5e+02f), 1.5676547f)));
		float fSlow7 = fSlow6 + 1.4142135f;
		float fSlow8 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * (5e+02f * fSlow5 + 4e+01f), 1.5676547f)));
		float fSlow9 = fSlow8 + 1.4142135f;
		float fSlow10 = fSlow8 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow8 * fSlow9 + 1.0f));
		float fSlow11 = 2.0f * fSlow10;
		float fSlow12 = 2.0f * fSlow8;
		float fSlow13 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * fSlow7 + 1.0f));
		float fSlow14 = 2.0f * fSlow13;
		float fSlow15 = 2.0f * fSlow6;
		float fSlow16 = float(fHslider3);
		float fSlow17 = std::min<float>(fConst7 / fSlow1, 3.4028235e+38f);
		float fSlow18 = std::min<float>(fConst8 * fSlow1, 3.4028235e+38f);
		float fSlow19 = fConst10 + fConst11 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 3.6e+03f)));
		float fSlow20 = std::min<float>(fConst9 / fSlow19, 3.4028235e+38f) + 1.0f;
		float fSlow21 = std::min<float>(fConst13 / fSlow19, 3.4028235e+38f);
		float fSlow22 = std::min<float>(fConst14 * fSlow19, 3.4028235e+38f);
		float fSlow23 = fConst16 + fConst17 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 3.4e+03f)));
		float fSlow24 = std::min<float>(fConst15 / fSlow23, 3.4028235e+38f) + 1.0f;
		float fSlow25 = std::min<float>(fConst19 / fSlow23, 3.4028235e+38f);
		float fSlow26 = std::min<float>(fConst20 * fSlow23, 3.4028235e+38f);
		float fSlow27 = fConst22 + fConst23 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 3.2e+03f)));
		float fSlow28 = std::min<float>(fConst21 / fSlow27, 3.4028235e+38f) + 1.0f;
		float fSlow29 = std::min<float>(fConst25 / fSlow27, 3.4028235e+38f);
		float fSlow30 = std::min<float>(fConst26 * fSlow27, 3.4028235e+38f);
		float fSlow31 = fConst28 + fConst29 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 3e+03f)));
		float fSlow32 = std::min<float>(fConst27 / fSlow31, 3.4028235e+38f) + 1.0f;
		float fSlow33 = std::min<float>(fConst31 / fSlow31, 3.4028235e+38f);
		float fSlow34 = std::min<float>(fConst32 * fSlow31, 3.4028235e+38f);
		float fSlow35 = fConst34 + fConst35 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 2.8e+03f)));
		float fSlow36 = std::min<float>(fConst33 / fSlow35, 3.4028235e+38f) + 1.0f;
		float fSlow37 = std::min<float>(fConst37 / fSlow35, 3.4028235e+38f);
		float fSlow38 = std::min<float>(fConst38 * fSlow35, 3.4028235e+38f);
		float fSlow39 = fConst40 + fConst41 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 2.6e+03f)));
		float fSlow40 = std::min<float>(fConst39 / fSlow39, 3.4028235e+38f) + 1.0f;
		float fSlow41 = std::min<float>(fConst43 / fSlow39, 3.4028235e+38f);
		float fSlow42 = std::min<float>(fConst44 * fSlow39, 3.4028235e+38f);
		float fSlow43 = fConst46 + fConst47 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 2.4e+03f)));
		float fSlow44 = std::min<float>(fConst45 / fSlow43, 3.4028235e+38f) + 1.0f;
		float fSlow45 = std::min<float>(fConst49 / fSlow43, 3.4028235e+38f);
		float fSlow46 = std::min<float>(fConst50 * fSlow43, 3.4028235e+38f);
		float fSlow47 = fConst52 + fConst53 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 2.2e+03f)));
		float fSlow48 = std::min<float>(fConst51 / fSlow47, 3.4028235e+38f) + 1.0f;
		float fSlow49 = std::min<float>(fConst55 / fSlow47, 3.4028235e+38f);
		float fSlow50 = std::min<float>(fConst56 * fSlow47, 3.4028235e+38f);
		float fSlow51 = fConst58 + fConst59 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 2e+03f)));
		float fSlow52 = std::min<float>(fConst57 / fSlow51, 3.4028235e+38f) + 1.0f;
		float fSlow53 = std::min<float>(fConst61 / fSlow51, 3.4028235e+38f);
		float fSlow54 = std::min<float>(fConst62 * fSlow51, 3.4028235e+38f);
		float fSlow55 = fConst64 + fConst65 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 1.8e+03f)));
		float fSlow56 = std::min<float>(fConst63 / fSlow55, 3.4028235e+38f) + 1.0f;
		float fSlow57 = std::min<float>(fConst67 / fSlow55, 3.4028235e+38f);
		float fSlow58 = std::min<float>(fConst68 * fSlow55, 3.4028235e+38f);
		float fSlow59 = fConst70 + fConst71 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 1.6e+03f)));
		float fSlow60 = std::min<float>(fConst69 / fSlow59, 3.4028235e+38f) + 1.0f;
		float fSlow61 = std::min<float>(fConst73 / fSlow59, 3.4028235e+38f);
		float fSlow62 = std::min<float>(fConst74 * fSlow59, 3.4028235e+38f);
		float fSlow63 = fConst76 + fConst77 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 1.4e+03f)));
		float fSlow64 = std::min<float>(fConst75 / fSlow63, 3.4028235e+38f) + 1.0f;
		float fSlow65 = std::min<float>(fConst79 / fSlow63, 3.4028235e+38f);
		float fSlow66 = std::min<float>(fConst80 * fSlow63, 3.4028235e+38f);
		float fSlow67 = fConst82 + fConst83 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 1.2e+03f)));
		float fSlow68 = std::min<float>(fConst81 / fSlow67, 3.4028235e+38f) + 1.0f;
		float fSlow69 = std::min<float>(fConst85 / fSlow67, 3.4028235e+38f);
		float fSlow70 = std::min<float>(fConst86 * fSlow67, 3.4028235e+38f);
		float fSlow71 = fConst88 + fConst89 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 1e+03f)));
		float fSlow72 = std::min<float>(fConst87 / fSlow71, 3.4028235e+38f) + 1.0f;
		float fSlow73 = std::min<float>(fConst91 / fSlow71, 3.4028235e+38f);
		float fSlow74 = std::min<float>(fConst92 * fSlow71, 3.4028235e+38f);
		float fSlow75 = fConst94 + fConst95 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 8e+02f)));
		float fSlow76 = std::min<float>(fConst93 / fSlow75, 3.4028235e+38f) + 1.0f;
		float fSlow77 = std::min<float>(fConst97 / fSlow75, 3.4028235e+38f);
		float fSlow78 = std::min<float>(fConst98 * fSlow75, 3.4028235e+38f);
		float fSlow79 = fConst100 + fConst101 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 6e+02f)));
		float fSlow80 = std::min<float>(fConst99 / fSlow79, 3.4028235e+38f) + 1.0f;
		float fSlow81 = std::min<float>(fConst103 / fSlow79, 3.4028235e+38f);
		float fSlow82 = std::min<float>(fConst104 * fSlow79, 3.4028235e+38f);
		float fSlow83 = fConst106 + fConst107 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 4e+02f)));
		float fSlow84 = std::min<float>(fConst105 / fSlow83, 3.4028235e+38f) + 1.0f;
		float fSlow85 = std::min<float>(fConst109 / fSlow83, 3.4028235e+38f);
		float fSlow86 = std::min<float>(fConst110 * fSlow83, 3.4028235e+38f);
		float fSlow87 = fConst112 + fConst113 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 2e+02f)));
		float fSlow88 = std::min<float>(fConst111 / fSlow87, 3.4028235e+38f) + 1.0f;
		float fSlow89 = std::min<float>(fConst115 / fSlow87, 3.4028235e+38f);
		float fSlow90 = std::min<float>(fConst116 * fSlow87, 3.4028235e+38f);
		float fSlow91 = fConst118 + fConst119 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * fSlow0));
		float fSlow92 = std::min<float>(fConst117 / fSlow91, 3.4028235e+38f) + 1.0f;
		float fSlow93 = std::min<float>(fConst121 / fSlow91, 3.4028235e+38f);
		float fSlow94 = std::min<float>(fConst122 * fSlow91, 3.4028235e+38f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = fRec0[1] + fRec1[1];
			fVec0[0] = fSlow3;
			iRec2[0] = (iRec2[1] + (iRec2[1] > 0)) * (fSlow3 <= fVec0[1]) + (fSlow3 > fVec0[1]);
			float fTemp0 = fSlow4 * float(iRec2[0]);
			iRec10[0] = 1103515245 * iRec10[1] + 12345;
			float fTemp1 = 4.656613e-10f * float(iRec10[0]);
			float fTemp2 = fTemp1 - (fSlow9 * fRec6[1] + fRec7[1]);
			fRec6[0] = fRec6[1] + fSlow11 * fTemp2;
			float fTemp3 = fRec6[1] + fSlow10 * fTemp2;
			fRec7[0] = fRec7[1] + fSlow12 * fTemp3;
			float fRec8 = fTemp3;
			float fRec9 = fRec7[1] + fSlow8 * fTemp3;
			float fTemp4 = fRec9 + 1.4142135f * fRec8;
			float fTemp5 = fTemp1 - (fTemp4 + fSlow7 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow14 * fTemp5;
			float fTemp6 = fRec3[1] + fSlow13 * fTemp5;
			fRec4[0] = fRec4[1] + fSlow15 * fTemp6;
			float fRec5 = fRec4[1] + fSlow6 * fTemp6;
			float fTemp7 = fSlow16 * fRec5 * std::max<float>(0.0f, std::min<float>(fTemp0, 2.0f - fTemp0));
			fVec1[0] = fTemp7;
			float fTemp8 = fTemp7 + fVec1[1];
			fRec1[0] = fRec1[1] + fSlow18 * (fSlow17 * fTemp8 - (fRec0[1] + fSlow2 * fRec1[1]));
			fRec11[0] = fRec11[1] + fRec12[1];
			fRec12[0] = fRec12[1] + fSlow22 * (fSlow21 * fTemp8 - (fRec11[1] + fSlow20 * fRec12[1]));
			fRec13[0] = fRec13[1] + fRec14[1];
			fRec14[0] = fRec14[1] + fSlow26 * (fSlow25 * fTemp8 - (fRec13[1] + fSlow24 * fRec14[1]));
			fRec15[0] = fRec15[1] + fRec16[1];
			fRec16[0] = fRec16[1] + fSlow30 * (fSlow29 * fTemp8 - (fRec15[1] + fSlow28 * fRec16[1]));
			fRec17[0] = fRec17[1] + fRec18[1];
			fRec18[0] = fRec18[1] + fSlow34 * (fSlow33 * fTemp8 - (fRec17[1] + fSlow32 * fRec18[1]));
			fRec19[0] = fRec19[1] + fRec20[1];
			fRec20[0] = fRec20[1] + fSlow38 * (fSlow37 * fTemp8 - (fRec19[1] + fSlow36 * fRec20[1]));
			fRec21[0] = fRec21[1] + fRec22[1];
			fRec22[0] = fRec22[1] + fSlow42 * (fSlow41 * fTemp8 - (fRec21[1] + fSlow40 * fRec22[1]));
			fRec23[0] = fRec23[1] + fRec24[1];
			fRec24[0] = fRec24[1] + fSlow46 * (fSlow45 * fTemp8 - (fRec23[1] + fSlow44 * fRec24[1]));
			fRec25[0] = fRec25[1] + fRec26[1];
			fRec26[0] = fRec26[1] + fSlow50 * (fSlow49 * fTemp8 - (fRec25[1] + fSlow48 * fRec26[1]));
			fRec27[0] = fRec27[1] + fRec28[1];
			fRec28[0] = fRec28[1] + fSlow54 * (fSlow53 * fTemp8 - (fRec27[1] + fSlow52 * fRec28[1]));
			fRec29[0] = fRec29[1] + fRec30[1];
			fRec30[0] = fRec30[1] + fSlow58 * (fSlow57 * fTemp8 - (fRec29[1] + fSlow56 * fRec30[1]));
			fRec31[0] = fRec31[1] + fRec32[1];
			fRec32[0] = fRec32[1] + fSlow62 * (fSlow61 * fTemp8 - (fRec31[1] + fSlow60 * fRec32[1]));
			fRec33[0] = fRec33[1] + fRec34[1];
			fRec34[0] = fRec34[1] + fSlow66 * (fSlow65 * fTemp8 - (fRec33[1] + fSlow64 * fRec34[1]));
			fRec35[0] = fRec35[1] + fRec36[1];
			fRec36[0] = fRec36[1] + fSlow70 * (fSlow69 * fTemp8 - (fRec35[1] + fSlow68 * fRec36[1]));
			fRec37[0] = fRec37[1] + fRec38[1];
			fRec38[0] = fRec38[1] + fSlow74 * (fSlow73 * fTemp8 - (fRec37[1] + fSlow72 * fRec38[1]));
			fRec39[0] = fRec39[1] + fRec40[1];
			fRec40[0] = fRec40[1] + fSlow78 * (fSlow77 * fTemp8 - (fRec39[1] + fSlow76 * fRec40[1]));
			fRec41[0] = fRec41[1] + fRec42[1];
			fRec42[0] = fRec42[1] + fSlow82 * (fSlow81 * fTemp8 - (fRec41[1] + fSlow80 * fRec42[1]));
			fRec43[0] = fRec43[1] + fRec44[1];
			fRec44[0] = fRec44[1] + fSlow86 * (fSlow85 * fTemp8 - (fRec43[1] + fSlow84 * fRec44[1]));
			fRec45[0] = fRec45[1] + fRec46[1];
			fRec46[0] = fRec46[1] + fSlow90 * (fSlow89 * fTemp8 - (fRec45[1] + fSlow88 * fRec46[1]));
			fRec47[0] = fRec47[1] + fRec48[1];
			fRec48[0] = fRec48[1] + fSlow94 * (fSlow93 * fTemp8 - (fRec47[1] + fSlow92 * fRec48[1]));
			output0[i0] = FAUSTFLOAT(0.075f * (fRec48[0] + fRec46[0] + fRec44[0] + fRec42[0] + fRec40[0] + fRec38[0] + fRec36[0] + fRec34[0] + fRec32[0] + fRec30[0] + fRec28[0] + fRec26[0] + fRec24[0] + fRec22[0] + fRec20[0] + fRec18[0] + fRec16[0] + fRec14[0] + fRec12[0] + fRec1[0]));
			fRec0[1] = fRec0[0];
			fVec0[1] = fVec0[0];
			iRec2[1] = iRec2[0];
			iRec10[1] = iRec10[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fVec1[1] = fVec1[0];
			fRec1[1] = fRec1[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
			fRec47[1] = fRec47[0];
			fRec48[1] = fRec48[0];
		}
	}
};
dsp* makeFfi_djembe()    { return new Ffi_djembe(); }
