#include <iostream>
#include <string>

int main() {
	std::string delim[] = { "  ", "..", ",,", ";;" };
	std::string st = "test3   dog,, run7  book4;; cat, app9  fish  code., walk2;; time   book  play6,, jump1; good  net4  zoom8,, fix   data3;; link, car5  bird;;; old7  new, true2  file8;; web   job,, big6  plan; fish4  run,,, cat8  dog;; test, book2  app4  fish;; code   walk,, play7  jump; good8  net,, fix9  data; link3  car,, bird5  old;; new2  true, file4  web;; job6  big, plan8  fish; run9  cat,, dog1  test;; book, app3  fish5  code; walk2   play,, jump4  good;; net6  zoom, fix8  data;; link1  car3,, bird; old5  new7,, true; file2  web,, job4  big6; plan8  fish,; run1  cat9,, dog3  test;; book9  app2,, fish4  code; walk6  play,, jump8  good1;; net3  zoom5, fix7  data;; link9  car2,, bird4  old6; new8  true,, file1  web3;; job5  big7, plan9  fish2,;";
	
	std::cout << st << std::endl;
	
	for (int i = 0; i < 4; i++)  
	while (st.find(delim[i]) != std::string::npos) {
		st.erase(st.find(delim[i]) + 1, 1);
	}
	
	std::cout << std::endl;
	std::cout << st << std::endl;
	
	return 0;
}
