#pragma  once

#include <math.h>
#include <map>
#include <iostream>




  //    //    //    //    //    //    //    //    //    //    //    //    //    //    //
 //    //    CONSTANTS;    TYPEDEF;    DEFINE;    //    //
//    //    //    //    //    //    //    //    //    //    //    //    //    //    //
typedef double HueIndex_t;
typedef double Pigment_t;

typedef std::string __hue_ch_t;

const unsigned int Sizeof_Pigment_t = sizeof(Pigment_t);

const char * hue_chars_12[12] = {"r", "o", "y", "l", "g", "t", "c", "a", "b", "i", "m", "f"};

static std::map<HueIndex_t, __hue_ch_t> hue_ch_ref{
    {INFINITY, __hue_ch_t("w")}, //{INFINITY, __hue_ch_t("∞")}, {-INFINITY, __hue_ch_t("-∞")}, 
    {0.0, __hue_ch_t("r")}, {1.0, __hue_ch_t("y")}, {2.0, __hue_ch_t("g")}, 
    {3.0, __hue_ch_t("c")}, {4.0, __hue_ch_t("b")}, {5.0, __hue_ch_t("m")}, 
    {0.5, __hue_ch_t("o")}, {1.5, __hue_ch_t("l")}, {2.5, __hue_ch_t("t")}, 
    {3.5, __hue_ch_t("a")}, {4.5, __hue_ch_t("i")}, {5.5, __hue_ch_t("f")}, 
    {0.25, __hue_ch_t("(o|r)")}, {0.75, __hue_ch_t("(y|o)")}, {1.25, __hue_ch_t("(l|y)")}, 
    {1.75, __hue_ch_t("(g|l)")}, {2.25, __hue_ch_t("(t|g)")}, {2.75, __hue_ch_t("(c|t)")}, 
    {3.25, __hue_ch_t("(a|c)")}, {3.75, __hue_ch_t("(b|a)")}, {4.25, __hue_ch_t("(i|b)")}, 
    {4.75, __hue_ch_t("(m|i)")}, {5.25, __hue_ch_t("(f|m)")}, {5.75, __hue_ch_t("(r|f)")}, 
    {0.125, __hue_ch_t("(r|o|r)")}, {0.375, __hue_ch_t("(o|r|o)")}, {0.625, __hue_ch_t("(o|y|o)")}, 
    {0.875, __hue_ch_t("(y|o|y)")}, {1.125, __hue_ch_t("(y|l|y)")}, {1.375, __hue_ch_t("(l|y|l)")}, 
    {1.625, __hue_ch_t("(l|g|l)")}, {1.875, __hue_ch_t("(g|l|g)")}, {2.125, __hue_ch_t("(g|t|g)")}, 
    {2.375, __hue_ch_t("(t|g|t)")}, {2.625, __hue_ch_t("(t|c|t)")}, {2.875, __hue_ch_t("(c|t|c)")}, 
    {3.125, __hue_ch_t("(c|a|c)")}, {3.375, __hue_ch_t("(a|c|a)")}, {3.625, __hue_ch_t("(a|b|a)")}, 
    {3.875, __hue_ch_t("(b|a|b)")}, {4.125, __hue_ch_t("(b|i|b)")}, {4.375, __hue_ch_t("(i|b|i)")}, 
    {4.625, __hue_ch_t("(i|m|i)")}, {4.875, __hue_ch_t("(m|i|m)")}, {5.125, __hue_ch_t("(m|f|m)")}, 
    {5.375, __hue_ch_t("(f|m|f)")}, {5.625, __hue_ch_t("(f|r|f)")}, {5.875, __hue_ch_t("(r|f|r)")}, 
    {0.0625, __hue_ch_t("(r|o|r|r)")}, {0.1875, __hue_ch_t("(r|o|o|r)")}, {0.3125, __hue_ch_t("(o|r|r|o)")}, {0.4375, __hue_ch_t("(o|r|o|o)")}, 
    {0.5625, __hue_ch_t("(o|y|o|o)")}, {0.6875, __hue_ch_t("(o|y|y|o)")}, {0.8125, __hue_ch_t("(y|o|o|y)")}, {0.9375, __hue_ch_t("(y|o|y|y)")}, 
    {1.0625, __hue_ch_t("(y|l|y|y)")}, {1.1875, __hue_ch_t("(y|l|l|y)")}, {1.3125, __hue_ch_t("(l|y|y|l)")}, {1.4375, __hue_ch_t("(l|y|l|l)")}, 
    {1.5625, __hue_ch_t("(l|g|l|l)")}, {1.6875, __hue_ch_t("(l|g|g|l)")}, {1.8125, __hue_ch_t("(g|l|l|g)")}, {1.9375, __hue_ch_t("(g|l|g|g)")}, 
    {2.0625, __hue_ch_t("(g|t|g|g)")}, {2.1875, __hue_ch_t("(g|t|t|g)")}, {2.3125, __hue_ch_t("(t|g|g|t)")}, {2.4375, __hue_ch_t("(t|g|t|t)")}, 
    {2.5625, __hue_ch_t("(t|c|t|t)")}, {2.6875, __hue_ch_t("(t|c|c|t)")}, {2.8125, __hue_ch_t("(c|t|t|c)")}, {2.9375, __hue_ch_t("(c|t|c|c)")}, 
    {3.0625, __hue_ch_t("(c|a|c|c)")}, {3.1875, __hue_ch_t("(c|a|a|c)")}, {3.3125, __hue_ch_t("(a|c|c|a)")}, {3.4375, __hue_ch_t("(a|c|a|a)")}, 
    {3.5625, __hue_ch_t("(a|b|a|a)")}, {3.6875, __hue_ch_t("(a|b|b|a)")}, {3.8125, __hue_ch_t("(b|a|a|b)")}, {3.9375, __hue_ch_t("(b|a|b|b)")}, 
    {4.0625, __hue_ch_t("(b|i|b|b)")}, {4.1875, __hue_ch_t("(b|i|i|b)")}, {4.3125, __hue_ch_t("(i|b|b|i)")}, {4.4375, __hue_ch_t("(i|b|i|i)")}, 
    {4.5625, __hue_ch_t("(i|m|i|i)")}, {4.6875, __hue_ch_t("(i|m|m|i)")}, {4.8125, __hue_ch_t("(m|i|i|m)")}, {4.9375, __hue_ch_t("(m|i|m|m)")}, 
    {5.0625, __hue_ch_t("(m|f|m|m)")}, {5.1875, __hue_ch_t("(m|f|f|m)")}, {5.3125, __hue_ch_t("(f|m|m|f)")}, {5.4375, __hue_ch_t("(f|m|f|f)")}, 
    {5.5625, __hue_ch_t("(f|r|f|f)")}, {5.6875, __hue_ch_t("(f|r|r|f)")}, {5.8125, __hue_ch_t("(r|f|f|r)")}, {5.9375, __hue_ch_t("(r|f|r|r)")}, 
    {0.03125, __hue_ch_t("(r|o|r|r|r)")}, {0.09375, __hue_ch_t("(r|o|o|r|r)")}, {0.15625, __hue_ch_t("(o|r|r|o|r)")}, {0.21875, __hue_ch_t("(o|r|o|o|r)")}, 
    {0.28125, __hue_ch_t("(r|o|r|r|o)")}, {0.34375, __hue_ch_t("(r|o|o|r|o)")}, {0.40625, __hue_ch_t("(o|r|r|o|o)")}, {0.46875, __hue_ch_t("(o|r|o|o|o)")}, 
    {0.53125, __hue_ch_t("(o|y|o|o|o)")}, {0.59375, __hue_ch_t("(o|y|y|o|o)")}, {0.65625, __hue_ch_t("(y|o|o|y|o)")}, {0.71875, __hue_ch_t("(y|o|y|y|o)")}, 
    {0.78125, __hue_ch_t("(o|y|o|o|y)")}, {0.84375, __hue_ch_t("(o|y|y|o|y)")}, {0.90625, __hue_ch_t("(y|o|o|y|y)")}, {0.96875, __hue_ch_t("(y|o|y|y|y)")}, 
    {1.03125, __hue_ch_t("(y|l|y|y|y)")}, {1.09375, __hue_ch_t("(y|l|l|y|y)")}, {1.15625, __hue_ch_t("(l|y|y|l|y)")}, {1.21875, __hue_ch_t("(l|y|l|l|y)")}, 
    {1.28125, __hue_ch_t("(y|l|y|y|l)")}, {1.34375, __hue_ch_t("(y|l|l|y|l)")}, {1.40625, __hue_ch_t("(l|y|y|l|l)")}, {1.46875, __hue_ch_t("(l|y|l|l|l)")}, 
    {1.53125, __hue_ch_t("(l|g|l|l|l)")}, {1.59375, __hue_ch_t("(l|g|g|l|l)")}, {1.65625, __hue_ch_t("(g|l|l|g|l)")}, {1.71875, __hue_ch_t("(g|l|g|g|l)")}, 
    {1.78125, __hue_ch_t("(l|g|l|l|g)")}, {1.84375, __hue_ch_t("(l|g|g|l|g)")}, {1.90625, __hue_ch_t("(g|l|l|g|g)")}, {1.96875, __hue_ch_t("(g|l|g|g|g)")}, 
    {2.03125, __hue_ch_t("(g|t|g|g|g)")}, {2.09375, __hue_ch_t("(g|t|t|g|g)")}, {2.15625, __hue_ch_t("(t|g|g|t|g)")}, {2.21875, __hue_ch_t("(t|g|t|t|g)")}, 
    {2.28125, __hue_ch_t("(g|t|g|g|t)")}, {2.34375, __hue_ch_t("(g|t|t|g|t)")}, {2.40625, __hue_ch_t("(t|g|g|t|t)")}, {2.46875, __hue_ch_t("(t|g|t|t|t)")}, 
    {2.53125, __hue_ch_t("(t|c|t|t|t)")}, {2.59375, __hue_ch_t("(t|c|c|t|t)")}, {2.65625, __hue_ch_t("(c|t|t|c|t)")}, {2.71875, __hue_ch_t("(c|t|c|c|t)")}, 
    {2.78125, __hue_ch_t("(t|c|t|t|c)")}, {2.84375, __hue_ch_t("(t|c|c|t|c)")}, {2.90625, __hue_ch_t("(c|t|t|c|c)")}, {2.96875, __hue_ch_t("(c|t|c|c|c)")}, 
    {3.03125, __hue_ch_t("(c|a|c|c|c)")}, {3.09375, __hue_ch_t("(c|a|a|c|c)")}, {3.15625, __hue_ch_t("(a|c|c|a|c)")}, {3.21875, __hue_ch_t("(a|c|a|a|c)")}, 
    {3.28125, __hue_ch_t("(c|a|c|c|a)")}, {3.34375, __hue_ch_t("(c|a|a|c|a)")}, {3.40625, __hue_ch_t("(a|c|c|a|a)")}, {3.46875, __hue_ch_t("(a|c|a|a|a)")}, 
    {3.53125, __hue_ch_t("(a|b|a|a|a)")}, {3.59375, __hue_ch_t("(a|b|b|a|a)")}, {3.65625, __hue_ch_t("(b|a|a|b|a)")}, {3.71875, __hue_ch_t("(b|a|b|b|a)")}, 
    {3.78125, __hue_ch_t("(a|b|a|a|b)")}, {3.84375, __hue_ch_t("(a|b|b|a|b)")}, {3.90625, __hue_ch_t("(b|a|a|b|b)")}, {3.96875, __hue_ch_t("(b|a|b|b|b)")}, 
    {4.03125, __hue_ch_t("(b|i|b|b|b)")}, {4.09375, __hue_ch_t("(b|i|i|b|b)")}, {4.15625, __hue_ch_t("(i|b|b|i|b)")}, {4.21875, __hue_ch_t("(i|b|i|i|b)")}, 
    {4.28125, __hue_ch_t("(b|i|b|b|i)")}, {4.34375, __hue_ch_t("(b|i|i|b|i)")}, {4.40625, __hue_ch_t("(i|b|b|i|i)")}, {4.46875, __hue_ch_t("(i|b|i|i|i)")}, 
    {4.53125, __hue_ch_t("(i|m|i|i|i)")}, {4.59375, __hue_ch_t("(i|m|m|i|i)")}, {4.65625, __hue_ch_t("(m|i|i|m|i)")}, {4.71875, __hue_ch_t("(m|i|m|m|i)")}, 
    {4.78125, __hue_ch_t("(i|m|i|i|m)")}, {4.84375, __hue_ch_t("(i|m|m|i|m)")}, {4.90625, __hue_ch_t("(m|i|i|m|m)")}, {4.96875, __hue_ch_t("(m|i|m|m|m)")}, 
    {5.03125, __hue_ch_t("(m|f|m|m|m)")}, {5.09375, __hue_ch_t("(m|f|f|m|m)")}, {5.15625, __hue_ch_t("(f|m|m|f|m)")}, {5.21875, __hue_ch_t("(f|m|f|f|m)")}, 
    {5.28125, __hue_ch_t("(m|f|m|m|f)")}, {5.34375, __hue_ch_t("(m|f|f|m|f)")}, {5.40625, __hue_ch_t("(f|m|m|f|f)")}, {5.46875, __hue_ch_t("(f|m|f|f|f)")}, 
    {5.53125, __hue_ch_t("(f|r|f|f|f)")}, {5.59375, __hue_ch_t("(f|r|r|f|f)")}, {5.65625, __hue_ch_t("(r|f|f|r|f)")}, {5.71875, __hue_ch_t("(r|f|r|r|f)")}, 
    {5.78125, __hue_ch_t("(f|r|f|f|r)")}, {5.84375, __hue_ch_t("(f|r|r|f|r)")}, {5.90625, __hue_ch_t("(r|f|f|r|r)")}, {5.96875, __hue_ch_t("(r|f|r|r|r)")}, 
    };





  //    //    //    //    //    //    //    //    //    //    //
 //    //   CLASS  DECLARATION   //    //
//    //    //    //    //    //    //    //    //    //    //
class hue_object;


  //    //    //    //    //    //    //    //    //    //    //    //    //
 //    //     FUNCTION  DECLARATION     //    //
//    //    //    //    //    //    //    //    //    //    //    //    //
double rounded(double p, int p_ndigits, unsigned p_base=10);

Pigment_t min(Pigment_t p_rgb[3]);
Pigment_t max(Pigment_t p_rgb[3]);
Pigment_t min(Pigment_t p, Pigment_t q);
Pigment_t max(Pigment_t p, Pigment_t q);
Pigment_t min(Pigment_t p_r, Pigment_t p_g, Pigment_t p_b);
Pigment_t max(Pigment_t p_r, Pigment_t p_g, Pigment_t p_b);

HueIndex_t absmod(HueIndex_t p, HueIndex_t m);
HueIndex_t absmod6(HueIndex_t p);
HueIndex_t moddiff6(HueIndex_t p, HueIndex_t q);
HueIndex_t modmid6(HueIndex_t p, HueIndex_t q, HueIndex_t ratio=0.5);
HueIndex_t inverse_modmid6(HueIndex_t p, HueIndex_t q, HueIndex_t ratio=0.5);

Pigment_t midpoint(Pigment_t p, Pigment_t q, Pigment_t ratio=0.5);
Pigment_t inverse_midpoint(Pigment_t p, Pigment_t q, Pigment_t ratio=0.5);

bool is_odd(float p);

unsigned diadic_decimal_rank(double p);

HueIndex_t rgb_to_h(Pigment_t p_r, Pigment_t p_g, Pigment_t p_b);
HueIndex_t rgb_to_h(Pigment_t p_rgb[3]);
void h_to_rgb(HueIndex_t p_iH, Pigment_t * p_r, Pigment_t * p_g, Pigment_t * p_b);
void h_to_rgb(HueIndex_t p_iH, Pigment_t p_rgb[3]);

std::string string_round(double p, int p_ndigits=-1, unsigned p_base=10);
template <class _T> static std::string 
array_string(_T p_arr, unsigned int p_length=3);




  //    //    //    //    //    //    //    //    //    //    //
 //    //     CLASS  DEFINITION     //    //
//    //    //    //    //    //    //    //    //    //    //


class hue_object {
  public:
    
    hue_object() : _redindex(NAN) {}
    hue_object(HueIndex_t redindex) : _redindex(absmod6(redindex)) {}
    hue_object(Pigment_t p_red, Pigment_t p_green, Pigment_t p_blue);
    hue_object(Pigment_t p_rgb[3]);
    
    Pigment_t * as_rgb();
    
    
    bool operator!();
    bool operator!() const;
    
    bool operator==(hue_object &other);
    bool operator!=(hue_object &other);
    
    hue_object operator~();
    
    unsigned diadic_rank();
    
    hue_object operator*(const hue_object &other);
    hue_object midhue(const hue_object &other);
    hue_object inverse_midhue(const hue_object &other);
    //hue_object reverse_inverse_midhue(const hue_object &other);
    hue_object hue_flip(const hue_object &other);
    
    hue_object rotate(const HueIndex_t &other);
    hue_object inverse_rotate(const HueIndex_t &other);
    hue_object hue_power(const HueIndex_t &other);
    
    HueIndex_t huediff(const hue_object &other);
    HueIndex_t reverse_huediff(const hue_object &other);
    //HueIndex_t huediff_asymmetric(const hue_object &other);
    //HueIndex_t huediff_complement(const hue_object &other);
    HueIndex_t hue_log(const hue_object &other);
    HueIndex_t reverse_hue_log(const hue_object &other);
    
    
    bool is_nullary() { return operator!(); }
    
    //bool equal(hue_object &other) { return operator==(other); }
    //bool not_equal(hue_object &other) { return operator!=(other); }
    
    hue_object invert() { return operator~(); }
    
    hue_object multiply(const hue_object &other) { return operator*(other); }
    hue_object operator|(const hue_object &other) { return midhue(other); }
    //hue_object operator/(const hue_object &other) { return inverse_midhue(other); }
    //hue_object operator%(const hue_object &other) { return hue_flip(other); }
    
    hue_object operator+(const HueIndex_t &other) { return rotate(other); }
    hue_object operator-(const HueIndex_t &other) { return inverse_rotate(other); }
    
    HueIndex_t operator>>(const hue_object &other) { return huediff(other); }
    HueIndex_t operator<<(const hue_object &other) { return reverse_huediff(other); }
    
    
    char * get_char() {
        if (isnan(_redindex)) { return (char *)"w"; }
        if (hue_ch_ref.count(_redindex)) { return (char *)hue_ch_ref[_redindex].c_str(); }
        else {
            int prec = 2-log2(fmod(_redindex, 1.0));
            if (prec >= 24) { prec = 24; }
            double _ri = rounded(_redindex, prec, 10);
            if (hue_ch_ref.count(_ri)) { return (char *)hue_ch_ref[_ri].c_str(); }
        }
        return (char *)"?"; }
    std::string get_string(bool raw=false) {
        std::string st{get_char()};
        if (! (raw or (st == "?"))) {
            auto null_pos = st.find('\0');
            if (null_pos != std::string::npos) {
                st.erase(null_pos);
            }
            return st;
        }
        int prec = 2 - log2(fmod(_redindex, 1.0));
        if (prec >= 24) { prec = 24; }
        st = string_round(_redindex, prec, 10);
        auto null_pos = st.find('\0');
        if (null_pos != std::string::npos) {
            st.erase(null_pos);
        }
        return st;
    }
    
    
    HueIndex_t get_redindex() { return _redindex; }
    HueIndex_t get_greenindex() { return absmod6(_redindex - 2.0); }
    HueIndex_t get_blueindex() { return absmod6(_redindex + 2.0); }
    
  private:
    HueIndex_t _redindex;
};



  //    //    //    //    //    //    //    //    //    //    //    //
 //    //    FUNCTION  DEFINITION    //    //
//    //    //    //    //    //    //    //    //    //    //    //

double rounded(double p, int p_ndigits, unsigned p_base) {
    if (p_ndigits < 0) { return p; }
    int dx = pow(p_base, p_ndigits);
    return (double)round(p * dx) / dx;
}

Pigment_t min(Pigment_t p_rgb[3]) {
    Pigment_t v=INFINITY;
//    for (Pigment_t p : p_rgb) { if (p < v) { v = p; } }
    for (unsigned i=0; i<3; i++) { if (p_rgb[i] < v) { v = p_rgb[i]; } }
    return v;
}
Pigment_t max(Pigment_t p_rgb[3]) {
    Pigment_t v=-INFINITY;
    for (unsigned i=0; i<3; i++) { if (p_rgb[i] > v) { v = p_rgb[i]; } }
    return v;
}
Pigment_t min(Pigment_t p, Pigment_t q) { if (p < q) { return p; } else { return q; } }
Pigment_t max(Pigment_t p, Pigment_t q) { if (p > q) { return p; } else { return q; } }
Pigment_t min(Pigment_t p_r, Pigment_t p_g, Pigment_t p_b) { return min(p_r, min(p_g, p_b)); }
Pigment_t max(Pigment_t p_r, Pigment_t p_g, Pigment_t p_b) { return max(p_r, max(p_g, p_b)); }

HueIndex_t absmod(HueIndex_t p, HueIndex_t m) {
    HueIndex_t r = fmod(p, m);
    if (r < 0) { return (r + m); }
    return r;
}
HueIndex_t absmod6(HueIndex_t p) {
    HueIndex_t r = fmod(p, 6.0);
    if (r < 0) { r = (r + 6.0); }
    if (r >= 6.0) { r -= 6.0; }
    return r;
}
HueIndex_t moddiff6(HueIndex_t p, HueIndex_t q) {
    if (isnan(p) or isnan(q)) { return 0.0; }
    HueIndex_t r = absmod6(p - q);
    if (r > 3.0) { return (r - 6.0); }
    return r;
}
HueIndex_t modmid6(HueIndex_t p, HueIndex_t q, HueIndex_t ratio) {
    if (isnan(p)) { return q; }
    if (isnan(q) or p == q) { return p; }
    HueIndex_t dd = moddiff6(p, q);
    if (dd == 3.0) { return NAN; }
    return (p + dd * ratio);
}
HueIndex_t inverse_modmid6(HueIndex_t p, HueIndex_t q, HueIndex_t ratio) {
    if (isnan(p)) { return (q + 3.0); }
    if (isnan(q) or p == q) { return p; }
    HueIndex_t dd = moddiff6(q, p);
    if (dd == 3.0) { return NAN; }
    return (q + dd / ratio);
}

Pigment_t midpoint(Pigment_t p, Pigment_t q, Pigment_t ratio) {
    return (p + (q - p) * ratio); }
Pigment_t inverse_midpoint(Pigment_t p, Pigment_t q, Pigment_t ratio) {
    return (q + (p - q) / ratio); }

bool is_odd(float p) { return (int)p % 2; }

unsigned diadic_decimal_rank(double p) {
    if (isnan(p)) { return 0; }
    double nf = absmod(p, 1.0);
    if (nf == 0.0) { return (((int)p % 2) + 1); }
    if (nf == 0.5) { return 3; }
    if (nf == 0.25 or nf == 0.75) { return 4; }
    int n = 24; //ni = (p - nf);
    for (int j=-1; j>-n; j--) {
        if (!(fmod(nf, (1<<j)))) { n = j;  break; }
        }
    if (!!n) { return (2 - n); }
    return (int(p / (1<<n)) & 1) + 1;
}HueIndex_t rgb_to_h(Pigment_t p_r, Pigment_t p_g, Pigment_t p_b) {
    Pigment_t V = max(p_r,p_g,p_b), wc = min(p_r,p_g,p_b);
    if (wc < 0) { p_r -= wc, p_g -= wc, p_b -= wc, V -= wc;    wc = 0.0; }
    wc = (V - wc);
    if (!wc) { return NAN; }
    else {  if (p_r == V) { return absmod6((p_g - p_b) / wc); }
        else if (p_g == V) { return absmod6(2.0 + (p_b - p_r) / wc); }
        else if (p_b == V) { return absmod6(4.0 + (p_r - p_g) / wc); }
        else { return NAN; }
    }
}
HueIndex_t rgb_to_h(Pigment_t p_rgb[3]) {
    return rgb_to_h(p_rgb[0], p_rgb[1], p_rgb[2]);
}

void h_to_rgb(HueIndex_t p_iH, Pigment_t * p_r, Pigment_t * p_g, Pigment_t * p_b) {
    if (isnan(p_iH)) { *p_r = *p_g = *p_b = 0.0; }
    else {
        HueIndex_t f, i;
        f = modf(p_iH, &i);
        switch ((int) i % 6) {
            case (0):
                *p_r = 1.0,    *p_g = f,    *p_b = 0.0;
                break;    //    1,          f,          0
            case (1):
                *p_r = (1.-f),    *p_g = 1.0,    *p_b = 0.0;
                break;    //    1-f,          1,          0
            case (2):
                *p_r = 0.0,    *p_g = 1.0,    *p_b = f;
                break;    //    0,          1,          f
            case (3):
                *p_r = 0.0,    *p_g = (1.-f),    *p_b = 1.0;
                break;    //    0,        1-f,         1
            case (4):
                *p_r = f,    *p_g = 0.0,    *p_b = 1.0;
                break;    //    f,           0,         1
            case (5):
                *p_r = 1.0,    *p_g = 0.0,    *p_b = (1.-f);
                break;    //    1,          0,          1-f
        }
    }
}
void h_to_rgb(HueIndex_t p_iH, Pigment_t p_rgb[3]) {
    h_to_rgb(p_iH, &p_rgb[0], &p_rgb[1], &p_rgb[2]);
}


std::string string_round(double p, int p_ndigits, unsigned p_base) {
    p = rounded(p, p_ndigits, p_base);
    std::string s = std::to_string(p);
    int dot_index = s.rfind(".") + 1;
    if (p_ndigits > 0) {
        s.resize(dot_index + p_ndigits);
    }
    return s;
}

template <class _T> static std::string 
array_string(_T p_arr, unsigned int p_length) {
    std::string out{"{"};
    for (int i=0; i<p_length; i++) { out +=  (!!i ? ", " : "") + std::to_string(p_arr[i]); }
    return out + "}";
}





  //    //    //    //    //    //    //    //    //    //    //    //    //    //
 //    //     CLASS  METHOD  DEFINITION     //    //
//    //    //    //    //    //    //    //    //    //    //    //    //    //

//  (↓ [    hue_object    ] ↓)  //
hue_object::hue_object(Pigment_t p_red, Pigment_t p_green, Pigment_t p_blue) {
    Pigment_t * rgb = new Pigment_t[3 * Sizeof_Pigment_t];
    rgb[0]=p_red, rgb[1]=p_green, rgb[2]=p_blue;
    _redindex = rgb_to_h(rgb);
}
hue_object::hue_object(Pigment_t p_rgb[3]) {
    _redindex = rgb_to_h(p_rgb);
}

Pigment_t * hue_object::as_rgb() {
    Pigment_t * rgb = new Pigment_t[3 * Sizeof_Pigment_t];
    h_to_rgb(_redindex, rgb);
    return rgb;
}

bool hue_object::operator!() { return isnan(_redindex); }
bool hue_object::operator!() const { return isnan(_redindex); }

hue_object hue_object::operator~() {
    if (isnan(_redindex)) { return hue_object(_redindex); }
    HueIndex_t _rdx = (_redindex + 3.0);
    return hue_object(_rdx);
}

unsigned hue_object::diadic_rank() {
    if (isnan(_redindex)) { return 0; }
    double nf = absmod(_redindex, 1);
    if (nf == 0.0) { return (((int)_redindex % 2) + 1); }
    if (nf == 0.5) { return 3; }
    if (nf == 0.25 or nf == 0.75) { return 4; }
    int n = 24; //ni = (_redindex - nf);
    for (int j=-1; j>-n; j--) {
        if (!(fmod(nf, (1<<j)))) { n = j;  break; }
        }
    if (!!n) { return 2 - n; }
    return (int(_redindex / (1<<n)) & 1) + 1;
}

bool hue_object::operator==(hue_object &other) {
    return (_redindex == other._redindex) or (operator!() and !other);
}
bool hue_object::operator!=(hue_object &other) {
    return (_redindex != other._redindex) and not (operator!() and !other);
}

hue_object hue_object::operator*(const hue_object &other) {
    HueIndex_t _rdx = -(_redindex + other._redindex);
    return hue_object(_rdx);
}
hue_object hue_object::midhue(const hue_object &other) {
    HueIndex_t _rdx = modmid6(_redindex, other._redindex);
    return hue_object(_rdx);
}
hue_object hue_object::inverse_midhue(const hue_object &other) {
    HueIndex_t _rdx = inverse_modmid6(_redindex, other._redindex);
    return hue_object(_rdx);
}
hue_object hue_object::hue_flip(const hue_object &other) {
    HueIndex_t _rdx = (other._redindex*2 - _redindex);
    return hue_object(_rdx);
}

hue_object hue_object::rotate(const HueIndex_t &other) {
    HueIndex_t _rdx = (_redindex + other);
    return hue_object(_rdx);
}
hue_object hue_object::inverse_rotate(const HueIndex_t &other) {
    HueIndex_t _rdx = (_redindex - other);
    return hue_object(_rdx);
}
hue_object hue_object::hue_power(const HueIndex_t &other) {
    if (operator!()) { return (*this); }
    HueIndex_t nf, ni, x;
    bool n_odd = is_odd(other);
    
    nf = modf(other, &ni);
    if (other < 0) {
        nf = -nf;
    }
    x = absmod6(_redindex * (n_odd ? -3 : 3));
    if (x > 3.0) {
        x -= 6.0;
    }
    x *= nf;
    if (n_odd) { return hue_object(x + _redindex); }
    return hue_object(x + (_redindex*-2));
}

HueIndex_t hue_object::huediff(const hue_object &other) {
    return moddiff6(other._redindex, _redindex);
}
HueIndex_t hue_object::reverse_huediff(const hue_object &other) {
    return moddiff6(_redindex, other._redindex);
}

HueIndex_t hue_object::hue_log(const hue_object &other) {
    if (!other) { return NAN; }
    HueIndex_t q = other._redindex;
    HueIndex_t d = absmod6(absmod6(-q - q) - q);
    if (d > 3.0) {
        d -= 6.0;
    }
    if (d != 0.0) {
        if (operator!()) { return NAN; }
        HueIndex_t b = absmod6(_redindex - q);
        if (b > 3.0) {
            b -= 6.0;
        }
        return (b / d) + 1.0;    // (Q→P)/(Q→Q²) + 1.0
    }
    return 1.0;
}
HueIndex_t hue_object::reverse_hue_log(const hue_object &other) {
    if (operator!()) { return NAN; }
    HueIndex_t d = absmod6(absmod6(-_redindex - _redindex) - _redindex);
    if (d > 3.0) {
        d -= 6.0;
    }
    if (d != 0.0) {
        if (!other) { return NAN; }
        HueIndex_t b = absmod6(other._redindex - _redindex);
        if (b > 3.0) {
            b -= 6.0;
        }
        return (b / d) + 1.0;    // (Q→P)/(Q→Q²) + 1.0
    }
    return 1.0;
}

