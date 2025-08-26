#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include "jbigkit_c_source/libjbig/jbig.h" // Corrected include path
#include <stdio.h>
#include <stdlib.h>

/*
 * Original function to decode JBIG to a full PBM bytestream.
 */
static PyObject* jbg_to_pbm_wrapper(PyObject *self, PyObject *args) {
    PyObject *result_obj = NULL;
    const unsigned char *jbig_data;
    Py_ssize_t jbig_data_len;

    if (!PyArg_ParseTuple(args, "y#", &jbig_data, &jbig_data_len)) {
        return NULL;
    }

    // Use a heap-allocated struct to avoid stack size issues.
    struct jbg_dec_state *s = (struct jbg_dec_state*) malloc(sizeof(struct jbg_dec_state));
    if (!s) {
        return PyErr_NoMemory();
    }
    jbg_dec_init(s);

    size_t bytes_consumed = 0;
    int result = jbg_dec_in(s, (unsigned char *)jbig_data, (size_t)jbig_data_len, &bytes_consumed);

    if (result != JBG_EOK) {
        const char *error_msg = jbg_strerror(result);
        PyErr_Format(PyExc_RuntimeError, "JBIG decoding failed: %s (code: %d)", error_msg, result);
        jbg_dec_free(s);
        free(s);
        return NULL;
    }

    unsigned long width = jbg_dec_getwidth(s);
    unsigned long height = jbg_dec_getheight(s);
    unsigned long bitmap_size = jbg_dec_getsize(s);
    unsigned char *bitmap_ptr = jbg_dec_getimage(s, 0);

    if (width == 0 || height == 0 || !bitmap_ptr) {
        PyErr_SetString(PyExc_RuntimeError, "JBIG decoder returned invalid image data.");
        jbg_dec_free(s);
        free(s);
        return NULL;
    }

    char pbm_header[40];
    int header_len = sprintf(pbm_header, "P4\n%lu %lu\n", width, height);

    result_obj = PyBytes_FromStringAndSize(NULL, header_len + bitmap_size);
    if (!result_obj) {
        jbg_dec_free(s);
        free(s);
        return NULL;
    }

    char *result_buffer = PyBytes_AsString(result_obj);
    memcpy(result_buffer, pbm_header, header_len);
    memcpy(result_buffer + header_len, bitmap_ptr, bitmap_size);

    jbg_dec_free(s);
    free(s);

    return result_obj;
}

/*
 * New function to decode JBIG to raw bitmap, width, and height.
 */
static PyObject* decode_jbig_wrapper(PyObject *self, PyObject *args) {
    PyObject *result_tuple = NULL;
    const unsigned char *jbig_data;
    Py_ssize_t jbig_data_len;

    if (!PyArg_ParseTuple(args, "y#", &jbig_data, &jbig_data_len)) {
        return NULL;
    }

    // Use a heap-allocated struct to avoid stack size issues.
    struct jbg_dec_state *s = (struct jbg_dec_state*) malloc(sizeof(struct jbg_dec_state));
    if (!s) {
        return PyErr_NoMemory();
    }
    jbg_dec_init(s);

    size_t bytes_consumed = 0;
    int result = jbg_dec_in(s, (unsigned char *)jbig_data, (size_t)jbig_data_len, &bytes_consumed);

    if (result != JBG_EOK) {
        const char *error_msg = jbg_strerror(result);
        PyErr_Format(PyExc_RuntimeError, "JBIG decoding failed: %s (code: %d)", error_msg, result);
        jbg_dec_free(s);
        free(s);
        return NULL;
    }

    unsigned long width = jbg_dec_getwidth(s);
    unsigned long height = jbg_dec_getheight(s);
    unsigned long bitmap_size = jbg_dec_getsize(s);
    unsigned char *bitmap_ptr = jbg_dec_getimage(s, 0);

    if (width == 0 || height == 0 || !bitmap_ptr) {
        PyErr_SetString(PyExc_RuntimeError, "JBIG decoder returned invalid image data.");
        jbg_dec_free(s);
        free(s);
        return NULL;
    }
    
    // THE FIX IS HERE: Use "kk" for two unsigned longs.
    result_tuple = Py_BuildValue("(y#kk)", bitmap_ptr, (Py_ssize_t)bitmap_size, width, height);
    
    if (!result_tuple) {
        jbg_dec_free(s);
        free(s);
        return NULL;
    }

    jbg_dec_free(s);
    free(s);

    return result_tuple;
}

// --- Standard Python C Extension Boilerplate ---

static PyMethodDef JbigMethods[] = {
    {"jbg_to_pbm",  jbg_to_pbm_wrapper, METH_VARARGS, "Decode a JBIG bytestream to a PBM bytestream."},
    {"decode", decode_jbig_wrapper, METH_VARARGS, "Decode a JBIG bytestream to a tuple of (raw_bitmap, width, height)."},
    {NULL, NULL, 0, NULL}
};

static struct PyModuleDef jbigmodule = {
    PyModuleDef_HEAD_INIT,
    "_jbigkitpy",
    "Internal C module for jbigkitpy.",
    -1,
    JbigMethods
};

PyMODINIT_FUNC PyInit__jbigkitpy(void) {
    return PyModule_Create(&jbigmodule);
}