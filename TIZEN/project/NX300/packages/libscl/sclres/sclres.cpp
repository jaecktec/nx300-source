#include "sclres.h"

using namespace sclres;

SclRes::SclRes()
{
    m_resource_directory.clear();
}

SclRes::~SclRes()
{

}

void SclRes::set_resource_directory(const char *directory)
{
    m_resource_directory = directory;
}

const char* SclRes::get_resource_directory()
{
    return m_resource_directory.c_str();
}