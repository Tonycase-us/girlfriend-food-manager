#include<iostream>
#include<cstring>
#include<fstream>
#include<conio.h>
#include<Windows.h>
using namespace std;
string ID;

class Food{
	protected:
		string Number;
		char Name[40];
		char Category[20];
		char Location[50];
		float Price;
		float Rating;
		char Note[100];
		Food* next;
	public:
		Food(string ID,char Name[],char Category[],char Location[],float Price,float Rating,char Note[]){
			this->next=NULL;
			strcpy(this->Name,Name);
			strcpy(this->Category,Category);
			strcpy(this->Location,Location);
			strcpy(this->Note,Note);
			this->Price=Price;
			this->Rating=Rating;
			this->Number=ID;
		}
		friend class Boyfriend;
};

class Boyfriend{
	private:
		Food *food;
	public:
		Boyfriend(){
			food=NULL;
			Load();
		}
		~Boyfriend(){
			Food *s;
			s=food;
			while(s){
				s=s->next;
				delete food;
				food=s;
			}
			food=NULL;
		}
		void Find(char Name[40]);
		void FindByCategory(char Category[20]);
		void Add();
		void Delete();
		void Save();
		void Load();
		void Look();
		void TJ();
		void Modify(string ID);
		void Destory();
		void Query();
		void Output(Food *s){
			cout<<"\t\t编号："<<s->Number<<endl;
			cout<<"\t\t美食名称："<<s->Name<<endl;
			cout<<"\t\t类别："<<s->Category<<endl;
			cout<<"\t\t地点："<<s->Location<<endl;
			cout<<"\t\t人均价格："<<s->Price<<" 元"<<endl;
			cout<<"\t\t评分："<<s->Rating<<" / 10"<<endl;
			cout<<"\t\t备注："<<s->Note<<endl;
			cout<<endl;
		}
};

void Boyfriend::Find(char Name[40]){
	Food *s;
	s=food;
	int count=0;
	while(s){
		if(strcmp(s->Name,Name)==0){
			count++;
			Output(s);
		}
		s=s->next;
	}
	if(count){
		cout<<"\t共找到 "<<count<<" 个名为 "<<Name<<" 的美食"<<endl;
	}else{
		cout<<"没有找到该美食！快去添加吧~"<<endl;
	}
}

void Boyfriend::FindByCategory(char Category[20]){
	Food *s;
	s=food;
	int count=0;
	while(s){
		if(strcmp(s->Category,Category)==0){
			count++;
			Output(s);
		}
		s=s->next;
	}
	if(count){
		cout<<"\t此类美食共 "<<count<<" 个~"<<endl;
	}else{
		cout<<"还没有记录此类美食哦！"<<endl;
	}
}

void Boyfriend::Add(){
	system("cls");
	Food *s,*s2;
	string Number;
	float Price,Rating;
	char Name[40],Category[20],Location[50],Note[100];
	char c;
	cout<<"======= 新增美食 ======="<<endl;
	cout<<"请输入美食编号：\t";
	cin>>Number;
	cout<<endl;
	Food *s1;
	s1=food;
	while(s1){
		if(s1->Number==Number){break;}
		else{s1=s1->next;}
	}
	if(s1){
		cout<<"该编号已存在！是否修改信息？(Y/N)"<<endl;
		cin>>c;
		if(toupper(c)=='Y'){
			Modify(Number);
			return;
		}else{
			return;
		}
	}
	cout<<"请输入美食名称：\t";cin>>Name;cout<<endl;
	cout<<"请输入类别（火锅/烧烤/日料/甜品/小吃/西餐/粤菜/川菜等）：\t";cin>>Category;cout<<endl;
	cout<<"请输入地点：\t";cin>>Location;cout<<endl;
	cout<<"请输入人均价格：\t";cin>>Price;cout<<endl;
	cout<<"请输入评分（0-10）：\t";cin>>Rating;cout<<endl;
	cout<<"请输入备注（一句话说说感受）：\t";cin>>Note;cout<<endl;
	s=new Food(Number,Name,Category,Location,Price,Rating,Note);
	s->next=NULL;
	if(food){
		s2=food;
		while(s2->next){
			s2=s2->next;
		}
		s2->next=s;
	}else{
		food=s;
	}
	system("cls");
	cout<<"添加成功！(^_^)"<<endl;
	cout<<"是否继续添加？(Y/N)"<<endl;
	cin>>c;
	if(toupper(c)=='Y'){
		Add();return;
	}else{return;}
}

void Boyfriend::Delete(){
	system("cls");
	string Number;
	char c;
	cout<<"======= 删除美食 ======="<<endl;
	cout<<"请输入要删除的美食编号：\t";
	cin>>Number;
	cout<<endl;
	Food *s,*s2;
	s=food;
	s2=NULL;
	while(s){
		if(s->Number==Number){
			break;
		}else{s2=s;s=s->next;}
	}
	if(s){
		cout<<"要删除的美食信息如下:"<<endl;
		Output(s);
		cout<<"是否确认删除？(Y/N)"<<endl;
		cin>>c;
		if(toupper(c)!='Y'){
			return;
		}
		if(s==food){
			food=s->next;
			delete s;
		}else{
			s2->next=s->next;
			delete s;
		}
		cout<<"删除成功！"<<endl;
		cout<<"是否继续删除？(Y/N)"<<endl;
		cin>>c;
		if(toupper(c)=='Y'){
			Delete();return;
		}else{return;}
	}else{
		cout<<"没有找到该美食信息！"<<endl;
		_getch();
	}
}

void Boyfriend::Save(){
	char c;
	cout<<"保存数据是否继续？(Y/N)"<<endl;
	cin>>c;
	if(toupper(c)!='Y')return;
	ofstream fFood("food.txt",ios::out);
	Food *s;
	s=food;
	while(s){
		fFood<<s->Number<<" "<<s->Name<<" "<<s->Category<<" "<<s->Location<<" "<<s->Price<<" "<<s->Rating<<" "<<s->Note<<endl;
		s=s->next;
	}
	fFood.close();
	cout<<"保存成功！你的美食地图已更新~"<<endl;
	_getch();
}

void Boyfriend::Load(){
	ifstream fFood;
	Food *s=food;
	string Number;
	float Price,Rating;
	char Name[40],Category[20],Location[50],Note[100];
	fFood.open("food.txt",ios::in);
	if(!fFood.is_open())return;
	while(fFood>>Number>>Name>>Category>>Location>>Price>>Rating>>Note){
		s=new Food(Number,Name,Category,Location,Price,Rating,Note);
		s->next=NULL;
		if(food){
			Food *s2=food;
			while(s2->next){
				s2=s2->next;
			}
			s2->next=s;
		}else{
			food=s;
		}
	}
	fFood.close();
}

void Boyfriend::TJ(){
	Food *s1;
	int count=0;
	int cat_hotpot=0,cat_bbq=0,cat_japanese=0,cat_dessert=0,cat_snack=0,cat_other=0;
	int rate_high=0,rate_mid=0,rate_low=0;
	s1=food;
	while(s1){
		count++;
		if(strcmp(s1->Category,"火锅")==0)cat_hotpot++;
		else if(strcmp(s1->Category,"烧烤")==0)cat_bbq++;
		else if(strcmp(s1->Category,"日料")==0)cat_japanese++;
		else if(strcmp(s1->Category,"甜品")==0)cat_dessert++;
		else if(strcmp(s1->Category,"小吃")==0)cat_snack++;
		else cat_other++;
		if(s1->Rating>=8)rate_high++;
		else if(s1->Rating>=6)rate_mid++;
		else rate_low++;
		s1=s1->next;
	}
	cout<<"======= 美食统计 ======="<<endl;
	cout<<"共收录 "<<count<<" 种美食"<<endl;
	cout<<endl<<"-- 按类别 --"<<endl;
	cout<<"火锅："<<cat_hotpot<<" | 烧烤："<<cat_bbq<<" | 日料："<<cat_japanese<<endl;
	cout<<"甜品："<<cat_dessert<<" | 小吃："<<cat_snack<<" | 其他："<<cat_other<<endl;
	cout<<endl<<"-- 按评分 --"<<endl;
	cout<<"高分(8-10)："<<rate_high<<" | 中等(6-7)："<<rate_mid<<" | 低分(<6)："<<rate_low<<endl;
	_getch();
}

void Boyfriend::Look(){
	Food *s1;
	int count=0;
	char c;
	s1=food;
	while(s1){
		count++;
		Output(s1);
		s1=s1->next;
	}
	if(count){
		cout<<"共 "<<count<<" 个美食~ 是否查找详情？(Y/N)"<<endl;
		cin>>c;
		if(toupper(c)=='Y'){
			Query();
			return;
		}else{return;}
	}else{
		cout<<"还没有记录任何美食！是否现在添加？(Y/N)"<<endl;
		cin>>c;
		if(toupper(c)=='Y'){
			Add();
			return;
		}else{return;}
	}
}

void Boyfriend::Query(){
	char c;
	string sID;
	char Name[40],Category[20];
	do{
		cout<<"1.按名称查找\n2.按类别查找\n3.退出查找\n";
		cin>>c;
		switch(c){
			case '1':
			cout<<"请输入美食名称：\t";
			cin>>Name;
			Find(Name);
			break;
			case '2':
			cout<<"请输入类别：\t";
			cin>>Category;
			FindByCategory(Category);
			break;
			case '3':
			break;
			default:
			cout<<"输入错误！请重新输入!!"<<endl;
		}
	}while(c!='1'&&c!='2'&&c!='3');
	cout<<"是否继续查找？(Y/N)"<<endl;
	cin>>c;
	if(toupper(c)=='Y'){
		Query();
		return;
	}else{return;}
}

void Boyfriend::Destory(){
	system("cls");
	cout<<"\t\t\t清空美食地图"<<endl;
	cout<<"这会删除所有记录！是否确认？(Y/N)"<<endl;
	char c;
	cin>>c;
	if(toupper(c)=='Y'){
		cout<<"再确认一次，真的不要了吗？(Y/N)"<<endl;
		cin>>c;
		if(toupper(c)=='Y'){
			Food *s;
			s=food;
			while(s){
				s=s->next;
				delete food;
				food=s;
			}
			food=NULL;
			cout<<"已清空所有记录。"<<endl;
		}else{return;}
	}else{return;}
}

void Boyfriend::Modify(string ID){
	system("cls");
	cout<<"输入要修改的美食编号:"<<endl;
	Food *s1;
	s1=food;
	while(s1){
		if(s1->Number==ID){break;}
		else{s1=s1->next;}
	}
	if(s1){
		cout<<"原信息如下:"<<endl;
		Output(s1);
		char c;
		do{
			cout<<"1.修改名称\n2.修改类别\n3.修改地点\n4.修改人均价格\n5.修改评分\n6.修改备注\n7.退出修改"<<endl;
			cin>>c;
			switch(c){
				case '1':
				cout<<"请输入新的名称：\t";
				cin>>s1->Name;
				break;
				case '2':
				cout<<"请输入新的类别：\t";
				cin>>s1->Category;
				break;
				case '3':
				cout<<"请输入新的地点：\t";
				cin>>s1->Location;
				break;
				case '4':
				cout<<"请输入新的人均价格：\t";
				cin>>s1->Price;
				break;
				case '5':
				cout<<"请输入新的评分：\t";
				cin>>s1->Rating;
				break;
				case '6':
				cout<<"请输入新的备注：\t";
				cin>>s1->Note;
				break;
				case '7':
				break;
				default:
				cout<<"输入错误！请重新输入!!"<<endl;
			}
		}while(c!='7');
	}else{
		cout<<"没有找到该美食信息！"<<endl;
		_getch();
	}
}

int main(){
	SetConsoleOutputCP(65001);
	SetConsoleCP(65001);
	system("color 0D");
	char* password;
	int length=8;
	char* p=nullptr;
	password=new char[length+1];
	cout<<"Welcome to 女朋友美食管理系统!"<<endl;
	cout<<"Please input password:";
	//cout<<endl;
	p=password;
	int count=0;
	while(count<length && (*p=_getch())!=13){
		_putch('*');
		p++;
		count++;
	}
	password[count]='\0';
	if(strcmp(password,"520")==0){
		cout<<endl<<"Love Login success!!!! 我爱你~"<<endl;
	}else if(strcmp(password,"1314")==0){
		cout<<endl<<"一生一世用户登录成功！"<<endl;
	}else{
		cout<<endl<<"密码错误！你不是我女朋友！"<<endl;
		Sleep(500);
		delete[] password;
		return 0;
	}
	delete[] password;
	_getch();
	Boyfriend m;
	char c;
	do{
		system("color 0D");
		system("cls");
		cout << "                 (Heart) 女朋友专属美食管理系统 (Heart)" << endl;
		cout << "    ==========================================================" << endl;
		cout << "    ||      1. 新增美食    |  2. 删除美食    |  3. 修改信息  ||" << endl;
		cout << "    ==========================================================" << endl;
		cout << "    ||      4. 查询美食    |  5. 保存数据    |  6. 美食地图  ||" << endl;
		cout << "    ==========================================================" << endl;
		cout << "    ||      7. 清空记录    |  8. 美食统计    |  0. 退出      ||" << endl;
		cout << "    ==========================================================" << endl;
		cout << "                                    -- 爱你的男朋友" << endl;
		cout << "    请选择(0-8):";
		cin>>c;
		switch(c){
			case '1': m.Add(); break;
			case '2': m.Delete(); break;
			case '3':
				system("cls");
				cout<<"请输入要修改的美食编号：";
				cin>>ID;
				m.Modify(ID);
				break;
			case '4': m.Query(); break;
			case '5': m.Save(); break;
			case '6': m.Look(); break;
			case '7': m.Destory(); break;
			case '8': m.TJ(); break;
			//case 'l':cout<<"你好，女朋友"<<endl;break;
			default: break;
		}
	}while(c!='0');
	char s;
	cout<<"\n是否保存今天的更新？(Y/N):"<<endl;
	cin>>s;
	if(toupper(s)=='Y'){
		m.Save();
	}
	cout<<"再见！记得带女朋友去吃好吃的~"<<endl;
	return 0;
}
