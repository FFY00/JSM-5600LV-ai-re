#!/usr/bin/env python3
"""Read the Visual Basic 5/6 tables of a native-code program: objects, controls, event handlers and DLL imports.
usage: vbmeta.py PROGRAM.exe names.txt > report.txt     names.txt gets one 'hexaddress name' per line"""
import pefile,struct,sys,re
EV={'cmd':'Click DragDrop DragOver GotFocus KeyDown KeyPress KeyUp LostFocus MouseDown MouseMove MouseUp OLEDragOver OLEDragDrop OLEGiveFeedback OLEStartDrag OLESetData OLECompleteDrag'.split()}
GUID={'33AD4EF2':'CommandButton','33AD4F2A':'Timer','33AD4F3A':'Form','33AD4EE2':'TextBox','33AD4EDA':'Label','33AD4ED2':'PictureBox','33AD4F62':'Menu','33AD4F22':'VScroll','33AD4F1A':'HScroll','33AD4F02':'OptionButton','33AD4EFA':'CheckBox','33AD4F0A':'ComboBox','33AD4F12':'ListBox','33AD4EEA':'Frame','33AD4F92':'Image','33AD4F6A':'MDIForm','33AD4F8A':'Shape','33AD4F32':'Line','33AD4F42':'DriveListBox','33AD4F4A':'DirListBox','33AD4F52':'FileListBox'}
EVENTS={'CommandButton':'Click DragDrop DragOver GotFocus KeyDown KeyPress KeyUp LostFocus MouseDown MouseMove MouseUp','Timer':'Timer','Menu':'Click',
'TextBox':'Change DragDrop DragOver GotFocus KeyDown KeyPress KeyUp LinkClose LinkError LinkOpen LostFocus LinkNotify MouseDown MouseMove MouseUp Click DblClick Validate',
'Label':'Change Click DblClick DragDrop DragOver LinkClose LinkError LinkOpen MouseDown MouseMove MouseUp LinkNotify',
'PictureBox':'Change Click DblClick DragDrop DragOver GotFocus KeyDown KeyPress KeyUp LinkClose LinkError LinkOpen LostFocus MouseDown MouseMove MouseUp Paint LinkNotify Resize',
'VScroll':'Change GotFocus KeyDown KeyPress KeyUp LostFocus Scroll DragDrop DragOver','HScroll':'Change GotFocus KeyDown KeyPress KeyUp LostFocus Scroll DragDrop DragOver',
'OptionButton':'Click DblClick DragDrop DragOver GotFocus KeyDown KeyPress KeyUp LostFocus MouseDown MouseMove MouseUp','CheckBox':'Click DragDrop DragOver GotFocus KeyDown KeyPress KeyUp LostFocus MouseDown MouseMove MouseUp',
'ComboBox':'Change Click DblClick DragDrop DragOver DropDown GotFocus KeyDown KeyPress KeyUp LostFocus Scroll Validate','ListBox':'Click DblClick DragDrop DragOver GotFocus KeyDown KeyPress KeyUp LostFocus MouseDown MouseMove MouseUp ItemCheck Scroll',
'Frame':'DragDrop DragOver MouseDown MouseMove MouseUp Click DblClick','Image':'Click DblClick DragDrop DragOver MouseDown MouseMove MouseUp',
'Form':'Activate Click DblClick Deactivate DragDrop DragOver LinkClose LinkError LinkExecute LinkOpen Load MouseDown MouseMove MouseUp Paint Resize Unload QueryUnload Initialize Terminate KeyDown KeyPress KeyUp GotFocus LostFocus'}
def main(f,nf):
    pe=pefile.PE(f,fast_load=True); im=bytes(pe.get_memory_mapped_image()); B=pe.OPTIONAL_HEADER.ImageBase
    N=len(im)
    u=lambda o:struct.unpack_from('<I',im,o)[0] if 0<=o<N-4 else 0
    w=lambda o:struct.unpack_from('<H',im,o)[0]
    ok=lambda a:B<=a<B+N
    s=lambda a:im[a-B:im.index(b'\0',a-B)].decode('cp932','replace') if ok(a) else ''
    ep=pe.OPTIONAL_HEADER.AddressOfEntryPoint; h=u(ep+1)-B; names={}
    pd=u(h+0x30)-B; ot=u(pd+4)-B; n=w(ot+0x2a); arr=u(ot+0x30)-B
    main_=u(h+0x2c); 
    if ok(main_): names[main_]='Sub_Main'
    print('project',s(u(ot+0x40)),'SubMain %x'%main_,'objects',n)
    def thunk(a):
        o=a-B
        if im[o:o+4]==b'\x81\x6c\x24\x04' and im[o+8]==0xe9: return a+13+struct.unpack_from('<i',im,o+9)[0]
        if im[o]==0xe9: return a+5+struct.unpack_from('<i',im,o+1)[0]
        return a
    for i in range(n):
        o=arr+i*0x30; oi=u(o)-B; nm=s(u(o+0x18)); ty=u(o+0x28); mc=u(o+0x1c)
        print('\nOBJECT %s type %x methods %d info %x'%(nm,ty,mc,oi+B))
        mn=u(o+0x20); 
        ms=[s(u(mn-B+4*k)) if ok(mn) else '' for k in range(mc)]
        lm=u(oi+0x24)
        if ok(lm):
            for k in range(w(oi+0x20)):
                a=u(lm-B+4*k)
                if ok(a):
                    t=thunk(a); nn='%s.%s'%(nm,(ms[k] if k<len(ms) and ms[k] else 'method%d'%k)); print('  method %d %x %s'%(k,t,nn)); names.setdefault(t,nn)
        if ty&2:
            p=oi+0x38; cc=u(p+0x20); lc=u(p+0x24)-B; ec=w(p+0x28); le=u(p+0x30)
            if cc<2000:
              for k in range(cc):
                c=lc+k*0x28; g=u(c+8); gu='%08X'%u(g-B) if ok(g) else '?'; t=GUID.get(gu,gu); cn=s(u(c+0x20)); et=u(c+0x18); ne=w(c+2)
                hs=[]
                evs=EVENTS.get(t,'').split()
                if ok(et):
                    for e in range(ne):
                        a=u(et-B+0x18+4*e)
                        if ok(a):
                            a=thunk(a); en=evs[e] if e<len(evs) else 'ev%d'%e; hs.append('%s=%x'%(en,a)); names[a]='%s.%s_%s'%(nm,cn,en)
                print('  ctl %s %s idx %d %s'%(cn,t,u(c+0xc)&0xffff,' '.join(hs)))
            if ok(le) and ec<3000:
                for k in range(ec):
                    a=u(le-B+4*k)
                    if ok(a):
                        a=thunk(a)
                        if a not in names: names[a]='%s.proc%d'%(nm,k); print('  event-table %d %x'%(k,a))
    # DLL call stubs: A1 cache 0B C0 74 02 FF E0 68 struct B8 DllFunctionCall FF D0 FF E0
    print('\nDLL IMPORTS')
    for m in re.finditer(rb'\xa1(....)\x0b\xc0\x74\x02\xff\xe0\x68(....)\xb8',im,re.S):
        st=struct.unpack('<I',m.group(2))[0]
        if not ok(st): continue
        lib,fn=s(u(st-B)),s(u(st-B+4)); a=m.start()+B; names[a]='%s!%s'%(lib.split('.')[0],fn); print('  %x %s %s'%(a,lib,fn))
    with open(nf,'w') as g:
        for a in sorted(names): g.write('%x %s\n'%(a,re.sub(r'\s','_',names[a])))
main(*sys.argv[1:3])
