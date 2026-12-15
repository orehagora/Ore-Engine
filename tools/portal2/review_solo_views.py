"""Pair one published source view per chapter with an entry frame from the native full-route test."""

import argparse
import csv
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont, ImageOps


ROOT=Path(__file__).resolve().parents[2]
STUDY=ROOT/"library/refs/portal_2_clean/mechanics"
SAMPLES=(2,11,20,27,33,38,44,49,62)


def sources():
    with (STUDY/"map-mechanics.csv").open(encoding="utf-8-sig") as stream:
        return {int(r["order"]):r for r in csv.DictReader(stream) if r["route"]=="Solo"}


def write_pairs(captures,output):
    study=sources()
    width,height,heading=470,260,32
    canvas=Image.new("RGB",(2*width,38+len(SAMPLES)*(height+heading)),"#151b23")
    pen=ImageDraw.Draw(canvas)
    font=ImageFont.truetype(str(ROOT/"engine/game/default_font.ttf"),19)
    pen.text((12,6),"Source view",font=font,fill="white")
    pen.text((width+12,6),"Ore entry view",font=font,fill="white")
    for i,number in enumerate(SAMPLES):
        row=study[number]
        y=38+i*(height+heading)
        pen.text((12,y+3),f'{i+1}   {row["chapter_or_course"]}   /   {row["map"]}',font=font,fill="#c5d6df")
        for x,image_path in [(0,STUDY/row["source_still"]),
                             (width,captures/("entry-"+row["map_id"]+".png"))]:
            with Image.open(image_path) as source:
                view=ImageOps.contain(source.convert("RGB"),(width-4,height-4),Image.Resampling.LANCZOS)
            canvas.paste(view,(x+(width-view.width)//2,y+heading+(height-view.height)//2))
    output.parent.mkdir(parents=True,exist_ok=True)
    canvas.save(output,quality=89)


def write_chapters(captures,output):
    rows=list(sources().values())
    font=ImageFont.truetype(str(ROOT/"engine/game/default_font.ttf"),15)
    output.mkdir(exist_ok=True,parents=True)
    for chapter in dict.fromkeys(r["chapter_or_course"] for r in rows):
        batch=[r for r in rows if r["chapter_or_course"]==chapter]
        w,h=360,199
        canvas=Image.new("RGB",(w*4,((len(batch)+1)//2)*(h+23)),"#131a23")
        pen=ImageDraw.Draw(canvas)
        for k,row in enumerate(batch):
            x,y=k%2*w*2,k//2*(h+23)
            pen.text((x+3,y+2),f'{row["order"]}  {row["map"]}   /   Source and Ore',font=font,fill="white")
            pair=[STUDY/row["source_still"],captures/("entry-"+row["map_id"]+".png")]
            if row["map_id"]=="sp_a1_intro1":
                pair=[STUDY.parent/"inventory/model-views/originals/Sp_a1_intro10001.jpg",captures/"01-bedroom.png"]
            for j,path in enumerate(pair):
                with Image.open(path) as source:
                    view=ImageOps.contain(source.convert("RGB"),(w-3,h),Image.Resampling.LANCZOS)
                canvas.paste(view,(x+j*w+(w-view.width)//2,y+23+(h-view.height)//2))
        canvas.save(output/(batch[0]["order"].zfill(2)+".jpg"),quality=91)


if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("captures",type=Path)
    parser.add_argument("output",type=Path)
    parser.add_argument("--chapters",type=Path,help="Also create one thumbnail sheet per chapter")
    args=parser.parse_args()
    write_pairs(args.captures,args.output)
    if args.chapters:
        write_chapters(args.captures,args.chapters)
