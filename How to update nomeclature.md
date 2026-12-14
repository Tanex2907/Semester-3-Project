You have to open the report folder
Then you execute this commands in the terminal:

pdflatex report.tex

makeindex report.nlo -s nomencl.ist -o report.nls

pdflatex report.tex

And it should update:3