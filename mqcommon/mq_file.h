#ifndef _M_FILE_
#define _M_FILE_
#include <iostream>
#include <string>
#include <sys/stat.h>
#include <cstdio>
#include <fstream>
#include <cstring>


#include "mq_mylog.h"

namespace mymq
{
    class File
    {
    public:
        File(const std::string &name) : _filename(name)
        {
        }

        bool exists()
        {
            struct stat st;
            return (stat(_filename.c_str(), &st) == 0);
        }
        size_t size()
        {
            struct stat st;
            if (stat(_filename.c_str(), &st) != 0)
            {
                ELOG("文件不存在");
                return 0;
            }
            return st.st_size;
        }
        bool read(std::string &body)
        {
            size_t fsize = this->size();
            body.resize(fsize);
            return read(&body[0], 0, fsize);
        }
        bool read(char *body, size_t offset, size_t len)
        {
            std::ifstream ifs(_filename, std::ios::binary | std::ios::in);
            if (ifs.is_open() == false)
            {
                ELOG("文件打开失败,无法读取");
            }

            ifs.seekg(offset, std::ios::beg);

            ifs.read(body, len);
            if (ifs.good() == false)
            {
                ELOG("%s 文件读取数据失败！！", _filename.c_str());
                ifs.close();
                return false;
            }

            ifs.close();
            return true;
        }
        bool write(const std::string &body)
        {
            size_t size = body.size();
            return write(body.c_str(), 0, size);
        }
        bool write(const char *body, size_t offset, size_t len)
        {
            std::fstream fs(_filename, std::ios::binary | std::ios::in | std::ios::out);
            if (fs.is_open() == false)
            {
                ELOG("文件打开失败 无法写入");
                return false;
            }
            fs.seekp(offset, std::ios::beg);
            fs.write(body, len);
            if (fs.good() == false)
            {
                ELOG("%s 文件读取数据失败！！", _filename.c_str());
                fs.close();
                return false;
            }

            fs.close();
            return true;
        }
        static bool createfile(const std::string &filename)
        {
            std::fstream ofs(filename, std::ios::binary | std::ios::out);
            if (ofs.is_open() == false)
            {
                ELOG("%s 文件打开失败！", filename.c_str());
                return false;
            }
            ofs.close();
            return true;
        }
        static bool removefile(const std::string &name)
        {
            return (::remove(name.c_str()) == 0);
        }
        static bool createdir(const std::string &path)
        {
            size_t slow=0, pos;
            while (slow < path.size())
            {
                size_t pos = path.find("/", slow);
                if (pos == std::string::npos)
                {
                    return (mkdir(path.c_str(), 0775) == 0);
                }

                size_t ret=mkdir(path.substr(0, pos).c_str(), 0775);
                if (ret != 0 && errno != EEXIST)
                {
                    ELOG("创建目录 %s 失败: %s", path.substr(slow, pos).c_str(), strerror(errno));
                    return false;
                }
                slow += 1;
            }
            return true;
        }
        static bool removedir(const std::string &path)
        {
            std::string rm="rm -rf "+path;
            return (system(rm.c_str())==-1);
        }
        bool rename(const std::string &nname)
        {
            return (::rename(_filename.c_str(), nname.c_str()) == 0);
        }
        static std::string parentdir(const std::string &filename)
        {
            size_t pos = filename.find_last_of("/");
            if (pos == std::string::npos)
            {
                return "./";
            }

            return filename.substr(0, pos);
        }

    private:
        std::string _filename;
    };
}
#endif