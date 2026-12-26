#include "core/localization.hpp"
#include <chrono>
#include <cstdio>
using namespace endfield::core;
int main(){
    size_t bytes=0, count=0;
    const auto catalog=translationCatalog();
    const auto start=std::chrono::steady_clock::now();
    for(int n=0;n<1000;++n) for(auto& e:catalog){
        if(e.english.find('{')!=e.english.npos) continue;
        bytes+=localized(e.english,e.simplifiedChinese,Language::traditionalChinese).size();
        ++count;
    }
    const auto elapsed=std::chrono::steady_clock::now()-start;
    std::printf("%zu calls, %zu bytes, %.2f ms\n",count,bytes,std::chrono::duration<double,std::milli>(elapsed).count());
}
