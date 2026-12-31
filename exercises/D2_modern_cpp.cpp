#include<cstddef>
#include<iostream>
#include<memory>
#include<utility>
#include<vector>
class Buffer{
    public:
    explicit Buffer(std::size_t n):data_(std::make_unique<char[]>(n)),size_(n){std::cout<<"alloc"<<size_<<std::endl;}//显式构造
    //data_ will get automatically released when the Buffer object is destroyed, so we don't need to define a destructor.
    Buffer(const Buffer&)=delete;//delete the example :Buffer(a)=b;
    Buffer& operator=(const Buffer&)=delete;//delete the example:Buffer a(10);Buffer b(20); b=a;
    Buffer(Buffer&& other) noexcept :data_(std::move(other.data_)),size_(other.size_){other.size_=0;std::cout<<"move"<<size_<<std::endl;}//移动构造函数
    Buffer& operator=(Buffer&& other) noexcept{
        if(this!=&other){
            data_=std::move(other.data_);//the use of std::move:Buffer a(10);Buffer b(std::move(a));
            size_=other.size_;
            other.size_=0;
        }
        return *this;
    }
    std::size_t size() const{return size_;}
    private:
    std::unique_ptr<char[]> data_;
    std::size_t size_=0;
};
int main(){
    std::vector<Buffer> bufs;
    bufs.reserve(3);
    for(std::size_t i=0;i<3;i++){
        bufs.emplace_back(16*i);//emplace_back 来代替 push_back,避免了不必要的拷贝构造函数调用
    }
    std::cout<<"---shared_ptr---"<<std::endl;
    auto p=std::make_shared<Buffer>(42);
    std::cout<<"use_count:"<<p.use_count()<<std::endl;
    {
    auto q=p;
    std::cout<<"use_count:"<<q.use_count()<<std::endl;
    }
    std::cout<<"use_count:"<<p.use_count()<<std::endl;
    return 0;
}