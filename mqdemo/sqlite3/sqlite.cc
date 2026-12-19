#include "sqlite.h"
#include <assert.h>
#include <vector>

int student_cb(void *ags,int count,char **result,char **filename)
{
    std::vector<std::string> *arr=static_cast<std::vector<std::string>*>(ags);
    arr->push_back(result[0]);
    return 0;
}
const std::string name="test.db";
int main()
{
    SQLite sql(name);
    sql.open();
    const std::string ct="create table if not exists student(id int primary key,name varchar(10),gender varchar(2));";
    
    sql.exce(ct,nullptr,nullptr);

    const std::string insert="insert into student values(1,'张三','男');";
    sql.exce(insert,nullptr,nullptr);
    
    const std::string insert2="insert into student values(2,'李四','男');";
    sql.exce(insert2,nullptr,nullptr);

    const std::string select="select name from student;";
    std::vector<std::string> table;
    assert(sql.exce(select,student_cb,static_cast<void*>(&table)));
    for(auto name:table)
    {
        std::cout<<name<<std::endl;
    }
    sql.close();
    return 0;
}