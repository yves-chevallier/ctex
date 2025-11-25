# TeX Python

LuaLaTeX utilise e-tex pas tex.


- bibtex / biber
- makeindex ou texindy
- latexmk
- kpsewhich
- luatex --fmt=lualatex.fmt monfichier.tex
- luatex -ini lualatex.ini


./tex -ini plain.tex <<'EOF'\n\\dump\n\\end\nEOF
