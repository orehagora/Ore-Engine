"""Indexed mesh writer shared by the Procedural Moba environment tools."""
import numpy as np
import io, json, struct

class Asset:
    def __init__(self):
        self.body=bytearray()
        self.doc=dict(asset=dict(version='2.0'),scene=0,scenes=[dict(nodes=[])],nodes=[],meshes=[],materials=[],accessors=[],textures=[],images=[],bufferViews=[])
    def push(self,data):
        views=self.doc['bufferViews']
        views.append(dict(buffer=0,byteOffset=len(self.body),byteLength=len(data)))
        self.body.extend(data);self.body.extend(bytes(-len(data)%4))
        return len(views)-1
    def acc(self,v,kind):
        a=v.astype('<u4' if kind=='SCALAR' else '<f4')
        index=len(self.doc['accessors'])
        rec=dict(bufferView=self.push(a.tobytes()),componentType=5125 if kind=='SCALAR' else 5126,count=len(v),type=kind)
        if kind=='VEC3':rec.update(min=a.min(axis=0).tolist(),max=a.max(axis=0).tolist())
        self.doc['accessors'].append(rec)
        return index
    def add(self,name,vertices,normals,uv,indices,texture):
        # A tenth of a native texel keeps independently quantized shared
        # diagonal edges off exact half-sample ties on the depth buffer.
        vertices=vertices+np.array([.005,0.,0.])
        i=len(self.doc['nodes'])
        stream=io.BytesIO()
        texture.save(stream,'PNG')
        self.doc['images'].append(dict(bufferView=self.push(stream.getvalue()),mimeType='image/png'))
        self.doc['textures'].append(dict(source=i))
        self.doc['materials'].append(dict(name=name,doubleSided=True,pbrMetallicRoughness=dict(baseColorTexture=dict(index=i),metallicFactor=0)))
        self.doc['nodes'].append(dict(name=name,mesh=i))
        self.doc['scenes'][0]['nodes'].append(i)
        attr=dict(POSITION=self.acc(vertices,'VEC3'),NORMAL=self.acc(normals,'VEC3'),TEXCOORD_0=self.acc(uv,'VEC2'))
        self.doc['meshes'].append(dict(name=name,primitives=[dict(attributes=attr,indices=self.acc(indices.ravel(),'SCALAR'),material=i)]))
    def save(self,out):
        self.doc['buffers']=[dict(byteLength=len(self.body))]
        meta=json.dumps(self.doc,separators=(',',':')).encode()
        meta+=b' '*(-len(meta)%4)
        out.write_bytes(struct.pack('<4s4I',b'glTF',2,len(meta)+len(self.body)+28,len(meta),0x4e4f534a)+meta+struct.pack('<II',len(self.body),0x004e4942)+self.body)

