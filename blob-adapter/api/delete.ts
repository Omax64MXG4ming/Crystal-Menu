import { del } from "@vercel/blob";
import { isAuthorized } from "../lib/auth";
import { isValidBlobPath } from "../lib/paths";

export async function POST(request: Request): Promise<Response> {
    if (!isAuthorized(request)) {
        return Response.json(
            { error: "Unauthorized" },
            { status: 401 }
        );
    }

    let body: {
        pathname?: string;
        etag?: string;
    };

    try {
        body = await request.json();
    } catch {
        return Response.json(
            { error: "Invalid JSON" },
            { status: 400 }
        );
    }

    if (!body.pathname || !isValidBlobPath(body.pathname)) {
        return Response.json(
            { error: "Invalid pathname" },
            { status: 400 }
        );
    }

    try {
        await del(
            body.pathname,
            body.etag ? { ifMatch: body.etag } : {}
        );

        return Response.json({
            success: true,
            pathname: body.pathname
        });
    } catch (error) {
        console.error("Blob deletion failed:", error);

        return Response.json(
            { error: "Blob deletion failed" },
            { status: 502 }
        );
    }
}
