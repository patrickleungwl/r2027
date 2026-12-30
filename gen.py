#!/home/qb/dev/py39/bin/python3

import pdb
#import genanki
from fpdf import FPDF
from pathlib import Path

MODEL_ID = 1807392319
DECK_ID = 2059400181
DECK_NAME = 'Lab101'
links = {}

def render_toc(pdf, toc):
    pdf.set_font("AnonymousPro", "B", size=16)
    pdf.cell(0, 12, 'Table of Contents', align='C')
    pdf.ln()
    pdf.ln()
    pdf.set_font("AnonymousPro", size=11)

    i = 1
    for entry in toc:
        level = entry.level
        text = entry.name
        page = entry.page_number

        topic_link = links[text]
        if i % 2 ==0:
            pdf.cell(w=80, h=6, txt=text, link=topic_link, border=0, ln=1)
        else:
            pdf.cell(w=80, h=6, txt=text, link=topic_link, border=0, ln=0)
        i += 1


def get_wrapped_word(line, beg, marker):
    txt = ''
    end = line.find(marker, beg)
    if (end == -1):
        txt = line[beg:]
        idx = len(line)-1
    else:
        txt = line[beg:end]
        idx = end+len(marker)
    return idx, txt


def get_line_parts(line):
    # break up a line into bold and non-bold parts
    # abcd **efg** hijk **hello** *hello* world 
    # should return as an array of
    #  abcd,0   0 means normal
    #  efg,2    2 means bold
    #  hijk,0
    #  hello,2
    #  hello,1  1 means italics
    #  world,0
    line_parts = []
    idx = 0
    while True:
        beg_b = -1
        beg_i = -1

        # look for bold or italics
        beg_b = line.find('**', idx)
        if beg_b == -1:
            beg_i = line.find('*', idx)

        # if nothing more related to bold or italics is found
        # print the remainder of the line and exit
        if beg_b == -1 and beg_i == -1:
            line_parts.append([line[idx:],0])
            break

        # print the text in front of the bold/italics
        # and find the end of the bolded word
        marker = ''
        beg_s = 0
        beg_w = 0
        if beg_b > -1:
            marker = '**'
            beg_s = beg_b
            beg_w = beg_b+2
        if beg_i > -1:
            marker = '*'
            beg_s = beg_i
            beg_w = beg_i+1

        txt = line[idx:beg_s]
        if len(txt)>0:
           line_parts.append([txt,0])

        # find the end of the bold/italicised word
        idx, txt = get_wrapped_word(line, beg_w, marker)
        txt = txt.replace('*','')
        line_parts.append([txt,len(marker)])

    return line_parts


def print_line(pdf, left_margin, text_line_height, line):
    x = 0
    pdf.set_font('AnonymousPro', size=11)
    if '*' not in line:
        pdf.cell(x, text_line_height, text=line)
    else:
        line_parts = get_line_parts(line)
        x = left_margin
        for lp in line_parts:
            t = lp[0]
            t_type = lp[1]
            if t_type == 0: 
                pdf.set_font('AnonymousPro', size=11)
            if t_type == 1:
                pdf.set_font('AnonymousPro', 'I', size=11)
            if t_type == 2:
                pdf.set_font('AnonymousPro', 'B', size=11)
            pdf.set_x(x)
            pdf.cell(w=0, h=text_line_height, text=t)
            width = pdf.get_string_width(t)
            x += width


def create_anki_model():
    """Defines the basic Anki note structure (Front and Back fields)."""
    return genanki.Model(
        MODEL_ID,
        'Markdown Model',
        fields=[
            {'name': 'Question'},
            {'name': 'Answer'},
        ],
        templates=[
            {
                'name': 'Card 1',
                'qfmt': '{{Question}}',
                'afmt': '{{FrontSide}}<hr id="answer">{{Answer}}',
            },
        ],
        css="""
            .card {
                font-family: Cambria;
                font-size: 14px;
                text-align: lef
                color: #33DD33;
                background-color: black;
            }
            .question {
                font-family: Cambria;
                font-size: 20px;
                text-align: center;
                color: #DD3333;
                font-weight: bold;
            }
            .answer {
                color: #33DD33;
            }
        """
    )


def gen_anki(docs):
     # Define the model and deck
    anki_model = create_anki_model()
    anki_deck = genanki.Deck(DECK_ID, DECK_NAME)

    for k in sorted(docs.keys()):
        doc = docs[k]
        idx = k.find('_')
        ridx = k.rfind('.')
        assert(idx>0 and ridx>0 and ridx>idx)
        key = k[idx+1:ridx]

        answer = ''
        for row in doc:
            if row.startswith("# "):
                answer += f'<h1>{row[2:]}</h1>'
            elif row.startswith("## "):
                answer += f'<h2>{row[3:]}</h2>'
            elif row.startswith("### "):
                answer += f'<h3>{row[4:]}</h3>'
            else:
                answer += row + '<br>'
        note = genanki.Note(
            model=anki_model,
            fields=[key, answer]
        )
        anki_deck.add_note(note)

    package = genanki.Package(anki_deck)
    package.write_to_file('r2027.apkg')



def gen_pdf(docs, cpps):
    # FPDF ctr
    # orientation = portrait, landscape
    # format = A4, A5, A3, letter, legal
    # unit = mm, cm, pt, in
    pdf = FPDF(orientation='portrait', format='letter', unit='mm')
    # set_margins = left, top, right
    left_margin = 20
    top_margin = 20
    right_margin = 20
    section_line_height = 5
    text_line_height = 5
    mono_line_height = 2

#    pdf.set_page_background((200, 200, 200))
    pdf.set_margins(left=left_margin, top=top_margin, right=right_margin)
    pdf.add_font(family='AnonymousPro', style='', fname='./fonts/AnonymousPro-Regular.ttf', uni=True)
    pdf.add_font(family='AnonymousPro', style='B', fname='./fonts/AnonymousPro-Bold.ttf', uni=True)
    pdf.add_font(family='AnonymousPro', style='I', fname='./fonts/AnonymousPro-Italic.ttf', uni=True)
    pdf.set_font('AnonymousPro', size=11)

    pdf.add_page()
    pdf.insert_toc_placeholder(render_toc_function=render_toc, allow_extra_pages=True)

    for k in sorted(docs.keys()):
        doc = docs[k]
        pdf.add_page()

        for row in doc:
            if row.startswith("# "):
                pdf.set_font("AnonymousPro", "B", size=14)
                topic_link = pdf.add_link()
                pdf.set_link(topic_link)
                topic_text = row[2:]
                links[topic_text] = topic_link
                pdf.start_section(topic_text)
                pdf.cell(0, section_line_height, topic_text)
                pdf.set_font("AnonymousPro", size=8)
            elif row.startswith("## "):
                pdf.set_font("AnonymousPro", "B", size=11)
                pdf.cell(0, section_line_height, row[3:])
            elif row.startswith("### "):
                pdf.set_font("AnonymousPro", "U", size=11)
                pdf.cell(0, section_line_height, row[4:])
            elif row.startswith("["):
                pdf.set_font("AnonymousPro", size=8)
                pdf.cell(0, section_line_height, row)
            elif row.startswith("    "):
                pdf.set_font("AnonymousPro", size=10)
                pdf.multi_cell(0, mono_line_height, row[4:])
                pdf.set_font("AnonymousPro", size=8)
            elif row == '---':
                pdf.add_page()
            else:
                print_line(pdf, left_margin, text_line_height, row)
            pdf.ln()

    for k in sorted(cpps.keys()):
        cpp = cpps[k]
        pdf.add_page()

        pdf.set_font("AnonymousPro", "B", size=14)
        topic_link = pdf.add_link()
        pdf.set_link(topic_link)
        topic_text = k
        links[topic_text] = topic_link
        pdf.start_section(topic_text)
        pdf.cell(0, section_line_height, topic_text)
        pdf.ln()

        for row in cpp:
            pdf.set_font("AnonymousPro", size=10)
            pdf.cell(0, section_line_height, row)
            pdf.ln()
    

    pdf.output('./r2027.pdf')


def read_doc(file_path):
    doc = []
    try:
        print(f"Reading {file_path}")
        with open(file_path, mode='r', encoding='utf-8') as file:
            for line in file:
                doc.append(line.rstrip())
    except Exception as e:
        print(f"An unexpected error occurred: {e}")
    return doc


def scan_docs(folder):
    docs = {}
    cpps = {}
    folder_path = Path(folder) 
    try:
        if folder_path.is_dir():
            for entry in folder_path.iterdir():
                if entry.is_dir():
                    dir_docs, dir_cpps = scan_docs(entry) # Prints the full Path object
                    docs.update(dir_docs)
                    cpps.update(dir_cpps)
                else:
                    if entry.suffix == '.md':
                        doc = read_doc(entry)
                        docs[entry.name] = doc
                    if entry.suffix == '.cpp':
                        cpp = read_doc(entry)
                        cpps[entry.name] = cpp

    except Exception as e:
        print(f"An unexpected error occurred: {e}")
    return docs, cpps


def test_get_line_parts():
    # abcd **efg** hijk **hello** *hello* world 
    # should return as an array of
    #  abcd,0   0 means normal
    #  efg,2    2 means bold
    #  hijk,0
    #  hello,2
    #  hello,1
    #  world,0
    line = 'abcd **efg** hijk **hello***hello* world'
    line_parts = get_line_parts(line)
    assert(len(line_parts)==6)
    assert(line_parts[0][0] == 'abcd ')
    assert(line_parts[0][1] == 0)
    assert(line_parts[1][0] == 'efg')
    assert(line_parts[1][1] == 2)
    assert(line_parts[2][0] == ' hijk ')
    assert(line_parts[2][1] == 0)
    assert(line_parts[3][0] == 'hello')
    assert(line_parts[3][1] == 2)
    assert(line_parts[4][0] == 'hello')
    assert(line_parts[4][1] == 1)
    assert(line_parts[5][0] == ' world')
    assert(line_parts[5][1] == 0)


test_get_line_parts()
docs, cpps = scan_docs('./')
#gen_anki(docs)
gen_pdf(docs, cpps)
