#include <assist/xml/ConnectionLoading.h>

namespace assist::xml {

static std::vector<BaseConnectionLoading::SPtr> s_connections;

std::vector<BaseConnectionLoading::SPtr> & ConnectionLoading::getConnections() { return s_connections; }


}

