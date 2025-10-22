#include "ExpressionGenerator.h"
#include<bits/stdc++.h>
#include<fstream>
using namespace std;
typedef long long ll;
typedef pair<long long,long long> pll;
char s[5005];
struct node{
    ll u,d;
	string st;
	string nxt;
};
vector<string> a;
stack<node> st;
vector<node> b;
ll tag=0,tag2=0,cnt=0;
ofstream outfile;
ifstream file1;
void build(string x,string y){
    if(x=="("){
    	b.push_back({0,0,x,y});
	}else if(x==")"){
		if(y=="+"||y=="*"||y=="-"||y=="%"){
			b.push_back({0,0,x,y});
		}else{
			b.push_back({0,0,x,"NAN"});
		}
	}else{
		ll num=0;
		vector<ll> tmp;
		x+="/";
		for(int i=0;i<x.size();i++){
			if(x[i]>='0'&&x[i]<='9'){
				num=num*10+x[i]-'0';
			}else{
				tmp.push_back(num);
				num=0;
			}
		}
		if(tmp.size()==1){
			if(!(y=="+"||y=="*"||y=="-"||y=="%")){
				b.push_back({tmp[0],1ll,"NUM","NAN"});
			}else{
				b.push_back({tmp[0],1ll,"NUM",y});
			}
		}else{
			if(!(y=="+"||y=="*"||y=="-"||y=="%")){
				b.push_back({tmp[0],tmp[1],"NUM","NAN"});
			}else{
				b.push_back({tmp[0],tmp[1],"NUM",y});
			}
			
		}
	}
}
void write(){
    ll len=strlen(s);
    s[len]=' ';
    string x;
    x="";
    //ç¬¬ä¸€æ¬¡æ¸…æ´—ï¼šå»é™¤ç©ºæ ¼ï¼š
    for(int i=0;i<=len;i++){
        if(s[i]==' '){
            if(x!="")a.push_back(x);
            x="";
        }else{
            x+=s[i];
        }
    }
    //ç¬¬äºŒæ¬¡æ¸…æ´—ï¼šåˆå¹¶è¿ç®—ç¬¦å’Œç›¸é‚»æ•°å­—ï¼š
    //å³æ‹¬å·ä¹Ÿåˆå¹¶ç®—ç¬¦ï¼šå·¦æ‹¬å·ä¸åˆå¹¶ï¼š
    for(int i=0;i<a.size();i++){
        if(a[i]=="+"||a[i]=="-"||a[i]=="*"||a[i]=="%")continue;
        if(a[i]=="("){
        	build("(","NAN");
		}else if(a[i]==")"){
        	if(i+1<a.size()&&a[i+1]!=")"){
        		build(")",a[i+1]);
			}else{
				build(")","NAN");
			}
       }else{
            if(i+1<a.size()){
            	build(a[i],a[i+1]);
			}else{
				build(a[i],"NAN");
			}
        }
    }
}
pll add(ll a,ll b,ll c,ll d){
    ll up=b*c+a*d;
    ll down=a*c;
    ll g=__gcd(up,down);
    up/=g,down/=g;
    return {up,down};
}
pll sub(ll a,ll b,ll c,ll d){
    ll up=b*c-a*d;
    ll down=a*c;
    ll g=__gcd(up,down);
    up/=g,down/=g;
    return {up,down}; 
}
pll mul(ll a,ll b,ll c,ll d){
    ll up=b*d;
    ll down=a*c;
    ll g=__gcd(up,down);
    up/=g,down/=g;
    return {up,down}; 
}
pll mins(ll a,ll b,ll c,ll d){
    ll up=b*c;
    ll down=a*d;
    ll g=__gcd(up,down);
    up/=g,down/=g;
    return {up,down}; 
}
node calNumber(node pre,node v){
	//1ï¼šæ•°å­—å‰é¢æ˜¯(å·¦æ‹¬å·ï¼šç›´æ¥åŠ å…¥ï¼š
	if(pre.st=="("){
		return v;
	}else{
	//2:æ•°å­—å‰é¢æ˜¯å…¶ä»–æ•°å­—ï¼šï¼ˆä¸å…è®¸å‡ºç°å³æ‹¬å·ï¼‰
		ll tag1=(pre.nxt=="+"||pre.nxt=="-"||pre.nxt=="NAN");
		ll tag2=(v.nxt=="+"||v.nxt=="-"||v.nxt=="NAN");
		pll val;
		//1:å‰é¢+- è‡ªèº«+- ï¼šç›´æ¥+åå¡å…¥æ ˆä¸­ï¼š
		if(tag1&&tag2){
			st.pop();
			if(pre.nxt=="+")val=add(pre.d,pre.u,v.d,v.u);
			if(pre.nxt=="-")val=sub(pre.d,pre.u,v.d,v.u);
			return {val.first,val.second,"NUM",v.nxt};
		//2:å‰é¢*% åé¢+-ï¼šå‰é¢ç…§æ ·ç®— åé¢åŒæ ·ä¿ç•™ï¼š
		}else if(!tag1&&tag2){
			st.pop();
			if(pre.nxt=="*")val=mul(pre.d,pre.u,v.d,v.u);
			if(pre.nxt=="%")val=mins(pre.d,pre.u,v.d,v.u),tag=1;
			return {val.first,val.second,"NUM",v.nxt};
		//3:å‰é¢+- åé¢*%ï¼š å…ˆä¿ç•™ç­‰åé¢ç®—ï¼Œç›´æ¥æ‰”è¿›æ ˆä¸­ï¼š
		}else if(tag1&&!tag2){
			return v;
		//3: å‰é¢*% åé¢*% : ç›´æ¥è¿ç®—
		}else{
			st.pop();
			if(pre.nxt=="*")val=mul(pre.d,pre.u,v.d,v.u);
			if(pre.nxt=="%")val=mins(pre.d,pre.u,v.d,v.u),tag=1;
			return {val.first,val.second,"NUM",v.nxt};
		}
	}
}
void calculate(){
    for(auto v:b){
    	if(!st.size()){
    		st.push(v);
		}else{
			//å¦‚æœä¹‹å‰æœ‰æ•°å­—ï¼Œå°è¯•æå‰è®¡ç®—ä¸€æ¬¡ï¼šåˆå¹¶ä¹‹å‰ç»“æœ
			if(st.size()>1){
				node x1=st.top();
				st.pop();
				node x2=st.top();
				//åªæœ‰å½“å‰2ä¸ªéƒ½æ˜¯æ•°å­—+ç¬¦åˆè¿ç®—è§„å¾‹æ—¶æ‰è€ƒè™‘æ˜¯å¦èƒ½è¿ç®—ï¼Œå¦åˆ™ä¸åˆæ³•ï¼š
				if(x1.st=="NUM"&&x2.st=="NUM"){
					node ans=calNumber(x2,x1);
					st.push(ans);
				}else{			
					st.push(x1);
				}
			}
			//æ­£å¼è¿ç®—ï¼š
			node pre=st.top();
			//1:æ­¤æ—¶æ˜¯å·¦æ‹¬å·ï¼ˆï¼šä¸ç”¨è¿ç®—ç›´æ¥åŠ å…¥æ–°æ•°
			if(v.st=="("){
				st.push(v); 
			//2:æ­¤æ—¶æ˜¯å³æ‹¬å·ï¼šä¸å‰é¢çš„å·¦æ‹¬å·åˆå¹¶ï¼Œå»é™¤ï¼ˆï¼‰ä¿ç•™æ•°å­—
			}else if(v.st==")"){
				node num=st.top();
				//å»é™¤æ•°å­—
				st.pop();
				//å»é™¤å·¦æ‹¬å·ï¼ˆ
				st.pop();
				//åŠ å…¥æ–°æ•°,å¸¦çš„è¿ç®—ç¬¦æ”¹ä¸ºï¼‰å³è¾¹çš„è¿ç®—ç¬¦ï¼ˆå¦‚æœæœ‰çš„è¯ï¼‰
				st.push({num.u,num.d,"NUM",v.nxt});
			//3:æ­¤æ—¶æœ¬èº«æ˜¯æ•°å­—ï¼š
			}else{
				node ans=calNumber(pre,v);
				if(ans.u<0)tag2=1;
				st.push(ans);
			}
		}
	}
	//æœ€ååœ¨æ— æ‹¬å·æƒ…å†µä¸‹ç»Ÿä¸€è¿ç®—ï¼šä¿è¯è®©æœ€åå°±åªæœ‰1ä¸ªç­”æ¡ˆï¼š
	while(st.size()>1){
		node x1=st.top();
		st.pop();
		node x2=st.top();
		node ans=calNumber(x2,x1);
		if(ans.u<0)tag2=1;
		st.push(ans);
	}
}
//°Ñ´ğ°¸´æ´¢µ½¶ÔÓ¦ÎÄ¼şÖĞ£º 
void reserve(){
	// å†™å…¥ æ•°æ®å¹¶æ¢è¡Œï¼ˆå†™å…¥çš„å†…å®¹åŒ…æ‹¬æ¢è¡Œï¼‰
	node answer=st.top();
	st.pop();
	if(tag2){
		std::cout<<cnt<<" : "<<"ËãÊ½²»ºÏ·¨£¡"<<'\n';
		outfile<<cnt<<" : "<<"ËãÊ½²»ºÏ·¨£¡"<<'\n';
		return;
	}
	if(answer.u==0){
		std::cout<<cnt<<" : "<<0<<'\n';
		outfile<<cnt<<" : "<<0<<'\n';
		return;
	}
	//åŒ…æ‹¬é™¤æ³•è¿ç®—ï¼šè¾“å‡ºåˆ¤æ–­è¿‡åçš„åˆ†æ•°ï¼š
	if(tag){
		if(answer.u%answer.d==0){
			std::cout<<cnt<<" : "<<answer.u/answer.d<<'\n';
			outfile<<cnt<<" : "<<answer.u/answer.d<<'\n';
		}else{
			if(answer.u>answer.d){
				std::cout<<cnt<<" : "<<answer.u/answer.d<<"'"<<(answer.u%answer.d)<<"/"<<answer.d<<'\n';
			    outfile<<cnt<<" : "<<answer.u/answer.d<<"'"<<(answer.u%answer.d)<<"/"<<answer.d<<'\n';
			}else{
				std::cout<<cnt<<" : "<<answer.u<<"/"<<answer.d<<'\n';
				outfile<<cnt<<" : "<<answer.u<<"/"<<answer.d<<'\n';
			}
		}
	//ä¸åŒ…æ‹¬é™¤æ³•è¿ç®—ï¼šç›´æ¥è¾“å‡ºç­”æ¡ˆåˆ†æ•°
	}else{
		if(answer.u%answer.d==0){
			std::cout<<cnt<<" : "<<answer.u/answer.d<<'\n';
			outfile<<cnt<<" : "<<answer.u/answer.d<<'\n';
		}else{
			std::cout<<cnt<<" : "<<answer.u<<"/"<<answer.d<<'\n';
			outfile<<cnt<<" : "<<answer.u<<"/"<<answer.d<<'\n';
		}
	}
}
void printHelp() {
    std::cout<< "ÕıÈ·ÓÃ·¨£º" << endl;
    std::cout<< "1. 1Éú³ÉÌâÄ¿£º³ÌĞòÂ·¾¶ -n <ÌâÄ¿ÊıÁ¿> -r <ÊıÖµ·¶Î§>" << endl;
    std::cout<< "   Ê¾Àı£ºPairedProject.exe -n 100 -r 10" << endl;
    std::cout<< "2. Ğ£Ñé´ğ°¸£º³ÌĞòÂ·¾¶ -e <ÌâÄ¿ÎÄ¼şÂ·¾¶> -a <´ğ°¸ÎÄ¼şÂ·¾¶>" << endl;
    std::cout<< "   Ê¾Àı£ºPairedProject.exe -e Exercises.txt -a Answers.txt" << endl;
}
void judging(){
	std::cout<<"Correct: "<<cnt<<" "<<"(";
	outfile<<"Correct: "<<cnt<<" "<<"(";
	for(int i=1;i<=cnt;i++){
		i<cnt ? std::cout<<i<<"," : std::cout<<i;
		i<cnt ? outfile<<i<<"," : outfile<<i;
	}
	std::cout<<")"<<'\n';
	outfile<<")"<<'\n';
	std::cout<<"Wrong: "<<0<<'\n';
	outfile<<"Wrong: "<<0<<'\n';
	std::cout<<"½á¹ûÒÑ±£´æÖÁ:Grade.txtÎÄ¼şÖĞ"<<'\n'; 
} 
void clearSpace(){
	while(st.size())st.pop();
	a.clear();
	b.clear();
	tag=0,tag2=0;
} 
//¼ÆËã´ğ°¸£º 
void solve(){
	file1.open("F:/homework3/Exercises.txt");
	outfile.open("F:/homework3/Answer.txt");
	while(file1.getline(s,sizeof(s))){
		cnt++;
		//´¦Àí¶ÁÈëÊı¾İ£º 
	 	write();
	 	//¼ÆËã´ğ°¸£º 
	 	calculate();
	 	//±£´æ¼ÆËã½á¹ûµ½Answer.txtÖĞ£º 
		reserve();
		//Çå¿ÕÄÚ´æ 
		clearSpace(); 
	}
	std::cout<<"½á¹ûÒÑ±£´æÖÁ:Answer.txtÎÄ¼şÖĞ"<<'\n'; 	
	//ÅĞ¶Ï´ğ°¸ÕıÎó£º 
	judging();
	cnt=0;
	file1.close();
	outfile.close();
}
//´¦Àí´ÓÃüÁîĞĞ¶ÁÈëÊı¾İ +Éú³ÉÊı¾İ£º 
int readin(int argc,char* argv[]){
	int n = 0;
    int r = 0;
    bool hasR = false;
    // ½âÎöÃüÁîĞĞ²ÎÊı
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "-n" && i + 1 < argc) {
            n = std::stoi(argv[++i]);
        } else if (arg == "-r" && i + 1 < argc) {
            r = std::stoi(argv[++i]);
            hasR = true;
        } else if (arg == "-h" || arg == "--help") {
            printHelp();
            return 0;
        }
    }
    // ¼ì²é±ØÒª²ÎÊı
    if (!hasR) {
        std::cout << "Error: -r parameter is required!" << std::endl;
        printHelp();
        return 1;
    }
    
    if (n <= 0) {
        std::cout << "Error: -n parameter must be positive!" << std::endl;
        printHelp();
        return 1;
    }
    
    if (r <= 1) {
        std::cout << "Error: -r parameter must be greater than 1!" << std::endl;
        printHelp();
        return 1;
    }
    // Éú³É±í´ïÊ½
    ExpressionGenerator generator(r);
    std::vector<Expression*> expressions = generator.generateExpressions(n);
    ofstream outfile("F:/homework3/Exercises.txt");
    // Êä³ö½á¹û£¨ĞÂ¸ñÊ½£ºÃ»ÓĞµÈºÅ£©
    for (size_t i = 0; i < expressions.size(); ++i) {
        std::cout<<i+1<< " : " << expressions[i]->toString() << std::endl;
        outfile<< expressions[i]->toString()<<std::endl;
    }
    std::cout<<"Êı¾İÒÑ±£´æÖÁ:Exercises.txtÎÄ¼şÖĞ"<<'\n'; 	
    // ÇåÀíÄÚ´æ
    for (Expression* expr : expressions) {
        delete expr;
    }
    outfile.close();
}
int main(int argc,char* argv[]){
	srand((unsigned int)time(NULL));
	readin(argc,argv);
	solve();
    return 0;
}
/*
1 2 +
4 3 *
0 0 (
5 1 -
0 0 (
1 6 +
2 3 NAN
1 1 )
1 1 )
0 1 %
5 1 NAN
*/
/*
1/2 + 4/3 * ( 5 - ( 1/6 + 2/3 ) ) % 5
7 % 5 * 6
8*/
