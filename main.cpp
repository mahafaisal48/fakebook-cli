#include<iostream>
#include<fstream>
#include"user.h"
#include"post.h"
#include"fakeDataGenerator.h"
#include "Windows.h"
using namespace std;

void SetColor(int bg, int fg) {
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(h, bg * 16 + fg);
}
void ResetColor() {
	SetColor(0, 7);
}
bool isValidEmail(const string& email)
{
	int atPos = -1;
	int dotPos = -1;

	for (int i = 0; i < email.size(); i++)
	{
		if (email[i] == '@')
		{
			atPos = i;
			break;
		}
	}

	if (atPos != -1)
	{
		for (int i = atPos + 1; i < email.size(); i++)
		{
			if (email[i] == '.')
			{
				dotPos = i;
				break;
			}
		}
	}

	if (atPos == -1 || dotPos == -1)
		return false;
	if (atPos == 0 || dotPos == email.size() - 1)
		return false;
	if (dotPos < atPos)
		return false;

	return true;
}

vector<string> split(const string& text, char split_char)
{
	vector<string> parts;
	string temp;
	for (char c : text)
	{
		if (c == split_char)
		{
			parts.push_back(temp);
			temp.clear();
		}
		else
		{
			temp += c;
		}
	}
	parts.push_back(temp);
	return parts;
}

void loadUsers(DoublyList<User*>& allUsers, size_t& userCounter)
{
	ifstream reader("all_users.txt");
	if (!reader)
	{
		cout << "no all_users.txt found, starting empty\n";
		return;
	}

	string temp;
	while (getline(reader, temp))
	{
		if (temp.empty())
			continue;

		vector<string> parts = split(temp, '#');
		if (parts.size() < 13)
			continue;

		size_t id = stoi(parts[0]);
		string name = parts[1];
		string email = parts[2];
		string pass = parts[3];
		char gender = parts[4][0];
		int age = stoi(parts[5]);
		bool isPublic = false;
		if (parts[6] == "public")
			isPublic = true;
		else
			isPublic = false;
		string city = parts[7];
		string society = parts[8];
		string country = parts[9];
		int year = stoi(parts[10]);
		int month = stoi(parts[11]);
		int day = stoi(parts[12]);

		address addr(city, society, country);
		date dob(year, month, day);

		User* u = new User(id, email, pass, gender, age, isPublic, addr, dob, name);
		allUsers.push_back(u);

		if (id > userCounter)
			userCounter = id;
	}

	reader.close();
}

void signUp(DoublyList<User*>& users, size_t user_no)
{
	string firstname, lastname, name, email, password, city, soc, country;
	int age = 0, yr = 0, d = 0, mon = 0;
	char gender = 'U';

	cout << "Enter your First Name:\n";
	cin >> firstname;
	cout << "Enter your last name:\n";
	cin >> lastname;
	if (lastname.size() != 0)
		name = firstname + " " + lastname;
	int choice = 0;
	cout << "Enter your age:\n";
	cin >> age;

	while (choice != 1 && choice != 2)
	{
		cout << "1. Female\n2. Male\nEnter your choice:\n";
		cin >> choice;
	}
	if (choice == 1)
		gender = 'F';
	else
		gender = 'M';
	cout << "Enter society: ";
	cin.ignore();
	getline(cin, soc);
	cout << "Enter city: ";
	getline(cin, city);
	cout << "Enter country: ";
	getline(cin, country);
	address Address(city, soc, country);
	date dob;
	do
	{
		cout << "Enter your birthdate in format date/month/year:\n";
		cin >> d >> mon >> yr;
		date temp(yr, mon, d);
		dob = temp;
	} while (dob.get_day() == 0 && dob.get_mon() == 0 && dob.get_yr() == 0);

	do
	{
		cout << "Enter your email:\n";
		cin >> email;

		if (!isValidEmail(email))
			cout << "Invalid email!\n";

	} while (!isValidEmail(email));

	ifstream reader("all_users.txt");
	bool emailExists = false;
	for (auto it = users.begin(); it != users.end(); it++)
	{
		User* u = *it;
		if (u && u->getEmail() == email)
		{
			emailExists = true;
			break;
		}
	}

	if (!emailExists)
	{
		ifstream reader("all_users.txt");
		if (reader)
		{
			string temp;
			while (getline(reader, temp))
			{
				vector<string> parts = split(temp, '#');
				if (parts.size() >= 3 && email == parts[2])
				{
					emailExists = true;
					break;
				}
			}
			reader.close();
		}
	}

	if (emailExists)
	{
		cout << "Account exists on this email\n";
		return;
	}
	cout << "Enter your password:\n";
	cin >> password;

	bool isPublic = false;
	char y = 'a';
	while (y != 'y' && y != 'Y' && y != 'n' && y != 'N')
	{
		cout << "Do you want your account to be public? Enter y for yes and n for no:\n";
		cin >> y;
	}
	if (y == 'y' || y == 'Y')
		isPublic = true;
	else
		isPublic = false;
	user_no++;
	User* t_obj = new User(user_no, email, password, gender, age, isPublic, Address, dob, name);
	users.push_back(t_obj);
	ofstream writer("all_users.txt", ios::app);
	writer << user_no << "#" << name << "#" << email << "#" << password << "#" << gender << "#" << age << "#" << (isPublic ? "public" : "private") << "#" << Address.get_city() << "#" << Address.get_society() << "#" << Address.get_country() << "#" << dob.get_yr() << "#" << dob.get_mon() << "#" << dob.get_day() << "\n";
	writer.close();
}

string login(DoublyList<User*>& users)
{
	string email, psw;
	cout << "Enter your email:\n";
	cin >> email;

	ifstream reader("all_users.txt");
	if (!reader)
	{
		cout << "No all_users.txt found\n";
		return "";
	}

	string temp;
	while (getline(reader, temp))
	{
		vector<string> parts = split(temp, '#');
		if (parts.size() < 13)
			continue;

		if (email == parts[2])
		{
			while (psw != parts[3])
			{
				cout << "Enter your password:\n";
				cin >> psw;

				if (psw == parts[3])
				{
					cout << "Login successful!\n";
					reader.close();
					return email;
				}
				else
				{
					cout << "Password incorrect\nRe-enter:\n";
				}
			}
		}
	}
	cout << "Email not found\n";
	reader.close();
	return "";
}

User* findUserById(DoublyList<User*>& users, size_t id)
{
	for (auto i = users.begin(); i != users.end(); i++)
	{
		User* temp = *i;
		if (temp && temp->getUserId() == id)
			return temp;
	}
	return nullptr;
}

void loadFriendships(DoublyList<User*>& users)
{
	ifstream reader("friends.txt");
	if (!reader)
	{
		cout << "No friends.txt found\n";
		return;
	}

	string line;
	while (getline(reader, line))
	{
		if (line.empty())
			continue;

		vector<string> parts = split(line, ':');
		if (parts.size() < 2)
			continue;

		size_t userId = stoi(parts[0]);
		User* user = findUserById(users, userId);
		if (!user)
			continue;

		string friendIdsStr = parts[1];
		if (friendIdsStr.empty())
			continue;

		vector<string> friendIds = split(friendIdsStr, ',');
		for (int i = 0; i < friendIds.size(); i++)
		{
			if (friendIds[i].empty())
				continue;
			size_t friendId = stoi(friendIds[i]);
			User* friendUser = findUserById(users, friendId);
			if (friendUser)
				user->getFriendsList().push_back(friendUser);
		}
	}
	reader.close();
}

void loadPosts(DoublyList<User*>& users, size_t& post_no)
{
	ifstream reader("posts.txt");
	if (!reader)
	{
		cout << "No posts.txt found\n";
		return;
	}

	string temp_r;
	while (getline(reader, temp_r))
	{
		if (temp_r.empty())
			continue;

		vector<string> parts = split(temp_r, '#');
		if (parts.size() < 5)
			continue;

		size_t postId = stoi(parts[0]);
		size_t userId = stoi(parts[1]);
		string content = parts[2];
		string timestamp = parts[3];
		bool isVisible = false;
		if (parts[4] == "true" || parts[4] == "1")
			isVisible = true;

		User* user = findUserById(users, userId);
		if (user)
		{
			Post* post = new Post(postId, userId, content, timestamp, isVisible);
			user->getPosts().push_back(post);
		}

		if (postId > post_no)
			post_no = postId;
	}
	reader.close();
}

void loadFriendRequests(DoublyList<User*>& users)
{
	ifstream reader("requests.txt");
	if (!reader)
	{
		cout << "No requests.txt found\n";
		return;
	}

	string t_read;
	while (getline(reader, t_read))
	{
		if (t_read.empty())
			continue;

		vector<string> parts = split(t_read, '#');
		if (parts.size() < 4)
			continue;

		size_t fromId = stoi(parts[0]);
		size_t toId = stoi(parts[1]);
		string status = parts[3];

		if (status != "pending")
			continue;

		User* from_user = findUserById(users, fromId);
		User* to_user = findUserById(users, toId);

		if (from_user && to_user)
			to_user->getRequestsList().push_back(from_user);
	}
	reader.close();
}

void saveAllUsers(DoublyList<User*>& users)
{
	ofstream writer("all_users.txt");
	for (auto i = users.begin(); i != users.end(); i++)
	{
		User* temp = *i;
		writer << temp->getUserId() << "#" << temp->get_name() << "#" << temp->getEmail() << "#" << temp->getPassword() << "#" << temp->getGender() << "#" << temp->getAge() << "#" << (temp->getIsPublic() ? "public" : "private") << "#" << temp->getAddress().get_city() << "#" << temp->getAddress().get_society() << "#" << temp->getAddress().get_country() << "#" << temp->getBirthDate().get_yr() << "#" << temp->getBirthDate().get_mon() << "#" << temp->getBirthDate().get_day() << "\n";
	}
	writer.close();
}

void saveFriends(DoublyList<User*>& users)
{
	ofstream writer("friends.txt");
	for (auto i = users.begin(); i != users.end(); i++)
	{
		User* temp = *i;
		writer << temp->getUserId() << ":";

		bool first = true;
		for (auto j = temp->getFriendsList().begin(); j != temp->getFriendsList().end(); j++)
		{
			if (!first)
				writer << ",";
			first = false;
			writer << (*j)->getUserId();
		}
		writer << "\n";
	}
	writer.close();
}

void saveFriendRequests(DoublyList<User*>& users)
{
	ofstream writer("requests.txt");
	for (auto it = users.begin(); it != users.end(); it++)
	{
		User* toUser = *it;
		for (auto r = toUser->getRequestsList().begin(); r != toUser->getRequestsList().end(); r++)
		{
			User* fromUser = *r;
			writer << fromUser->getUserId() << "#" << toUser->getUserId() << "#AutoGen#pending\n";
		}
	}
	writer.close();
}

void savePosts(DoublyList<User*>& allUsers)
{
	ofstream writer("posts.txt");
	for (auto i = allUsers.begin(); i != allUsers.end(); i++)
	{
		User* temp = *i;
		for (auto j = temp->getPosts().begin(); j != temp->getPosts().end(); j++)
		{
			Post* post = *j;
			writer << post->getPostId() << "#" << post->getUserId() << "#" << post->getContent() << "#" << post->getTimestamp() << "#" << (post->getIsVisible() ? "true" : "false") << "\n";
		}
	}
	writer.close();
}

int main()
{
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);

	system("color 9F");
	DummyDataGenerator d;
	DoublyList<User*> users;
	int choice = -1;
	static size_t post_no = 0;
	static size_t user_no = 0;
	loadUsers(users, user_no);
	loadFriendships(users);
	loadPosts(users, post_no);
	loadFriendRequests(users);
	User* obj = nullptr;
	int main_choice = -1;

	while (true)
	{
		while (main_choice != 0 && main_choice != 1 && main_choice != 2 && main_choice != 3)
		{
			cout << "0. Dummy Data Generator\n1. Sign Up\n2. Log In\n3. Exit\n";
			cin >> main_choice;
		}
		if (main_choice == 0)
		{
			d.generate(users, user_no, post_no);
			loadUsers(users, user_no);
			loadFriendships(users);
			loadPosts(users, post_no);
			loadFriendRequests(users);
			cout << "Dummy data generated!\n";
			main_choice = -1;
		}

		else if (main_choice == 1)
		{
			signUp(users, user_no);
			main_choice = -1;
		}

		else if (main_choice == 2)
		{
			string email = login(users);
			if (!email.empty())
			{
				for (auto i = users.begin(); i != users.end(); i++)
				{
					User* temp = *i;
					if (temp && temp->getEmail() == email)
					{
						obj = temp;
						break;
					}
				}
			}

			if (obj != nullptr)
			{
				cout << "Welcome, " << obj->get_name() << "!\n";
				while (true)
				{
					cout << "Enter choice:\n1. Add Post\n2. Remove Post\n3. Accept Friend Request\n4. Decline Friend Request\n5. Send Friend Request\n6. Remove Friend\n7. Review Your Profile\n8. View Others Profile\n9. Home Feed\n10. Edit Profile\n11. Log Out\nEnter your choice:\n";
					cin >> choice;

					if (choice == 1)
					{
						string content;
						cin.ignore();
						cout << "Enter new post:\n";
						getline(cin, content);
						post_no++;
						bool isVisible = false;
						for (auto i = users.begin(); i != users.end(); i++)
						{
							User* temp2 = *i;
							if (temp2 && temp2->getUserId() == obj->getUserId())
							{
								if (temp2->getIsPublic())
									isVisible = true;
								break;
							}
						}
						bool isNotVisible = false;
						if (isVisible)
						{
							char y = 'a';
							while (y != 'y' && y != 'Y' && y != 'n' && y != 'N')
							{
								cout << "Do you want to post it privately? Enter y for yes and n for no:\n";
								cin >> y;
							}
							if (y == 'y' || y == 'Y')
							{
								isNotVisible = true;
							}
						}
						obj->addPost(post_no, content, !isNotVisible);
						savePosts(users);
					}

					else if (choice == 2)
					{
						DoublyList<Post*>posts;
						posts = obj->getPosts();
						if (posts.empty())
						{
							cout << "No Posts\n";
						}
						else
						{
							int count = 1;
							for (auto i = posts.begin(); i != posts.end(); i++)
							{
								Post* temp = *i;
								if (temp)
									cout << "Post " << count << ":\n" << *temp << "\n";
								count++;
							}
							int post_number = 0;
							cout << "Enter post number you want to delete\n";
							cin >> post_number;
							int itr = 1;
							for (auto i = posts.begin(); i != posts.end(); i++)
							{
								if (itr == post_number)
								{
									Post* temp = *i;
									if (temp)
										obj->deletePost(temp->getPostId());
									savePosts(users);
									break;
								}
								itr++;
							}
						}
					}

					else if (choice == 3)
					{
						DoublyList<User*> reqs;
						reqs = obj->getRequestsList();
						if (reqs.empty())
							cout << "No pending requests\n";
						else
						{
							int count = 1;
							for (auto i = reqs.begin(); i != reqs.end(); i++)
							{
								User* temp = *i;
								if (temp)
								{
									string t = toLowerCase(temp->get_name());
									cout << count << ": " << capitalizeFirstLetters(t) << "\nGender: ";
									if (temp->getGender() == 'F')
										cout << "Female\n";
									else if (temp->getGender() == 'M')
										cout << "Male\n";
									cout << "BirthDate: " << temp->getBirthDate() << "\n";
								}
								count++;
							}
							int num = 0;
							cout << "Enter user number whose request you want to accept:\n";
							cin >> num;
							int itr = 1;
							for (auto i = obj->getRequestsList().begin(); i != obj->getRequestsList().end(); i++)
							{
								if (num == itr)
								{
									User* temp = *i;
									if (temp)
									{
										obj->acceptFriend(temp->getUserId());
										temp->getFriendsList().push_back(obj);
										saveFriends(users);
										saveFriendRequests(users);
										break;
									}
								}
								itr++;
							}
						}
					}

					else if (choice == 4)
					{
						DoublyList<User*> reqs;
						reqs = obj->getRequestsList();
						if (reqs.empty())
							cout << "No pending requests\n";
						else
						{
							int count = 1;
							for (auto i = reqs.begin(); i != reqs.end(); i++)
							{
								User* temp = *i;
								if (temp)
								{
									string t = toLowerCase(temp->get_name());
									cout << count << ": " << capitalizeFirstLetters(t) << "\nGender: ";
									if (temp->getGender() == 'F')
										cout << "Female\n";
									else if (temp->getGender() == 'M')
										cout << "Male\n";
									cout << "Birthdate: " << temp->getBirthDate() << "\n";
								}
							}
							int num = 0;
							cout << "Enter user number whose request you want to decline:\n";
							cin >> num;
							int itr = 1;
							for (auto i = obj->getRequestsList().begin(); i != obj->getRequestsList().end(); i++)
							{
								if (num == itr)
								{
									User* temp = *i;
									if (temp)
										obj->removeFriendRequest(temp->getUserId());
									saveFriendRequests(users);
									break;
								}
							}
						}
					}
					else if (choice == 5)
					{
						string name;
						cin.ignore();
						cout << "Enter name of the person to whom you want to send a friend request:\n";
						getline(cin, name);

						string ql = toLowerCase(name);
						vector<User*> matches;

						for (auto it = users.begin(); it != users.end(); ++it)
						{
							User* u = *it;
							if (!u)
								continue;
							if (u->getUserId() == obj->getUserId())
								continue;
							string temp = toLowerCase(u->get_name());
							for (int i = 0; i < temp.size(); i++)
							{
								if (temp[i] == ql[0])
								{
									int count = i;
									int count2 = 0;
									for (int j = 0; j < ql.size(); j++)
									{
										if (count < temp.size())
										{
											if (temp[count] != ql[j])
												break;
											count2++;
										}
										count++;
									}
									if (count2 == ql.size())
									{
										matches.push_back(u);
										break;
									}
								}
							}
						}

						if (matches.empty())
						{
							cout << "No user found with that name.\n";
						}

						else if (matches.size() >= 1)
						{
							for (int i = 0; i < matches.size(); ++i)
							{
								string t = toLowerCase(matches[i]->get_name());

								cout << (i + 1) << ": " << capitalizeFirstLetters(t) << "\nGender: ";
								if (matches[i]->getGender() == 'F')
									cout << "Female\n";
								else if (matches[i]->getGender() == 'M')
									cout << "Male\n";
								cout << "BirthDate: " << matches[i]->getBirthDate() << "\n";
							}

							int num = 0;
							while (num<1 || num>matches.size())
							{
								cout << "Enter number of the person to send request to: ";
								cin >> num;
							}

							User* to_req = matches[num - 1];
							bool isFriend = false, requested = false, requested_us = false;
							for (auto i = obj->getFriendsList().begin(); i != obj->getFriendsList().end(); i++)
							{
								User* t = *i;
								if (to_req->getUserId() == t->getUserId())
								{
									isFriend = true;
									break;
								}
							}

							for (auto i = to_req->getRequestsList().begin(); i != to_req->getRequestsList().end(); i++)
							{
								User* t = *i;
								if (obj->getUserId() == t->getUserId())
								{
									requested = true;
									break;
								}
							}

							for (auto i = obj->getRequestsList().begin(); i != obj->getRequestsList().end(); i++)
							{
								User* t = *i;
								if (to_req->getUserId() == t->getUserId())
								{
									requested_us = true;
									break;
								}
							}

							if (isFriend)
								cout << "You are already friends with this user!\n";
							else if (requested)
								cout << "You've already sent a request to this user!\n";
							else if (requested_us)
								cout << "This user has already sent you a request!\n";
							else
							{
								to_req->getRequestsList().push_back(obj);
								cout << "Request sent!\n";
								saveFriendRequests(users);
							}
						}
					}

					else if (choice == 6)
					{
						int count = 1;
						for (auto i = obj->getFriendsList().begin(); i != obj->getFriendsList().end(); i++)
						{
							User* temp = *i;
							if (temp)
							{
								string t = toLowerCase(temp->get_name());
								cout << count << ": " << capitalizeFirstLetters(t) << "\nGender: ";
								if (temp->getGender() == 'F')
									cout << "Female\n";
								else if (temp->getGender() == 'M')
									cout << "Male\n";
								cout << "Birthdate: " << temp->getBirthDate() << "\n";
							}
							count++;
						}
						if (obj->getFriendsList().size() == 0)
						{
							cout << "You have no friends to remove\n";
						}
						else
						{
							int num = 0;
							cout << "Enter user number who you want to remove as your friend:\n";
							cin >> num;
							int itr = 1;
							for (auto i = obj->getFriendsList().begin(); i != obj->getFriendsList().end(); i++)
							{
								if (itr == num)
								{
									User* temp = *i;
									obj->removeFriend(temp->getUserId());
									temp->removeFriend(obj->getUserId());
									saveFriends(users);
									break;
								}
								itr++;
							}
						}
					}

					else if (choice == 7)
					{
						obj->review_our_profile();
					}

					else if (choice == 8)
					{
						string name;
						cin.ignore();
						cout << "Enter name of the person to whom you want to send a friend request:\n";
						getline(cin, name);

						string ql = toLowerCase(name);
						vector<User*> matches;

						for (auto it = users.begin(); it != users.end(); ++it)
						{
							User* u = *it;
							if (!u)
								continue;
							if (u->getUserId() == obj->getUserId())
								continue;
							string temp = toLowerCase(u->get_name());
							for (int i = 0; i < temp.size(); i++)
							{
								if (temp[i] == ql[0])
								{
									int count = i;
									int count2 = 0;
									for (int j = 0; j < ql.size(); j++)
									{
										if (count < temp.size())
										{
											if (temp[count] != ql[j])
												break;
											count2++;
										}
										count++;
									}
									if (count2 == ql.size())
									{
										matches.push_back(u);
										break;
									}
								}
							}
						}

						if (matches.empty())
						{
							cout << "No user found with that name.\n";
						}

						else
						{
							for (int i = 0; i < matches.size(); i++)
							{
								string t = toLowerCase(matches[i]->get_name());
								cout << i + 1 << ": " << capitalizeFirstLetters(t) << "\nGender: ";
								if (matches[i]->getGender() == 'F')
									cout << "Female\n";
								else if (matches[i]->getGender() == 'M')
									cout << "Male\n";
								cout << "BirthDate: " << matches[i]->getBirthDate() << "\n";
							}
							int num = 0;
							while (num<1 || num>matches.size())
							{
								cout << "Enter number of the user whose profile you want to view:\n";
								cin >> num;
							}
							User* to_view = matches[num - 1];
							obj->view_other_prof(to_view);
						}
					}

					else if (choice == 9)
						obj->generateHomeFeed();

					else if (choice == 10)
					{
						int ch2 = 0;
						cout << "1. Name\n2. Address\n3. Gender\n4. Age\n5. Public/Private: \n6. BirthDate\nEnter your choice: ";
						cin >> ch2;
						if (ch2 == 1)
						{
							string n;
							cout << "Enter name:\n";
							cin.ignore();
							getline(cin, n);
							obj->edit_name(n);
						}
						else if (ch2 == 2)
						{
							string s, c, cou;
							cout << "Enter society:\n";
							cin.ignore();
							getline(cin, s);
							cout << "Enter City:\n";
							cin.ignore();
							getline(cin, c);
							cout << "Enter Country:\n";
							cin.ignore();
							getline(cin, cou);
						}
						else if (ch2 == 3)
						{
							if (obj->getGender() == 'M')
								obj->edit_gender('F');
							else
								obj->edit_gender('M');
						}
						else if (ch2 == 4)
						{
							int a = 0;
							cout << "Enter age:\n";
							cin >> a;
							obj->edit_age(a);
						}
						else if (ch2 == 5)
						{
							obj->edit_isPublic();
						}
						else if (ch2 == 6)
						{
							int d = 0, y = 0, m = 0;
							cout << "Enter date:\n";
							cin >> d;
							cout << "Enter year:\n";
							cin >> y;
							cout << "Enter month:\n";
							cin >> m;
							obj->edit_birthDate(date(y, m, d));
						}
						saveAllUsers(users);
					}
					else if (choice == 11)
					{
						cout << "Logging out and saving your data...\n";
						saveAllUsers(users);
						savePosts(users);
						saveFriends(users);
						saveFriendRequests(users);
						obj = nullptr;
						main_choice = -1;
						break;
					}
				}
			}
			else
				main_choice = -1;
		}
		else if (main_choice == 3)
		{
			cout << "\nGoodbye!\n";
			users.clear();
			return 0;
		}
	}
	ResetColor();
	return 0;
}