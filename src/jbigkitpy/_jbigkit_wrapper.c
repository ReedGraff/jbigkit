#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include "jbigkit_c_source/libjbig/jbig.h"
#include <stdio.h>
#include <stdlib.h>

/* Callback invoked by jbg_enc_out to collect compressed data chunks.
   'file' is expected to be a PyListObject* used to accumulate bytes objects. */
static void python_data_out(unsigned char *start, size_t len, void *file) {
    PyObject *byte_chunks_list = (PyObject *)file;
    PyObject *chunk = PyBytes_FromStringAndSize((const char *)start, len);
    if (chunk == NULL) {
        PyErr_SetString(PyExc_MemoryError, "Failed to create bytes object in callback.");
        return;
    }

    PyList_Append(byte_chunks_list, chunk);
    Py_DECREF(chunk);
}

/* Encode a raw bitmap to JBIG. Arguments: (bytes bitmap, unsigned long width, unsigned long height)
   Returns a bytes object containing the JBIG bytestream. */
static PyObject* encode_jbig_wrapper(PyObject *self, PyObject *args) {
    const unsigned char *bitmap_data;
    Py_ssize_t bitmap_data_len;
    unsigned long width, height;

    if (!PyArg_ParseTuple(args, "y#kk", &bitmap_data, &bitmap_data_len, &width, &height)) {
        return NULL;
    }

    PyObject *byte_chunks_list = PyList_New(0);
    if (!byte_chunks_list) {
        return NULL;
    }

    struct jbg_enc_state s;
    unsigned char *p_bitmap = (unsigned char *)bitmap_data;
    unsigned char **planes = &p_bitmap;

    /* Initialize encoder and set callback to collect output chunks. */
    jbg_enc_init(&s, width, height, 1, planes, python_data_out, (void *)byte_chunks_list);

    /* Use default encoding options similar to pbmtojbg. */
    jbg_enc_options(&s, JBG_ILEAVE | JBG_SMID, JBG_TPDON | JBG_TPBON | JBG_DPON, 0, 0, 0);

    /* Perform encoding; python_data_out will be called for output data. */
    jbg_enc_out(&s);

    if (PyErr_Occurred()) {
        Py_DECREF(byte_chunks_list);
        jbg_enc_free(&s);
        return NULL;
    }

    PyObject *separator = PyBytes_FromString("");
    PyObject *final_jbig_bytes = PyObject_CallMethod(separator, "join", "O", byte_chunks_list);

    Py_DECREF(separator);
    Py_DECREF(byte_chunks_list);
    jbg_enc_free(&s);

    return final_jbig_bytes;
}

/* Decode a JBIG bytestream. Arguments: (bytes jbig_data)
   Returns a tuple (raw_bitmap_bytes, width, height). */
static PyObject* decode_jbig_wrapper(PyObject *self, PyObject *args) {
    PyObject *result_tuple = NULL;
    const unsigned char *jbig_data;
    Py_ssize_t jbig_data_len;

    if (!PyArg_ParseTuple(args, "y#", &jbig_data, &jbig_data_len)) {
        return NULL;
    }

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

/* Python module method definitions */
static PyMethodDef JbigMethods[] = {
    {"decode", decode_jbig_wrapper, METH_VARARGS, "Decode a JBIG bytestream to (raw_bitmap, width, height)."},
    {"encode", encode_jbig_wrapper, METH_VARARGS, "Encode a raw bitmap (bytes), width, and height into JBIG bytes."},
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