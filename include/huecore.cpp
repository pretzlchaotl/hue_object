#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include "hueobject.hpp"





/* ===========================
   hue Object Definition
   =========================== */

typedef struct {
    PyObject_HEAD
    hue_object hue;
    friend hue_object;
} HueObject;


/* Type object */

static PyTypeObject Hue_Type = {
    PyVarObject_HEAD_INIT(NULL, 0)
};


/* Constructor */

static int
hue_init(HueObject* self, PyObject* args, PyObject* kwds)
{
    
    double value = 0.0;
    
    if (!PyArg_ParseTuple(args, "|d", &value)) {
        PyObject * ovalue;
        if (PyArg_ParseTuple(args, "|O", &ovalue)) {
            if (!PyObject_TypeCheck(ovalue, &Hue_Type)) {
                return -1;
            }
            self->hue = ((HueObject*)ovalue)->hue;
            return 0;
        } else {
            return -1; 
        }
    }

    self->hue = hue_object(value);
    return 0;
}

/* Dealloc */

static void
hue_dealloc(HueObject* self)
{
    Py_TYPE(self)->tp_free((PyObject*)self);
}

/* repr */
static PyObject *
hue_repr(HueObject* self)
{
    std::string s = "hue(" + self->hue.get_string(true) + ")";
    return PyUnicode_FromString(s.c_str());
}

/* str */
static PyObject *
hue_str(HueObject* self)
{
    std::string s = self->hue.get_string();
    return PyUnicode_FromString(s.c_str());
}

/* hash */
static Py_hash_t
hash(HueObject * self)
{
    std::string s = "#ʰʲᵘʰᵆᶴ#" + self->hue.get_string() + "#" + std::to_string(self->hue.get_redindex()) + "##";
    return PyObject_GenericHash(PyUnicode_FromString(s.c_str()));
}
/*
¹²³⁴⁵⁶⁷⁸⁹⁰ᐧ⁼⁺⁻ ₁₂₃₄₅₆₇₈₉₀.̣₌ₕᵢⱼₖₗ ᕐʷᵉʳᵗʸᵘⁱᵒᵖ⁽⁾ᴡᴇʀᴛʏᴜɪᴏᴘ₍₎
⁺⁻₊₋ᵃˢᵈᶠᵍʰʲᵏˡᴀꜱᴅꜰɢʜᴊᴋʟₐᵦᵧᵨᵩᵪₓᵤᵥ ᐨᐩᕽᐟᶻˣᶜᵛᵇⁿᵐᴢᴄᴠʙɴᴍₑₘₙₒₚᵣₛₜₔ
ᵅᵝᵞˠᵟᵋᶿᶥᵠᶲᵡᶷ  ʶᶦᶧᶫᶰᶸ
ᵜ ꝰ ᴽᴕ ˀˁˤ ᵂᴡʷ ᴱᴇᵉₑᵋᵌᴲⱻᵊₔᶟ ᴿʀʳᵣʶʁᴙᴚʴʵꭆꝶ ᵀᴛᵗᶵ ʏʸ ᵁᶸᴜᵘᵤᵙᵾᶶꭟ ᴵᶦɪⁱᵢᵎᶧᵻᶤ ᴼᴏᵒₒᶱᴐᵓᵔᵕɶꟹ ᴾᴘᵖₚ \
ᴬᴀᵃₐᵄᴭᴁᵆ ꜱˢᶴₛᶳᴤ ᴰᴅᵈᴆᶞ ꜰᶠ ᴳɢᵍᶢʛ ᴴʜʰₕᶣꟸʱꭜ ᴶᴊʲⱼᶡᶨ ᴷᴋᵏₖ ᴸʟᶫˡₗᴌᶩᶪꭝꭞ \
ᴢᶻᴣᶾᶼᶽ ˣₓ ᴄᶜᶝ ⱽᴠᵛᵥᶺᶹ ᴮʙᵇᴯᴃ ᴺɴᶰⁿₙᴻᴎᶮᶯᵑ ᴹᴍᵐₘꟺᵚᶭᶬ \
ᵋ ᴩᵨ ᶷ ᶿ ᶥ ᴨ ᵅᶛ ᵟ ᵠᵩᶲ ᴦᵞᵧˠ ᴧ ᵡᵪ ᴪ ꭥ ᵝᵦ \ ᵸ ᴫ 

ᵂᴱᴲᴿᵀᵁᴼᴾ ᴡᴇⱻʀᴙᴚʁꭆꝶᴩᴛʏᴜᵾɪᵻᴏᴐɶᴘᴨ ʷᵉᵋᵌᵊᶟᵋʳʶʴʵᵗᶵʸᵘᶸᵙᶶꭟᶷᶿᶦⁱᵎᶧᶤᶥᵒᶱᵓᵔᵕꟹᵖ ₑₔᵣᵨᵤᵢₒₚ
ᴬᴭᴰᴳᴴꟸᴶᴷᴸ ᴀᴁꜱᴤᴅᴆꜰɢʛᴦʜᴊᴋʟᴌᴧ ᵃᵄᵆᵅᶛˢᶴᶳᵈᶞᵟᶠᵠᶲᵍᶢᵞˠʰᶣʱꭜʲᶡᶨᵏᶫˡᶩᶪꭝꭞ ₐₛᵩᵧₕⱼₖₗ
ⱽᴮᴯᴺᴻᴹᴽꝰˀˁ ᴢᴣᴄᴪᴠꭥʙᴃɴᴎᴍꟺᴕ ᶻᶾᶼᶽˣᵡᶜᶝᵛᶺᶹᵇᵝᶰⁿᶮᶯᵑᵐᵚᶭᶬᵜˤ ₓᵪᵥᵦₙₘ
*/

/*    ALGEBRAIC    METHODS    */

/* Unary bool (!!h1) */
static int
hue_bool_op(PyObject * p)
{
    HueObject * hp = (HueObject*)p;
    
    return !!(hp->hue);
}

/* Unary invert (~h1) */
static PyObject *
hue_invert_op(PyObject * p)
{
    HueObject * hp = (HueObject*)p;
    
    HueObject * result = PyObject_New(HueObject, &Hue_Type);
    if (!result) return NULL;
    
    result->hue = ~(hp->hue);
    return (PyObject*)result;
}

/* Binary huediff (h1 >> h1) */
static PyObject *
huediff_op(PyObject * p, PyObject * q)
{
    if (!PyObject_TypeCheck(p, &Hue_Type) || !PyObject_TypeCheck(q, &Hue_Type)) {
        Py_RETURN_NOTIMPLEMENTED;
    }
    
    HueObject * hp = (HueObject*)p;
    HueObject * hq = (HueObject*)q;
    
    return PyFloat_FromDouble((hp->hue) >> (hq->hue));
}

/* Binary huediff (h0 << h1) */
static PyObject *
hue_reverse_huediff_op(PyObject * p, PyObject * q)
{
    if (!PyObject_TypeCheck(p, &Hue_Type) || !PyObject_TypeCheck(q, &Hue_Type)) {
        Py_RETURN_NOTIMPLEMENTED;
    }
    
    HueObject * hp = (HueObject*)p;
    HueObject * hq = (HueObject*)q;
    
    return PyFloat_FromDouble((hp->hue) << (hq->hue));
}

/* Binary rotate (h0 + n) */
static PyObject *
hue_rotate_op(PyObject * p, PyObject * n)
{
    if (!PyObject_TypeCheck(p, &Hue_Type)) {
        Py_RETURN_NOTIMPLEMENTED;
    }
    
    double fn = PyFloat_AsDouble(n);
    if (PyErr_Occurred()) {
        Py_RETURN_NOTIMPLEMENTED;
    }
    
    HueObject * hp = (HueObject*)p;
    
    HueObject * result = PyObject_New(HueObject, &Hue_Type);
    if (!result) return NULL;
    
    result->hue = (hp->hue + fn);
    return (PyObject* )result;
}

/* Binary inverse rotate (h0 - n) */
static PyObject *
hue_inverse_rotate_op(PyObject * p, PyObject * n)
{
    if (!PyObject_TypeCheck(p, &Hue_Type)) {
        Py_RETURN_NOTIMPLEMENTED;
    }
    
    double fn = PyFloat_AsDouble(n);
    if (PyErr_Occurred()) {
        Py_RETURN_NOTIMPLEMENTED;
    }
    
    HueObject * hp = (HueObject*)p;
    
    HueObject * result = PyObject_New(HueObject, &Hue_Type);
    if (!result) return NULL;
    
    result->hue = (hp->hue - fn);
    return (PyObject* )result;
}

/* Binary hue power (h0 ** n) */
static PyObject *
hue_power_op(PyObject * p, PyObject * n, PyObject * m=NULL)
{
    if (!PyObject_TypeCheck(p, &Hue_Type)) {
        Py_RETURN_NOTIMPLEMENTED;
    }
    
    double fn = PyFloat_AsDouble(n);
    if (PyErr_Occurred()) {
        Py_RETURN_NOTIMPLEMENTED;
    }
    
    HueObject * hp = (HueObject*)p;
    
    HueObject * result = PyObject_New(HueObject, &Hue_Type);
    if (!result) return NULL;
    
    result->hue = (hp->hue.hue_power(fn));
    return (PyObject* )result;
}

/* Binary multiply (h0 * h1) */
static PyObject *
hue_multiply_op(PyObject * p, PyObject * q)
{
    if (!PyObject_TypeCheck(p, &Hue_Type) || !PyObject_TypeCheck(q, &Hue_Type)) {
        Py_RETURN_NOTIMPLEMENTED;
    }
    
    HueObject * hp = (HueObject*)p;
    HueObject * hq = (HueObject*)q;
    
    HueObject * result = PyObject_New(HueObject, &Hue_Type);
    if (!result) return NULL;
    
    result->hue = (hp->hue * hq->hue);
    return (PyObject*)result;
}

/* Binary midhue (h0 | h1) */
static PyObject *
hue_midhue_op(PyObject * p, PyObject * q)
{
    if (!PyObject_TypeCheck(p, &Hue_Type) || !PyObject_TypeCheck(q, &Hue_Type)) {
        Py_RETURN_NOTIMPLEMENTED;
    }
    
    HueObject * hp = (HueObject*)p;
    HueObject * hq = (HueObject*)q;
    
    HueObject * result = PyObject_New(HueObject, &Hue_Type);
    if (!result) return NULL;
    
    result->hue = (hp->hue | hq->hue);
    return (PyObject*)result;
}

/* Binary inverse midhue (h0 / h1) */
static PyObject *
hue_inverse_midhue_op(PyObject * p, PyObject * q)
{
    if (!PyObject_TypeCheck(p, &Hue_Type) || !PyObject_TypeCheck(q, &Hue_Type)) {
        Py_RETURN_NOTIMPLEMENTED;
    }
    
    HueObject * hp = (HueObject*)p;
    HueObject * hq = (HueObject*)q;
    
    HueObject * result = PyObject_New(HueObject, &Hue_Type);
    if (!result) return NULL;
    
    result->hue = (hp->hue).inverse_midhue(hq->hue);
    return (PyObject*)result;
}

/* Binary hue flip (h0 % h1) */
static PyObject *
hue_flip_op(PyObject * p, PyObject * q)
{
    if (!PyObject_TypeCheck(p, &Hue_Type) || !PyObject_TypeCheck(q, &Hue_Type)) {
        Py_RETURN_NOTIMPLEMENTED;
    }
    
    HueObject * hp = (HueObject*)p;
    HueObject * hq = (HueObject*)q;
    
    HueObject * result = PyObject_New(HueObject, &Hue_Type);
    if (!result) return NULL;
    
    result->hue = (hp->hue).hue_flip(hq->hue);
    return (PyObject*)result;
}


/* Binary hue logarithm (h0.huelog(h1)) */
static PyObject *
hue_logarithm_func(PyObject * p, PyObject * q)
{
    if (!PyObject_TypeCheck(p, &Hue_Type) || !PyObject_TypeCheck(q, &Hue_Type)) {
        Py_RETURN_NOTIMPLEMENTED;
    }
    
    HueObject * hp = (HueObject*)p;
    HueObject * hq = (HueObject*)q;
    
    return PyFloat_FromDouble((hp->hue).hue_log(hq->hue));
}
/* Binary hue reverse logarithm (h0.reverse_huelog(h1)) */
static PyObject *
hue_reverse_logarithm_func(PyObject * p, PyObject * q)
{
    if (!PyObject_TypeCheck(p, &Hue_Type) || !PyObject_TypeCheck(q, &Hue_Type)) {
        Py_RETURN_NOTIMPLEMENTED;
    }
    
    HueObject * hp = (HueObject*)p;
    HueObject * hq = (HueObject*)q;
    
    return PyFloat_FromDouble((hp->hue).reverse_hue_log(hq->hue));
}



/*    RICHCOMOPARE    */
static PyObject *
hue_richcompare(PyObject *a, PyObject *b, int op)
{
    if (!PyObject_TypeCheck(a, &Hue_Type) ||
        !PyObject_TypeCheck(b, &Hue_Type))
        Py_RETURN_NOTIMPLEMENTED;

    HueObject *ha = (HueObject*)a;
    HueObject *hb = (HueObject*)b;

    switch (op) {
        case Py_EQ: return PyBool_FromLong(ha->hue == hb->hue);
        case Py_NE: return PyBool_FromLong(ha->hue != hb->hue);
        default: Py_RETURN_NOTIMPLEMENTED;
    }
}



/* Redindex */
static PyObject *
hue_get_redindex(PyObject * self, void *Py_UNUSED(closure))
{
    return PyFloat_FromDouble(((HueObject*)self)->hue.get_redindex());
}
/* Greenindex */
static PyObject *
hue_get_greenindex(PyObject * self, void *Py_UNUSED(closure))
{
    return PyFloat_FromDouble(((HueObject*)self)->hue.get_greenindex());
}
/* Blueindex */
static PyObject *
hue_get_blueindex(PyObject * self, void *Py_UNUSED(closure))
{
    return PyFloat_FromDouble(((HueObject*)self)->hue.get_blueindex());
}





/* General methods table */
static PyMethodDef
hue_methods[] = {
    {"multiply", 
    hue_multiply_op, METH_O, 
    "Multiply (p • q) or (p * q) \n"\
    "            (Θ,Θ)→Θ  :==>  Causes a tri-symmetrical translation around the hue wheel.  "\
                "For all non-null hues (o,p,q) ∈ Θ³, o := (p * q) means "\
                "o==(q * p), p==(q * o), and q==(o * p).  "\
                "In the case of null, (w * q)==>w, and (q * w)==>w, for any q ∈ Θ."}, 
    {"midhue", 
    hue_midhue_op, METH_O, 
    "Midhue (p|q) \n"\
    "            (Θ,Θ)→Θ  :==>  Gives the nearest hue equidistant between p and q.  "\
                "For any hues (o,p,q) ∈ Θ³, o := (p|q) means "\
                "o==(p+(p>>q)/2), p==(q-(o>>q)*2), and q==(o+(o<<p)).  "\
                "In the case of null, (w|q)==>w, and (q|w)==>w, for any q ∈ Θ."}, 
    {"inverse_midhue", 
    hue_inverse_midhue_op, METH_O, 
    "Inverse-Midhue (|o / q) or (o/q) \n"\
    "            (Θ,Θ)→Θ  :==>  The forward full-inverse of midue.  "\
                "For any hues (o,p,q) ∈ Θ³, if o := (p|q), then q := (o/p), and p := (o/q)."\
                "In the case of null, (w/q)==>(~q), and (q/w)==>w, for any q ∈ Θ."}, 
    //        (p / r |) 
    {"hue_flip", 
    hue_flip_op, METH_O, 
    "Hie-Flip (p % q) \n"\
    "            (Θ,Θ)→Θ  :==>  A reverse pseudo-inverse of midue; for o := (p % q), o is the reflection of p "\
                "over the diametric axis defined from q through w to ~q, where (p % q)==(p % ~q)"}, 
    
    {"rotate", 
    hue_rotate_op, METH_O, 
    "Hue-Rotate (p + n) \n"\
    "            (Θ,ℝ)→Θ  :==>  For q := (p+n) q equals p rotated clockwise by n, modulo 6.  "\
                "The right-inverse of huediff."}, 
    {"reverse_rotate", 
    hue_inverse_rotate_op, METH_O, 
    "Inverse-Hue-Rotate (p - n) \n"\
    "            (Θ,ℝ)→Θ  :==>  Rotates a hue counter-clockwise by n, modulo 6.  "\
                "The right-inverse of huediff; such that q==(p - (p<<q))."}, 
    
    {"huediff", 
    huediff_op, METH_O, 
    "Huediff (p→q) or (p>>q) \n"\
    "            (Θ,Θ)→ℝ  :==>  For n := (p→q), n is the signed, clockwise distance from p to q (mod 6).."}, 
    {"reverse_huediff", 
    hue_reverse_huediff_op, METH_O, 
    "Reverse-Huediff (p←q) or (p<<q) \n"\
    "            (Θ,Θ)→ℝ  :==>  The the signed, clockwise distance from q to p, (symmetric mod 6)."}, 
    
    {"huelog", 
    hue_logarithm_func, METH_O, 
    "Hue-Logarithm (logₚ(o)) or (o.huelog(p)) \n"\
    "            (Θ,Θ)→ℝ  :==>  For any (p, q) ∈ Θ², and (n, m) ∈ ℝ², where q := p**n, "
                "huelog is defined suchthat m := q.huelog(p) requires that (p**m)==q==(p**n) is true."}, 
    {"reverse_huelog", 
    hue_reverse_logarithm_func, METH_O, 
    "Reverse-Hue-Logarithm (logₒ(p)) or (p.huelog(o)) \n"\
    "            (Θ,Θ)→ℝ  :==>  The reverse logarithm of two Hues.  Handy for creating unary "\
                "huelog-base-q functions via hlog_q := q.reverse_huelog; or similar."}, 
    
//    {"invert", 
//    hue_invert_op, METH_O, 
//    "Invert / Complement (p̄) or (~p) \n"\
//    "            (Θ)→Θ  :==>  For q := (~p), q equals p rotated fully by ±3.0 (mod 6).  "\
//                "For null, (~w)==>w, and for any p ∈ Θ, (p|~p)==>w, to avoid things like ‘±’."}, 
//    
    {NULL,              NULL}           /* sentinel */
};


/* GetSet table */
static PyGetSetDef
hue_getset[] = {
    {"redindex", 
    hue_get_redindex, NULL,
     "The distance clockwise from red as a real number modulo 6, defined as p.redindex := (r >> p), where >> is the huediff operator, a binary metric mapping distance between hues as a real number ((Θ.Θ)→ℝ, where Θ is the set of all hue objects).  This is the standard for conversions between Θ and ℝ, such that for any p ∈ Θ, (Hue(p.redindex) == p) is always true, so the functions f(x):= Hue(x), and g(x):= (x.redindex) are each other’s inverse.", 
     NULL}, 
    {"greenindex", 
    hue_get_greenindex, NULL,
     "The distance clockwise from green as a value x ∈ ℝ (mod 6).  For any p ∈ Θ, (p.greenindex == (p.redindex - 2.0) % 6)  is always true.", 
     NULL}, 
    {"blueindex", 
    hue_get_blueindex, NULL,
     "The distance clockwise from blue as a value x ∈ ℝ (mod 6).  For any p ∈ Θ, (p.blueindex == (p.redindex + 2.0) % 6)  is always true.", 
     NULL}, 
    {NULL}  /* Sentinel */
};



/* Algebraic methods table */

static PyNumberMethods
hue_as_number = {
    .nb_add = hue_rotate_op,
    .nb_subtract = hue_inverse_rotate_op,
    .nb_multiply = hue_multiply_op,
    .nb_remainder = hue_flip_op,
//    0,       /* nb_divmod */
    .nb_power = hue_power_op,
//    0,          /* nb_negative */
//    0,        /* nb_positive */
//    0,          /* nb_absolute */
    .nb_bool = hue_bool_op,
    .nb_invert = hue_invert_op,
    .nb_lshift = hue_reverse_huediff_op,
    .nb_rshift = huediff_op,
//    0,                  /* nb_and */
//    0,                  /* nb_xor */
    .nb_or = hue_midhue_op,
//    0,                  /* nb_int */
//    0,                  /* nb_reserved */
//    0,                  /* nb_float */
//    0,                  /* nb_inplace_add */
//    0,                  /* nb_inplace_subtract */
//    0,                  /* nb_inplace_multiply */
//    0,                  /* nb_inplace_remainder */
//    0,                  /* nb_inplace_power */
//    0,                  /* nb_inplace_lshift */
//    0,                  /* nb_inplace_rshift */
//    0,                  /* nb_inplace_and */
//    0,                  /* nb_inplace_xor */
//    0,                  /* nb_inplace_or */
//    0,                  /* nb_floor_divide */
    .nb_true_divide = hue_inverse_midhue_op,
//    0,                  /* nb_inplace_floor_divide */
//    0,                  /* nb_inplace_true_divide */
};

//PyTypeObject Hue_Type = {
//    PyVarObject_HEAD_INIT(&PyType_Type, 0)
//    "Hue",                                        /* tp_name */
//    sizeof(PyFloatObject),            /* tp_basicsize */
//    0,
//    (destructor)hue_dealloc,                              /* tp_dealloc */
//    0,                                          /* tp_vectorcall_offset */
//    0,                                          /* tp_getattr */
//    0,                                          /* tp_setattr */
//    0,                                          /* tp_as_async */
//    (reprfunc)hue_repr,                                 /* tp_repr */
//    &hue_as_number,                           /* tp_as_number */
//    0,                                          /* tp_as_sequence */
//    0,                                          /* tp_as_mapping */
//    (hashfunc)hash,                                 /* tp_hash */
//    0,                                          /* tp_call */
//    (reprfunc)hue_str,                                          /* tp_str */
//    PyObject_GenericGetAttr,                    /* tp_getattro */
//    0,                                          /* tp_setattro */
//    0,                                          /* tp_as_buffer */
//    Py_TPFLAGS_DEFAULT,               /* tp_flags */
//    "Hue objects exist in a continuum along a tri-radially symmetrical circle (except for w, the null hue, aka 'key').  At the three positive focii sit r, g, b, the primary hues (aka 'red', 'green', 'blue'), and opposite each are the secondary or inverse hues, c, m, y, ('cyan', 'magenta', 'yellow') forming a six-sided cyclic order (r, y, g, c, b, m, [r...]), which, combined with w, form the seven 'whole' or 'integral' hues.  Finally, between each adjacent pair of the six cyclic whole hues, are the tertiary hues, o, l, t, a, i, f ('orange', 'yellow', 'teal', 'aqua', 'indigo', 'fuchsia').  They extend the cyclic order to (r, o, y, l, g, t, c, a, b, i, m, f), and complete the set of thirteen named hues.  More discrete hues are written using midhue notation, under which y := (r|g), and l := (y|g), so to describe the hue midway between l and g, you would write (g|l).  This vertical line is also the midhue operator, and, aside from unary inverse (~x), midhue is the most basic operation on hue objects.  Other operations between two hues include inverse-midhue (p/q), hue-flip (p%q), and hue-multiply (p*q), as well as huediff (p>>q), reverse-huediff (p<<q), [and hue-log (p log q)].  Operations with Real numbers include rotate (h+n), inverse-rotate (h-n), and hue-power (h**n).",                           /* tp_doc */
//    0,                                          /* tp_traverse */
//    0,                                          /* tp_clear */
//    (richcmpfunc)hue_richcompare,                          /* tp_richcompare */
//    0,                                          /* tp_weaklistoffset */
//    0,                                          /* tp_iter */
//    0,                                          /* tp_iternext */
//    hue_methods,                              /* tp_methods */
//    0,                                          /* tp_members */
//    hue_getset,                               /* tp_getset */
//    0,                                          /* tp_base */
//    0,                                          /* tp_dict */
//    0,                                          /* tp_descr_get */
//    0,                                          /* tp_descr_set */
//    0,                                          /* tp_dictoffset */
//    (initproc)hue_init,                                          /* tp_init */
//    0,                                          /* tp_alloc */
//    PyType_GenericNew,                                  /* tp_new */
//};


/* Module definition */

static PyModuleDef
huecoremodule = {
    PyModuleDef_HEAD_INIT,
    "huecore",
    "Hue algebra module",
    -1,
    NULL, NULL, NULL, NULL, NULL
};

PyMODINIT_FUNC
PyInit_huecore(void)
{
    
    Hue_Type.tp_name = "hue";
    Hue_Type.tp_basicsize = sizeof(HueObject);
    Hue_Type.tp_flags = Py_TPFLAGS_DEFAULT;
    Hue_Type.tp_doc = "Hue objects exist in a continuum along a tri-radially symmetrical circle (except for w, the null hue, aka 'key').  At the three positive focii sit r, g, b, the primary hues (aka 'red', 'green', 'blue'), and opposite each are the secondary or inverse hues, c, m, y, ('cyan', 'magenta', 'yellow') forming a six-sided cyclic order (r, y, g, c, b, m, [r...]), which, combined with w, form the seven 'whole' or 'integral' hues.  Finally, between each adjacent pair of the six cyclic whole hues, are the tertiary hues, o, l, t, a, i, f ('orange', 'yellow', 'teal', 'aqua', 'indigo', 'fuchsia').  They extend the cyclic order to (r, o, y, l, g, t, c, a, b, i, m, f), and complete the set of thirteen named hues.  More discrete hues are written using midhue notation, under which y := (r|g), and l := (y|g), so to describe the hue midway between l and g, you would write (g|l).  This vertical line is also the midhue operator, and, aside from unary inverse (~x), midhue is the most basic operation on hue objects.  Other operations between two hues include inverse-midhue (p/q), hue-flip (p%q), and hue-multiply (p*q), as well as huediff (p>>q), reverse-huediff (p<<q), [and hue-log (p log q)].  Operations with Real numbers include rotate (h+n), inverse-rotate (h-n), and hue-power (h**n).";
    Hue_Type.tp_new = PyType_GenericNew;
    Hue_Type.tp_init = (initproc)hue_init;
    Hue_Type.tp_dealloc = (destructor)hue_dealloc;
    Hue_Type.tp_repr = (reprfunc)hue_repr;
    Hue_Type.tp_str = (reprfunc)hue_str;
    Hue_Type.tp_hash = (hashfunc)hash;
    Hue_Type.tp_as_number = &hue_as_number;
    Hue_Type.tp_richcompare = (richcmpfunc)hue_richcompare;
    Hue_Type.tp_methods = &(*hue_methods);
    Hue_Type.tp_getset = &(*hue_getset);
    
    
    if (PyType_Ready(&Hue_Type) < 0)
        return NULL;

    PyObject* m = PyModule_Create(&huecoremodule);
    if (!m)
        return NULL;

    Py_INCREF(&Hue_Type);
    PyModule_AddObject(m, "hue",
        (PyObject*)&Hue_Type);

    return m;
}


