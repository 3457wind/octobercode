new 3134W(ISE) code as of 09/21/2025:
  -old code was messed up because we deleted static (most likely). this brought download times down as hoped, but messed up hot and cold linking with files since they dont exist anymore in the backend. NOBODY KNOWS HOW THE BACKEND WORKS SO DONT MESS WITH THAT.
steps to making a new git repo:
  1. open file at terminal.
  2. git init
  3. git add .
  4. git commit -m "MESSAGE"
  5. go to github, make a new repo, name it and leave it EMPTY(no README, .gitignore, or license)
  6. copy the repo's URL
  7. git remote add origin "URL"
  8. git branch -M main 
  9. git push -u origin main
  10. YAY!
