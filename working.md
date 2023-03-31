## TODO LIST
- handling odd quote -> done

## present problem
- heredoc 에서 ctrl+d 하면 segfault

## test case
<<lmt cat - ok
<<lmt | ls - no
<<lmt | <<end | <<kkk cat - no
<file <<end cat - no
heredoc 상태에서 컨트롤 씨 후 에코로 $?
컨트롤 디 후에도 에코로 확인
<< lmt cat | cat >>outfile 요것두 추가


leak check list
- cd 
