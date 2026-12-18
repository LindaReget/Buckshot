#include "h.h"

Socket::Socket(std::string url) : url{url} {
    pre.push_back("");
    msg.push_back("");
    fin.push_back(false);
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_CONNECT_ONLY, 2L);
    CURLcode code = curl_easy_perform(curl);
    ok = code == CURLE_OK;
}
Socket::~Socket(){ if(curl){ curl_easy_cleanup(curl); } }
void Socket::close(){ if(curl){ curl_easy_cleanup(curl); } ok = false; }
bool Socket::getState(){ return ok; }
void Socket::sendStr(std::string str){
    if(!ok){ return; }
    size_t sent{};
    CURLcode code = curl_ws_send(curl, str.data(), str.size(), &sent, 0, CURLWS_TEXT);
    ok = code == CURLE_OK;
}
void Socket::poll(){
    if(!ok){ return; }
    size_t rec{};
    const struct curl_ws_frame *frame = nullptr;
    CURLcode code = curl_ws_recv(curl, &buffer, sizeof(buffer), &rec, &frame);
    if(code == CURLE_OK){
        int index{};
        while(static_cast<int>(rec) - index != 0){
            std::string &pres = pre[pre.size() - 1];
            std::string &msgs = msg[msg.size() - 1];
            if(pres.size() < 8){
                int diff = std::min(rec - index, 8 - pres.size());
                pres.append(buffer + index, diff);
                index += diff;
            }
            size_t payload = std::min(rec - index, std::stoi(pres, nullptr, 16) - msgs.size());
            msgs.append(buffer + index, std::min(rec - index, payload));
            if(msgs.size() == std::stoi(pres, nullptr, 16) && pres.size() == 8){
                fin[fin.size() - 1] = true;
                pre.push_back("");
                msg.push_back("");
                fin.push_back(false);
            }
            index += payload;
        }
    }
    ok = code == CURLE_AGAIN || code == CURLE_OK;
}
std::string Socket::consume(){
    if(!ok){ return ""; }
    if(fin[0] == true){
        fin.erase(fin.begin());
        pre.erase(pre.begin());
        std::string temp = msg[0];
        msg.erase(msg.begin());
        return temp;				
    } 
    else{ return ""; }
}
int Socket::remaining(){ return static_cast<int>(fin.size() - 1); }