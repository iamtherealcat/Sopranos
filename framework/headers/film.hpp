#pragma once
#include "render.hpp"
#include <d3dcompiler.h>
#include <wincodec.h>
#include "../settings/layout.hpp"
namespace studio::dx11 {
struct Film {
    template <class T> using Ptr = Microsoft::WRL::ComPtr<T>;
    Ptr<ID3D11ShaderResourceView> art, view, mip, previous;
    Ptr<ID3D11Texture2D> copy;
    Ptr<ID3D11RenderTargetView> dest;
    Ptr<ID3D11SamplerState> filter;
    Ptr<ID3D11VertexShader> vs;
    Ptr<ID3D11PixelShader> ps;
    Ptr<ID3D11Buffer> params;
    Render *r = nullptr;
    bool was = false;
    bool setup(HINSTANCE instance, Render &render, Effect &e) {
        r = &render;
        auto d = r->device.Get();
        Ptr<IWICImagingFactory> factory;
        Ptr<IWICStream> stream;
        Ptr<IWICBitmapDecoder> decoder;
        Ptr<IWICBitmapFrameDecode> frame;
        Ptr<IWICFormatConverter> convert;
        HRSRC res = FindResourceW(instance, MAKEINTRESOURCEW(401), RT_RCDATA);
        if (!res)
            return false;
        auto bytes = static_cast<BYTE *>(LockResource(LoadResource(instance, res)));
        if (!bytes ||
            FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                    IID_PPV_ARGS(&factory))) ||
            FAILED(factory->CreateStream(&stream)) ||
            FAILED(stream->InitializeFromMemory(bytes, SizeofResource(instance, res))) ||
            FAILED(factory->CreateDecoderFromStream(stream.Get(), nullptr, WICDecodeMetadataCacheOnDemand,
                                                    &decoder)) ||
            FAILED(decoder->GetFrame(0, &frame)) || FAILED(factory->CreateFormatConverter(&convert)) ||
            FAILED(convert->Initialize(frame.Get(), GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone,
                                       nullptr, 0, WICBitmapPaletteTypeCustom)))
            return false;
        UINT w, h;
        if (FAILED(frame->GetSize(&w, &h)) || w > 4096 || h > 4096)
            return false;
        std::vector<unsigned char> data(w * h * 4);
        if (FAILED(convert->CopyPixels(nullptr, 4 * w, UINT(data.size()), data.data())))
            return false;
        D3D11_TEXTURE2D_DESC t{};
        t.Width = w;
        t.Height = h;
        t.ArraySize = t.MipLevels = t.SampleDesc.Count = 1;
        t.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        t.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        Ptr<ID3D11Texture2D> tex, scene, buffer;
        D3D11_SUBRESOURCE_DATA src{data.data(), 4 * w, 0};
        if (FAILED(d->CreateTexture2D(&t, &src, &tex)) ||
            FAILED(d->CreateShaderResourceView(tex.Get(), nullptr, &art)))
            return false;
        t.Width = 1024;
        t.Height = 704;
        t.MipLevels = 5;
        t.BindFlags |= D3D11_BIND_RENDER_TARGET;
        t.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
        if (FAILED(d->CreateTexture2D(&t, nullptr, &scene)) ||
            FAILED(d->CreateRenderTargetView(scene.Get(), nullptr, &dest)) ||
            FAILED(d->CreateShaderResourceView(scene.Get(), nullptr, &view)))
            return false;
        D3D11_SHADER_RESOURCE_VIEW_DESC m{};
        view->GetDesc(&m);
        m.Texture2D.MostDetailedMip = 3;
        m.Texture2D.MipLevels = 1;
        if (FAILED(d->CreateShaderResourceView(scene.Get(), &m, &mip)))
            return false;
        if (FAILED(r->swap->GetBuffer(0, IID_PPV_ARGS(&buffer))))
            return false;
        buffer->GetDesc(&t);
        t.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        t.MiscFlags = 0;
        if (FAILED(d->CreateTexture2D(&t, nullptr, &copy)) ||
            FAILED(d->CreateShaderResourceView(copy.Get(), nullptr, &previous)))
            return false;
        D3D11_SAMPLER_DESC samp{};
        samp.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        samp.AddressU = samp.AddressV = samp.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
        samp.MaxLOD = D3D11_FLOAT32_MAX;
        D3D11_BUFFER_DESC cb{48, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0};
        if (FAILED(d->CreateSamplerState(&samp, &filter)) || FAILED(d->CreateBuffer(&cb, nullptr, &params)))
            return false;
        static const char shader[] = R"(
cbuffer Info:register(b0){float4 anim;float4 iris;float4 display;};
Texture2D image:register(t0);SamplerState linearClamp:register(s0);
float4 VS(uint id:SV_VertexID):SV_POSITION{return float4(id==2?3:-1,id==1?3:-1,0,1);}
float hash(float2 p){float3 p3=frac(float3(p.xyx)*.1031);p3+=dot(p3,p3.yzx+33.33);return frac((p3.x+p3.y)*p3.z);}
float noise(float2 p){float2 i=floor(p),u=frac(p);u=u*u*(3-2*u);return lerp(lerp(hash(i),hash(i+float2(1,0)),u.x),lerp(hash(i+float2(0,1)),hash(i+1),u.x),u.y);}
float light(float2 uv,float id){
 float2 coord=(uv*.974+.013+float2(fmod(id,2),floor(id*.5)))*.5;
 float l=image.SampleLevel(linearClamp,coord,0).r;
 float t=anim.x;
 if(id<2.5){
 float2 src=id<.5?float2(.45,.495):id<1.5?float2(.46,.345):float2(.55,.69);
 float2 p=uv-src;float h=max(0,-p.y);
 float n=noise(float2(p.x*11,p.y*5+t*.43));
 float v=p.x-h*.28-.06*sin(11*h+t*.64)*h-.12*h*(n-.5);
 float fall=exp(-abs(v)/(.018+h*.31))*smoothstep(0,.045,h);
 float2 q=float2(v*21,p.y*11+t*.92);
 l+=fall*(.04+.23*noise(q+n*2)+.08*noise(q*3.1));
 l+=.19*exp(-length(p*float2(85,62)))*(.6+.4*sin(t*3));
 }else l*=.87+.13*sin(uv.x*10+uv.y*7+t*.65);
 return l*(.94+.06*sin(t*.97+uv.x*3.2));
}
float4 PS(float4 pos:SV_POSITION):SV_TARGET{
 if(iris.w>0){
  float2 p=(pos.xy-display.zw)/iris.w;
  float d=distance(iris.xy,pos.xy)-iris.z;
  if(all(p>=0) && all(p<float2(320,540)))
   d=length(p-float2(32,520))*iris.w-iris.z*.57;
  clip(d);
  return image.SampleLevel(linearClamp,pos.xy/display.xy,0);
 }
 float2 uv=pos.xy/float2(1024,704);
 float v=light(uv,anim.y);if(anim.w<1)v=lerp(light(uv,anim.z),v,anim.w);
 v=saturate(v+.016*(hash(pos.xy+floor(anim.x*18))-.5));
 return float4(v,v,v,1);
})";
        Ptr<ID3DBlob> a, b, err;
        if (FAILED(D3DCompile(shader, sizeof(shader) - 1, nullptr, nullptr, nullptr, "VS", "vs_4_0", 0, 0, &a,
                              &err)) ||
            FAILED(D3DCompile(shader, sizeof(shader) - 1, nullptr, nullptr, nullptr, "PS", "ps_4_0", 0, 0, &b,
                              &err)))
            return false;
        if (FAILED(d->CreateVertexShader(a->GetBufferPointer(), a->GetBufferSize(), nullptr, &vs)) ||
            FAILED(d->CreatePixelShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &ps)))
            return false;
        e.film = (ImTextureID)view.Get();
        e.blur = (ImTextureID)mip.Get();
        e.atlas = (ImTextureID)art.Get();
        return true;
    }
    void pass(ID3D11RenderTargetView *target, ID3D11ShaderResourceView *source, const float *values, float w,
              float h) {
        auto c = r->context.Get();
        c->OMSetRenderTargets(1, &target, nullptr);
        c->UpdateSubresource(params.Get(), 0, nullptr, values, 0, 0);
        D3D11_VIEWPORT vp{0, 0, w, h, 0, 1};
        c->RSSetViewports(1, &vp);
        c->RSSetState(nullptr);
        c->OMSetDepthStencilState(nullptr, 0);
        c->OMSetBlendState(nullptr, nullptr, ~0u);
        c->IASetInputLayout(nullptr);
        c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        c->VSSetShader(vs.Get(), nullptr, 0);
        c->PSSetShader(ps.Get(), nullptr, 0);
        c->PSSetConstantBuffers(0, 1, params.GetAddressOf());
        c->PSSetSamplers(0, 1, filter.GetAddressOf());
        c->PSSetShaderResources(0, 1, &source);
        c->Draw(3, 0);
        source = nullptr;
        c->PSSetShaderResources(0, 1, &source);
        c->OMSetRenderTargets(0, nullptr, nullptr);
    }
    void draw(float t, int i, int old, float f) {
        float v[12] = {t, float(i), float(old), f};
        pass(dest.Get(), art.Get(), v, 1024, 704);
        r->context->GenerateMips(view.Get());
    }
    void transition(float x, float y, float radius, float w, float h, float scale, float px, float py) {
        if (radius > 0) {
            float v[12] = {0, 0, 0, 0, x, y, radius, scale, w, h, px, py};
            pass(r->target.Get(), previous.Get(), v, w, h);
        } else {
            Ptr<ID3D11Resource> buf;
            r->target->GetResource(&buf);
            r->context->CopyResource(copy.Get(), buf.Get());
        }
    }
};
} // namespace studio::dx11
