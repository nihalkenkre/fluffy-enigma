#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include <structmember.h>

#include "vulkan_objects.h"
#include "utils.h"

static PyObject *init(PyObject *self)
{
    DEBUG_LOG("init\n");
    Instance_Create();
    Instance_Instance();
    Instance_GetPhysicalDeviceData();

    return Py_None;
}

static PyObject *shutdown(PyObject *self)
{
    Instance_Destroy();

    return Py_None;
}

static PyMethodDef VulkanMethods[] = {
    {"init", (PyCFunction)init, METH_NOARGS, "Initialize Vulkan"},
    {"shutdown", (PyCFunction)shutdown, METH_NOARGS, "Shutdown Vulkan"},
    {NULL, NULL, 0, NULL}};

static struct PyModuleDef VulkamModuleDef = {
    PyModuleDef_HEAD_INIT,
    "vulkan",
    NULL,
    -1,
    VulkanMethods};

PyMODINIT_FUNC PyInit_vulkan(void)
{
    PyObject *module = PyModule_Create(&VulkamModuleDef);

    if (module == NULL)
    {
        PyErr_SetString(PyExc_Exception, "Could not create module\n");
        return NULL;
    }

    return module;
}