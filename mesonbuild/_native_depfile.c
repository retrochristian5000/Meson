/* SPDX-License-Identifier: Apache-2.0 */
/* Copyright 2026 WHP contributors */
#define PY_SSIZE_T_CLEAN
#include <Python.h>

typedef struct {
    Py_UCS4 *data;
    Py_ssize_t len;
    Py_ssize_t capacity;
} Token;

static int push(Token *token, Py_UCS4 ch)
{
    if (token->len == token->capacity) {
        const Py_ssize_t maximum = PY_SSIZE_T_MAX / (Py_ssize_t)sizeof(Py_UCS4);
        if (token->capacity >= maximum) {
            PyErr_NoMemory();
            return -1;
        }
        Py_ssize_t next = token->capacity == 0 ? 64 :
            (token->capacity > maximum / 2 ? maximum : token->capacity * 2);
        Py_UCS4 *data = PyMem_Realloc(token->data, (size_t)next * sizeof(*data));
        if (data == NULL) {
            PyErr_NoMemory();
            return -1;
        }
        token->data = data;
        token->capacity = next;
    }
    token->data[token->len++] = ch;
    return 0;
}

static int emit(Token *token, PyObject *list)
{
    PyObject *value = token->len == 0 ? PyUnicode_New(0, 0) :
        PyUnicode_FromKindAndData(PyUnicode_4BYTE_KIND, token->data, token->len);
    if (value == NULL) {
        return -1;
    }
    int status = PyList_Append(list, value);
    Py_DECREF(value);
    token->len = 0;
    return status;
}

static PyObject *parse(PyObject *self, PyObject *lines)
{
    (void)self;
    PyObject *iterator = PyObject_GetIter(lines);
    PyObject *rules = PyList_New(0);
    PyObject *targets = PyList_New(0);
    PyObject *deps = PyList_New(0);
    PyObject *line = NULL;
    Token token = {0};
    int in_deps = 0;
    if (iterator == NULL || rules == NULL || targets == NULL || deps == NULL) {
        goto fail;
    }
    while ((line = PyIter_Next(iterator)) != NULL) {
        if (!PyUnicode_Check(line)) {
            PyErr_SetString(PyExc_TypeError, "depfile lines must be strings");
            goto fail;
        }
#if PY_VERSION_HEX < 0x030C0000
        if (PyUnicode_READY(line) < 0) {
            goto fail;
        }
#endif
        Py_ssize_t length = PyUnicode_GET_LENGTH(line);
        int synthetic_newline = length == 0 || PyUnicode_READ_CHAR(line, length - 1) != '\n';
        Py_UCS4 escape = 0;
        int kind = PyUnicode_KIND(line);
        const void *data = PyUnicode_DATA(line);
        for (Py_ssize_t i = 0; i < length || synthetic_newline; ) {
            Py_UCS4 ch;
            if (i < length) {
                ch = PyUnicode_READ(kind, data, i++);
            } else {
                ch = '\n';
                synthetic_newline = 0;
            }
            if (escape != 0) {
                if (escape == '$' && ch != '$' && push(&token, '$') < 0) {
                    goto fail;
                }
                if (escape == '\\' && ch == '\n') {
                    continue;
                }
                escape = 0;
            } else if (ch == '\\' || ch == '$') {
                escape = ch;
                continue;
            } else if (ch == ' ' || ch == '\n') {
                if (token.len != 0 && emit(&token, in_deps ? deps : targets) < 0) {
                    goto fail;
                }
                if (ch == '\n') {
                    PyObject *rule = PyTuple_Pack(2, targets, deps);
                    if (rule == NULL) {
                        goto fail;
                    }
                    int status = PyList_Append(rules, rule);
                    Py_DECREF(rule);
                    if (status < 0) {
                        goto fail;
                    }
                    Py_CLEAR(targets);
                    Py_CLEAR(deps);
                    targets = PyList_New(0);
                    deps = PyList_New(0);
                    if (targets == NULL || deps == NULL) {
                        goto fail;
                    }
                    in_deps = 0;
                }
                continue;
            } else if (ch == ':') {
                if (emit(&token, targets) < 0) {
                    goto fail;
                }
                in_deps = 1;
                continue;
            }
            if (push(&token, ch) < 0) {
                goto fail;
            }
        }
        Py_CLEAR(line);
        if (PyErr_CheckSignals() < 0) {
            goto fail;
        }
    }
    if (PyErr_Occurred()) {
        goto fail;
    }
    goto done;
fail:
    Py_CLEAR(rules);
done:
    Py_XDECREF(line);
    Py_XDECREF(iterator);
    Py_XDECREF(targets);
    Py_XDECREF(deps);
    PyMem_Free(token.data);
    return rules;
}

static PyMethodDef methods[] = {
    {"parse", parse, METH_O, "Parse dependency-file lines."},
    {NULL, NULL, 0, NULL}
};

static struct PyModuleDef module = {
    PyModuleDef_HEAD_INIT, "_native_depfile", NULL, -1, methods,
    NULL, NULL, NULL, NULL
};

PyMODINIT_FUNC PyInit__native_depfile(void)
{
    return PyModule_Create(&module);
}
