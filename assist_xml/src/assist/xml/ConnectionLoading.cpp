#include <assist/xml/ConnectionLoading.h>

namespace assist::xml {

static ConnectionLoading * s_loading = NULL;

ConnectionLoading::~ConnectionLoading() {
    s_loading = NULL;
}

ConnectionLoading::SPtr ConnectionLoading::allocate() {
    SPtr res(new ConnectionLoading());
    s_loading = res.get();
    return res;
}

std::vector<BaseConnectionLoading::SPtr> & ConnectionLoading::getConnections() {
    return s_loading->m_connections;
}

}

