#include <assist/pylib/AssistPython.h>

#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/core/Context.h>
#include <assist/xml/XmlLoader.h>

namespace assist::pylib {

//PyObject * new_vec_d(PyObject */*self*/, PyObject * /*args*/) {
//    return AssistPython::makePyNew<std::vector<double>>();
//}


PyObject * assist_load_xml(PyObject */*self*/, PyObject * args) {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());
    std::string * filename = pargs->template get<0>();

    xml::load_context_model(*filename);

    return AssistPython::returnNone();
}

static PyModuleDef * getModule() {
    static PyMethodDef module_commands[] = {
        {"load_xml",  assist_load_xml, METH_VARARGS, "Load XML File."},
//        {"new_vec_d",  new_vec_d, METH_VARARGS, "Get the root context."},
        {NULL, NULL, 0, NULL}        /* Sentinel */
    };

    static struct PyModuleDef libassist_pylib_core_Module = {
        PyModuleDef_HEAD_INIT,
        "pylib_xml",   /* name of module */
        NULL, /* module documentation, may be NULL */
        -1,       /* size of per-interpreter state of the module,
                     or -1 if the module keeps state in global variables. */
        module_commands,
        NULL,
        NULL,
        NULL,
        NULL
    };

    return &libassist_pylib_core_Module;
}


PyMODINIT_FUNC PyInit_libassist_xml_pylib(void) {
    static PyObject* m_assistObject = NULL;
    if (m_assistObject == NULL) m_assistObject = PyModule_Create(getModule());
    return m_assistObject;
}


static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    AssistPythonModule::make_module_available(PyInit_libassist_xml_pylib());
}

}
