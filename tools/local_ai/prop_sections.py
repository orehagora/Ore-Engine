"""Convert agent-authored dimensions and fitted section contours to editable lofts."""
def arr(elem,lo,hi):
    return {'type':'array','items':elem,'minItems':lo,'maxItems':hi}
num={'type':'number'}
pt=lambda n:arr(num,n,n)
S={'name':{'type':'string'},'color':{'type':'string','pattern':'^[0-9a-fA-F]{6}$'},
   'axis':{'type':'string','enum':['y','z','x']},'size':pt(3),
   'centers':arr(pt(3),1,12),'outline':arr(pt(2),3,12),'sections':arr(pt(5),1,5)}
entry={'type':'object','properties':S,'required':list(S),'additionalProperties':False}
FORMAT={'type':'json_schema','json_schema':{'name':'editable_parts','strict':True,'schema':{'type':'object','properties':{'parts':arr(entry,1,14)},'required':['parts'],'additionalProperties':False}}}
GUIDE="""You are an Ore modeler. Design individual parts, their cross-sections, colors, dimensions and placement. The editor fits each loft to its specified dimensions, then places it in Blender and exports it to Ore. Return data only.
Each part has a unique name, hex color, axis, size [WIDTH,HEIGHT,DEPTH] in metres, centers (one actual world XYZ CENTER per copy, in metres), outline (your own ordered, convex 2D cross-section points; use approximately -1..+1), sections. World axes X horizontal, Y up, +Z forward. y-axis has a horizontal XZ outline, z-axis a facing XY outline. Each section [normalized axial position, width factor, second factor, horizontal offset, second offset]; axial positions go from 0 (start) to 1 (end); [0,1,1,0,0] followed by [1,1,1,0,0] gives a solid of constant contour. Different width factors taper. Flat dial details can use a single section and zero depth. Outline units are normalized afterward to fit the physical size. The first coordinate in a center is X, second Y height above floor, third Z towards viewer. Do not offset twice. Use custom fitted outlines, small bevels when visible. Each real solid part gets 2+ sections. Name symmetric copies once and list their respective centers. No scenery."""
def convert(spec):
    out=[]
    for part in spec['parts']:
        ax=part['axis']; outline=part['outline'];sections=part['sections'];size=part['size']
        order={'y':(1,0,2),'z':(2,0,1),'x':(0,1,2)}[ax]
        if len(sections)>1 and max(z[0] for z in sections)==min(z[0] for z in sections):
            raise ValueError('Solid '+part['name']+' requires distinct section positions from 0 to 1.')
        sections=sorted(sections,key=lambda v:v[0])
        clouds=[[d,su*x+du,sv*y+dv] for d,su,sv,du,dv in sections for x,y in outline]
        lo=[min(p[i] for p in clouds) for i in range(3)];hi=[max(p[i] for p in clouds) for i in range(3)]
        scale=[abs(size[j])/(hi[i]-lo[i]) if hi[i]>lo[i]+1.e-8 else 0. for i,j in enumerate(order)]
        shift=[-.5*(a+b)*s for a,b,s in zip(lo,hi,scale)]
        rings=[[d*scale[0]+shift[0],su*scale[1],sv*scale[2],du*scale[1]+shift[1],dv*scale[2]+shift[2]] for d,su,sv,du,dv in sections]
        out.append(dict(name=part['name'],axis=ax,color=part['color'],outline=outline,rings=rings,copies=part['centers'],cap_start=True,cap_end=True))
    return {'parts':out}
